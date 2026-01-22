#if BUILD_PLATFORM_WINDOWS
//------------------------------------------------------------------------
#include <windows.h> 
#endif

#include <iostream>
#include <algorithm>

#include "../ContestAPI/app.h"

#include <Core/Memory/Memory.h>
#include <Core/Math/Vectors.h>

#include <App/Boids/Fish.h>
#include <App/Boids/SpatialGrid.h>
#include <App/Player/PlayerInput.h>
#include <Core/Debug/Utils.h>
#include <Core/Math/Matrix.h>
#include <Core/Math/Color.h>
#include <Core/Math/Quaternion.h>
#include <Core/Memory/Span.h>
#include <Graphics/Rendering/Renderer.h>

#include <App/AppContext.h>

using namespace iris::core::memory;
using namespace iris::core::debug;
using namespace iris::core::math;
using namespace iris::graphics::data;
using namespace iris::graphics::rendering;
using namespace iris::app::player;
using namespace iris::app::boids;
using namespace iris::app;

AppContext* app;

Span<VertexPNC> CreateFishMeshAlloc(ArenaAllocator* alloc, const float scale = 1)
{
	constexpr size_t count = 12;

	const float length = 0.5f * scale;
	const float width = 0.2f * scale;

	const Vec3 tip = {0, 0, length};
	const Vec3 back_top = {0, width, -length};
	const Vec3 back_left = {-width, -width, -length};
	const Vec3 back_right = {width, -width, -length};

	const Vec3 points[count] = {
		tip, back_right, back_top,
		tip, back_top, back_left,
		tip, back_left, back_right,
		back_left, back_top, back_right,
	};

	auto data = alloc->PushArrayNonZero<VertexPNC>(12);
	for (size_t i = 0; i < count; i++)
	{
		auto point = points[i];

		data[i].position = point.Expand(1);
		data[i].normal = point.Normalized().Expand(0);
		data[i].color = Color::White();
	}

	return data;
}

Span<VertexPNC> CreateSeaweedMeshAlloc(ArenaAllocator* alloc)
{
	constexpr size_t divisions = 3;
	constexpr size_t point_count = 18;
	constexpr size_t count = divisions * point_count;

	constexpr float block_height = 1.0f / divisions;

	constexpr float scale = 0.5f;
	constexpr float lateral_offset = scale * 0.86602f;

	constexpr auto base_0 = Vec3{ 0, 0, scale };
	constexpr auto base_1 = Vec3{ lateral_offset, 0, -scale };
	constexpr auto base_2 = Vec3{-lateral_offset, 0, -scale };

	constexpr auto top_0 = Vec3{ 0, block_height, scale };
	constexpr auto top_1 = Vec3{ lateral_offset, block_height, -scale };
	constexpr auto top_2 = Vec3{-lateral_offset, block_height, -scale };

	constexpr Vec3 points[point_count] = {
		base_0, base_1, top_0,
		top_0, base_1, top_1,

		base_2, base_0, top_2,
		top_2, base_0, top_0,

		base_1, base_2, top_1,
		top_1, base_2, top_2
	};

	auto data = alloc->PushArrayNonZero<VertexPNC>(count);

	for (size_t i = 0; i < count; i++)
	{
		const auto offset = block_height * static_cast<float>(i / point_count);
		auto point = points[i % point_count] + Vec3::Up() * offset;

		data[i].position = point.Expand(1);
		data[i].normal = point.Normalized().Expand(0);
		data[i].color = Color(12, 240, 30, 243);
	}

	return data;
}

Span<VertexPNC> CreateBoundsMeshAlloc(ArenaAllocator* alloc, const Bounds& bounds)
{
	constexpr size_t face_count = 6;
	constexpr size_t vertices_per_face = 6; // 2 triangles per face
	constexpr size_t total_vertices = face_count * vertices_per_face;

	auto out = alloc->PushArrayNonZero<VertexPNC>(total_vertices);

	const Vec3 min = bounds.min_point;
	const Vec3 max = bounds.max_point;

	Vec3 points[8] = {
		Vec3{min.x, min.y, min.z}, Vec3{max.x, min.y, min.z},
		Vec3{max.x, max.y, min.z}, Vec3{min.x, max.y, min.z},
		Vec3{min.x, min.y, max.z}, Vec3{max.x, min.y, max.z},
		Vec3{max.x, max.y, max.z}, Vec3{min.x, max.y, max.z}
	};

	static const size_t indices[] = {
		0, 3, 2, 2, 1, 0, // Back
		4, 5, 6, 6, 7, 4, // Front
		0, 4, 7, 7, 3, 0, // Left
		1, 2, 6, 6, 5, 1, // Right
		0, 1, 5, 5, 4, 0, // Bottom
		3, 7, 6, 6, 2, 3  // Top
	};

	static const Vec3 normals[] = {
		{0,0,-1}, {0,0,1}, {-1,0,0}, {1,0,0}, {0,-1,0}, {0,1,0}
	};

	for (size_t face = 0; face < face_count; face++)
	{
		for (size_t i = 0; i < vertices_per_face; i++)
		{
			const size_t vertex_idx = face * vertices_per_face + i;
			out[vertex_idx].position = points[indices[vertex_idx]].Expand(1);
			out[vertex_idx].normal = normals[face].Expand(0);
			out[vertex_idx].color = Color {0x3468A7};
		}
	}

	return out;
}

#pragma region Init Methods

void InitCamera(AppContext* app_ctx)
{
	constexpr float aspect = static_cast<float>(APP_VIRTUAL_WIDTH) / APP_VIRTUAL_HEIGHT;
	app_ctx->renderer.ctx.camera = Camera::Perspective(60, aspect, 0.1f, 40);
}

Color RandomColor()
{
	return Color{Unorm2Byte(FRAND), Unorm2Byte(FRAND), Unorm2Byte(FRAND)};
}

void InitFishAlloc(AppContext* app_ctx, const uint32_t count = 200)
{
	const float emissive = FRAND_RANGE(0.7, 0.9);
	const float scale = FRAND_RANGE(0.1, 0.5);

	auto vertices = CreateFishMeshAlloc(&app_ctx->mesh_alloc, scale);

	auto tip = Color::Green();
	auto left_fin = Color::Red();
	auto right_fin = Color::Red();
	auto top_fin = Color::Blue();
	auto back = Color::Black();

	if (FRAND < 0.8)
	{
		tip = RandomColor();
		top_fin = RandomColor();
		left_fin = RandomColor();
		right_fin = FRAND < 0.2 ? RandomColor() : left_fin;
	}

	const Color colors[] = {
		tip, right_fin, top_fin,
		tip, top_fin, left_fin,
		tip, left_fin, right_fin,
		back, back, back};

	for (size_t i = 0; i < vertices.Size(); i++)
	{
		vertices[i].color = colors[i];
		vertices[i].color.a = emissive;
	}

	BoidGroup fish_group = {};

	const auto offset = Vec3 {FRAND_RANGE(-1, 1), FRAND_RANGE(-1, 1), FRAND_RANGE(-1, 1)} * 3;

	fish_group.vertices = vertices.ReadOnly();
	fish_group.boids = app_ctx->fish_alloc.PushArray<Boid>(count);

	if (app_ctx->all_fish.Size() == 0)
	{
		// Initialize all_fish with current span
		app_ctx->all_fish = fish_group.boids;
	}
	else
	{
		IRIS_ASSERT(app_ctx->all_fish.end() == fish_group.boids.begin(), "All boids must be allocated contiguously!");
		// Update all_fish span
		app_ctx->all_fish = Span {app_ctx->all_fish.begin(), app_ctx->all_fish.Size() + count};
	}

	fish_group.transforms = app_ctx->global_alloc.PushArrayNonZero<Mat4x4>(count);
	fish_group.cohesion = 0.002;
	fish_group.separation = 0.003;
	fish_group.alignment = 1;
	fish_group.radius = scale;
	fish_group.flee_range = scale * 5;
	fish_group.flee = Clamp01(1 - scale) * 20;
	fish_group.max_separation = 0.02;
	fish_group.max_velocity = 0.3;

	for (auto& boid : fish_group.boids)
	{
		boid.flags = 0;
		boid.rotation = Quaternion::AxisAngle(Vec3::Up(), FRAND_RANGE(-180, 180));

		const auto vel = boid.rotation.Rotate(Vec3::Forward() * FRAND_RANGE(0.2, 0.4));
		boid.vel_x = vel.x;
		boid.vel_y = vel.y;
		boid.vel_z = vel.z;
		boid.position = offset + Vec3(FRAND_RANGE(-1, 1), FRAND_RANGE(-1, 1), FRAND_RANGE(-1, 1)) * 15;
	}

	app_ctx->fish_groups.emplace_back(fish_group);
}

void InitSeaweedAlloc(AppContext* app_ctx, const uint32_t count)
{
	const auto mesh = CreateSeaweedMeshAlloc(&app_ctx->mesh_alloc);
	auto matrices = app_ctx->global_alloc.PushArrayNonZero<Mat4x4>(count);

	for (auto& matrix: matrices)
	{
		auto position = Vec3(FRAND_RANGE(app_ctx->bounds.min_point.x, app_ctx->bounds.max_point.x),
			0,
			FRAND_RANGE(app_ctx->bounds.min_point.z, app_ctx->bounds.max_point.z));
		position.y = app_ctx->bounds.min_point.y;

		matrix = Mat4x4::Translation(position) * Mat4x4::Scale(Vec3(0.1, FRAND_RANGE(3, 6), 0.1));
	}

	app_ctx->instanced_draws.emplace_back(mesh, matrices, count,SeaweedShader, InstancedDrawFlags::ShouldCull);
}

void InitBoundsMeshAlloc(AppContext* app_ctx)
{
	auto vertices = CreateBoundsMeshAlloc(&app_ctx->mesh_alloc, app_ctx->bounds);
	auto transform = app_ctx->global_alloc.PushArrayNonZero<Mat4x4>(1);
	transform[0] = Mat4x4::Identity();

	app_ctx->instanced_draws.emplace_back(vertices, transform, BackgroundShader);
}

#pragma endregion

void Init()
{
	app = new AppContext();
    glutSetCursor(GLUT_CURSOR_NONE);
    glutFullScreen();

	InitCamera(app);

	constexpr float GridCellSize = 0.2;
	app->grid.InitGridAlloc(app->global_alloc, app->bounds, GridCellSize);

	InitBoundsMeshAlloc(app);
	InitSeaweedAlloc(app, 1000);

    app->renderer.ctx.background = Color {0x28405c};

	for (size_t i = 0; i < 20; i++)
	{
		InitFishAlloc(app, 5000);
	}
}

#pragma region Update Methods

static unsigned long long int lookups;
static unsigned long long int lookup_count;

void BoidMovementAlloc(ArenaAllocator& alloc, AppContext* app_ctx, const float dt)
{
	auto& grid = app_ctx->grid;
	auto origin = app_ctx->bounds.Center();

	for (auto& fish_group : app_ctx->fish_groups)
	{
		auto in_range = fish_group.radius * fish_group.radius;

		// Adjacent cells to check in each direction
		const int cell_check_count = static_cast<int>(std::ceil(fish_group.radius / grid.cell_size));
        const int total_cell_checks = ((2 * cell_check_count) * (2 * cell_check_count) + (2 * cell_check_count));
        auto check_cells = alloc.PushArrayNonZero<Vec3Int>(total_cell_checks);
        auto check_cells_start = check_cells.begin();
        for (int dx = -cell_check_count; dx <= cell_check_count; dx++)
        {
            for (int dy = -cell_check_count; dy <= cell_check_count; dy++)
            {
                for (int dz = -cell_check_count; dz <= cell_check_count; dz++)
                {
                    *check_cells_start = {dx, dy, dz};
                    check_cells_start++;
                }
            }
        }

		for (auto& fish : fish_group.boids) {
            if (!app_ctx->bounds.IsContained(fish.position)) {
                auto to_origin = (origin - fish.position).Normalized() * fish_group.max_velocity;
                fish.vel_x += to_origin.x * dt;
                fish.vel_y += to_origin.y * dt;
                fish.vel_z += to_origin.z * dt;
                continue;
            }

            auto fish_vel = Vec3(fish.vel_x, fish.vel_y, fish.vel_z);

            Vec4 alignment_sum = Vec4::Zero();
            Vec4 cohesion_sum = Vec4::Zero();
            Vec3 separation = Vec3::Zero();

            const auto current_cell = grid.ComputeCellHash(fish.position);

            for (auto& offset : check_cells) {
                const int cell_x = current_cell % grid.width;
                const int cell_y = (current_cell / grid.width) % grid.height;
                const int cell_z = current_cell / (grid.width * grid.height);

                lookups++;
                const auto check_cell_x = cell_x + offset.x;
                const auto check_cell_y = cell_y + offset.y;
                const auto check_cell_z = cell_z + offset.z;

                // Skip any invalid cells (out of grid bounds)
                if (check_cell_x < 0 || check_cell_x >= grid.width
                    || check_cell_y < 0 || check_cell_y >= grid.height
                    || check_cell_z < 0 || check_cell_z >= grid.depth)
                    continue;

                const auto cell = check_cell_x + check_cell_y * grid.width + check_cell_z * grid.width * grid.height;
                const auto start = grid.cell_start[cell];
                const auto count = grid.cell_count[cell];

                lookup_count += count;

                for (size_t i = 0; i < count; i++) {
                    const auto other_id = grid.indices[start + i];
                    const auto &other_fish = app_ctx->all_fish[other_id];

                    // Do not count ourselves
                    if (&fish == &other_fish) continue;

                    auto direction = other_fish.position - fish.position;
                    const auto distance_squared = direction.LengthSquared();
                    if (distance_squared > in_range) continue;

                    // Note, the one (1) at the end is so we can get a Vec3 divided by the neighbour count
                    // via ProjectOrZero()
                    alignment_sum += Vec4(other_fish.vel_x, other_fish.vel_y, other_fish.vel_z, 1);
                    cohesion_sum += other_fish.position.Expand(1);
                    separation += (fish.position - other_fish.position);
                }
            }

			const auto alignment = alignment_sum.ProjectOrZero() * fish_group.alignment;
			const auto cohesion = cohesion_sum.ProjectOrZero() * fish_group.cohesion;

            separation.ClampMagnitude(fish_group.max_separation);

			auto final = alignment + cohesion + separation;

			const auto to_player = fish.position - app_ctx->player.position;
			const auto to_player_range_squared = to_player.LengthSquared();
			const auto flee_range_squared = fish_group.flee_range * fish_group.flee_range;
			if (to_player_range_squared < flee_range_squared)
			{
				final += to_player.Normalized() * fish_group.flee * (1.0f - to_player_range_squared / flee_range_squared);
			}

			fish_vel += final * dt;
            fish_vel.ClampMagnitude(fish_group.max_velocity);

			fish.vel_x = fish_vel.x;
			fish.vel_y = fish_vel.y;
			fish.vel_z = fish_vel.z;
		}
	}
}

void UpdateFish(const AppContext* app_ctx, Span<BoidGroup> fish_groups, const float dt)
{
	for (auto& fish_group : fish_groups)
	{
		for (auto& fish : fish_group.boids)
		{
			constexpr auto gate_val = 1.01;
			const auto fish_vel = Vec3(fish.vel_x, fish.vel_y, fish.vel_z);
			if (fish_vel.LengthSquared() > 0.001f)
			{
				fish.rotation = Quaternion::LookAt(fish_vel);
			}
			fish.position += fish_vel * dt;

			const auto pos = (app_ctx->renderer.ctx.camera.view_projection * fish.position.Expand<4>(1)).ProjectOrZero();

			// This gave me a performance boost of ~20 FPS on a stress test
			const uint8_t should_cull = (std::abs(pos.x) > gate_val) | (std::abs(pos.y) > gate_val) | (std::abs(pos.z) > gate_val);
			fish.flags = (fish.flags & ~BoidFlags::Cull) | (should_cull * BoidFlags::Cull);
		}
	}
}

void UpdateFishTransforms(Span<BoidGroup> fish_groups)
{
	for (auto& fish_group : fish_groups)
	{
		IRIS_ASSERT(fish_group.transforms.Size() == fish_group.boids.Size(), "Transforms and boids must be of equal length");
		fish_group.count = 0;
		auto transforms_iterator = fish_group.transforms.begin();

		for (auto& boid: fish_group.boids)
		{
			IRIS_ASSERT(transforms_iterator != fish_group.transforms.end(), "Reached end of transform data!");
			// Skip any culled fish
			if ((boid.flags & BoidFlags::Cull) != 0) continue;

			// Update transform and increment count
			*transforms_iterator = Mat4x4::RotationTranslation(boid.rotation, boid.position);
			transforms_iterator++;
			fish_group.count++;
		}
	}
}

void CullInstancedDraws(AppContext* app_ctx) {
    static constexpr float gate_val = 1.2;
    constexpr Vec4 test_point = Vec4(0, 0.5, 0, 1);
    for (auto& draw : app_ctx->instanced_draws) {
        if ((draw.flags & InstancedDrawFlags::ShouldCull) == 0) continue;

        auto matrices_start = draw.transforms.begin();
        auto matrices_end = draw.transforms.end();
        matrices_end--;
        draw.count = 0;
        while (matrices_start < matrices_end) {
            auto pos = (app_ctx->renderer.ctx.camera.view_projection * *matrices_start * test_point).ProjectOrZero();
            const uint8_t should_cull = (std::abs(pos.x) > gate_val) | (std::abs(pos.y) > gate_val) | (std::abs(pos.z) > gate_val);

            if (should_cull) {
                std::swap(*matrices_start, *matrices_end);
                matrices_end--;
            } else {
                matrices_start++;
                draw.count++;
            }
        }
    }
}

void MovePlayer(AppContext* app_ctx, const float dt)
{
	auto& camera = app_ctx->renderer.ctx.camera;
	auto& [position, pitch_and_yaw] = app_ctx->player;

	const auto movement_input = PlayerInput::GetMovementInput() * PlayerInput::MovementSpeeds;
	const auto aim_input = PlayerInput::GetAimInput();

	// Update and clamp aim
	pitch_and_yaw += aim_input * dt;
	pitch_and_yaw.y = Clamp(pitch_and_yaw.y, -30.0f, 30.0f);

	// Convert to radians
	const auto pitch_rad = Deg2Rad(pitch_and_yaw.y);
	const auto yaw_rad = Deg2Rad(pitch_and_yaw.x);

	Vec3 forward;
	forward.x = std::cos(pitch_rad) * std::sin(yaw_rad);
	forward.y = std::sin(pitch_rad);
	forward.z = std::cos(pitch_rad) * std::cos(yaw_rad);
	forward = forward.Normalized();

	const auto right = forward.Cross(-Vec3::Up());

	camera.view = Mat4x4::View(forward, position);

	Vec3 adjusted_input = forward * movement_input.z + right * movement_input.x;
	adjusted_input.y += movement_input.y;
	position += adjusted_input * dt;
}

void SimulatePlayerBuoyancy(AppContext* app_ctx, const float dt, const Vec3& strength)
{
	const auto t = iris::core::Time::elapsed;

	Vec3 buoyancy = {
		std::sin(t * 0.3f),
		std::sin(t * 0.2f + 10.0f),
		std::sin(t * 0.15f + 37.0f)
	};

	auto& camera = app_ctx->renderer.ctx.camera;
	auto camera_pos = camera.view.GetTranslation();
	camera_pos += (buoyancy * strength) * dt;
	camera.view.SetTranslation(camera_pos);
}

void UpdateCameraProjection(AppContext* app_ctx)
{
	app_ctx->renderer.ctx.camera.UpdateViewProjection();
}
#pragma endregion

void Update(const float deltaTime)
{
	// Automatically free any memory allocated this frame
	auto frame_marker = app->global_alloc.GetScopedMarker();

	const auto dt_seconds = deltaTime / 1000;
	iris::core::Time::Update(dt_seconds);

	MovePlayer(app, dt_seconds);
	SimulatePlayerBuoyancy(app, dt_seconds, Vec3(0.2));
	UpdateCameraProjection(app);

	const auto fish_groups = GetSpan<BoidGroup>(app->fish_groups);

	UpdateFish(app, fish_groups, dt_seconds);
	app->grid.RebuildGrid(fish_groups);
	BoidMovementAlloc(app->global_alloc, app, dt_seconds);
	UpdateFishTransforms(fish_groups);

    CullInstancedDraws(app);

	static constexpr float key_debounce_time = 0.5f;
	static float key_debounce = 0.0f;

	key_debounce -= dt_seconds;
	if (App::GetController().CheckButton(App::BTN_DPAD_UP) || (App::IsKeyPressed(App::KEY_TAB) && key_debounce < 0))
	{
		key_debounce = key_debounce_time;
		app->debug = !app->debug;
	}

	if (!app->debug) return;
	// Store global alloc stats before we free any allocs from this frame
	app->global_alloc_debug.StoreStats();
}

#pragma region Debug
void DebugPlayerPosition(const AppContext* app_ctx)
{
	const auto player_pos = -app_ctx->renderer.ctx.camera.view.GetTranslation();
	App::Print(10, 80, ("Player Position: " + Utils::ToString(player_pos)).c_str(), 1, 0, 0, GLUT_BITMAP_HELVETICA_10);
}

void DebugMemoryStats(AppContext* app_ctx)
{
	app_ctx->fish_alloc_debug.StoreStats();
	app_ctx->mesh_alloc_debug.StoreStats();
	app_ctx->render_alloc_debug.StoreStats();

	App::Print(10, 700, app_ctx->render_alloc_debug.GetPrintStr(), 1, 1, 1, GLUT_BITMAP_HELVETICA_12);
	App::Print(10, 712, app_ctx->mesh_alloc_debug.GetPrintStr(), 1, 1, 1, GLUT_BITMAP_HELVETICA_12);
	App::Print(10, 724, app_ctx->fish_alloc_debug.GetPrintStr(), 1, 1, 1, GLUT_BITMAP_HELVETICA_12);
	App::Print(10, 736, app_ctx->global_alloc_debug.GetPrintStr(), 1, 1, 1, GLUT_BITMAP_HELVETICA_12);
}

void DebugSpatialHashLookups()
{
	const auto average_lookup = lookups == 0 ? 0 : static_cast<float>(lookup_count) / static_cast<float>(lookups);
	App::Print(10, 600, ("Average Spatial Hash lookups per fish: " + std::to_string(average_lookup)).c_str(), 1, 1, 1, GLUT_BITMAP_HELVETICA_12);
	lookups = 0;
	lookup_count = 0;
}

void DebugFishStats(const ReadOnlySpan<BoidGroup> fish_groups)
{
	size_t group_id = 0;
	size_t total_fish = 0;
	size_t total_drawn_fish = 0;

	static char cull_percent_text[100];

	for (auto& group : fish_groups)
	{
		const size_t count = group.transforms.Size();
		total_fish += count;
		const size_t draw_count = group.count;
		total_drawn_fish += draw_count;
        const float cull_percent = static_cast<float>(count - draw_count) / static_cast<float>(count) * 100;

		snprintf(cull_percent_text, sizeof(cull_percent_text), "Group %02zu: Drawing %zu out of %zu fish (Cull: %.2f%%)", group_id, draw_count, count, cull_percent);
		App::Print(10, 400 - 10 * ++group_id, cull_percent_text, 1, 1, 1, GLUT_BITMAP_HELVETICA_10);
	}

	auto written = snprintf(cull_percent_text, sizeof(cull_percent_text), "[TOTAL: %zu (%zu GROUPS), DRAWN: %zu] (%.2f%% culled)", total_fish, fish_groups.Size(), total_drawn_fish, static_cast<float>(total_fish - total_drawn_fish) / total_fish * 100);
	App::Print(10, 400, cull_percent_text, 1, 1, 1, GLUT_BITMAP_HELVETICA_10);
	App::Print(10 + (100 - written / 2), 410, "[FISH STATS]", 1, 1, 1, GLUT_BITMAP_HELVETICA_10);
}
#pragma endregion

void DrawAllFish(Renderer& renderer, const ReadOnlySpan<BoidGroup> fish_groups)
{
	for (auto& group : fish_groups)
	{
		renderer.SubmitVerticesInstanced(group.vertices,
			group.transforms.Subspan(0, group.count).ReadOnly(),
			FishShader);
	}
}

void DrawInstancedDraws(Renderer& renderer, ReadOnlySpan<InstancedDraw> draws)
{
	for (auto& draw : draws)
	{
        renderer.SubmitVerticesInstanced(draw.vertices.ReadOnly(),
                                                  draw.transforms.Subspan(0, draw.count).ReadOnly(),
                                                  draw.shader);
    }
}

void Render()
{
	// Release draw frame memory automatically
	auto marker = app->renderer.ctx.allocator.GetScopedMarker();

	const auto fish_groups = GetReadOnlySpan<BoidGroup>(app->fish_groups);
	DrawInstancedDraws(app->renderer, GetReadOnlySpan<InstancedDraw>(app->instanced_draws));
	DrawAllFish(app->renderer, fish_groups);

	// Debug
	if (!app->debug) return;
	DebugPlayerPosition(app);
	DebugMemoryStats(app);
	DebugFishStats(fish_groups);
	DebugSpatialHashLookups();
}

void Shutdown()
{
	delete app;
}