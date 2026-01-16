///////////////////////////////////////////////////////////////////////////////
// Filename: GameTest.cpp
// Provides a demo of how to use the API
///////////////////////////////////////////////////////////////////////////////

#if BUILD_PLATFORM_WINDOWS
//------------------------------------------------------------------------
#include <windows.h> 
#endif

#include <iostream>
//------------------------------------------------------------------------
#include <math.h>  
//------------------------------------------------------------------------
#include "../ContestAPI/app.h"

#include <Core/Memory/Memory.h>
#include <Core/Math/Vectors.h>

#include "Core/Debug/Logger.h"
#include "Core/Debug/Utils.h"
#include "Core/Math/Matrix.h"
#include "Core/Math/Color.h"
#include "Core/Memory/Span.h"
#include "Graphics/Data/Mesh.h"
#include "Graphics/Rendering/Renderer.h"
//------------------------------------------------------------------------

//------------------------------------------------------------------------
// Example data....
//------------------------------------------------------------------------
CSimpleSprite* testSprite;
enum
{
	ANIM_FORWARDS,
	ANIM_BACKWARDS,
	ANIM_LEFT,
	ANIM_RIGHT,
};
//------------------------------------------------------------------------
using namespace iris::core::memory;
using namespace iris::core::math;
using namespace iris::graphics::data;
using namespace iris::graphics::rendering;

ArenaAllocator* allocator;
RenderingContext renderContext = {};

//------------------------------------------------------------------------
// Called before first update. Do any initial setup here.
//------------------------------------------------------------------------
void Init()
{
	allocator = new ArenaAllocator(GIGABYTES(2));
	//------------------------------------------------------------------------
	// Example Sprite Code....
	testSprite = App::CreateSprite("./data/TestData/Test.bmp", 8, 4);
	testSprite->SetPosition(400.0f, 400.0f);
	const float speed = 1.0f / 15.0f;
	testSprite->CreateAnimation(ANIM_BACKWARDS, speed, { 0,1,2,3,4,5,6,7 });
	testSprite->CreateAnimation(ANIM_LEFT, speed, { 8,9,10,11,12,13,14,15 });
	testSprite->CreateAnimation(ANIM_RIGHT, speed, { 16,17,18,19,20,21,22,23 });
	testSprite->CreateAnimation(ANIM_FORWARDS, speed, { 24,25,26,27,28,29,30,31 });
	testSprite->SetScale(1.0f);
	//------------------------------------------------------------------------

	constexpr float aspect = static_cast<float>(APP_VIRTUAL_WIDTH) / APP_VIRTUAL_HEIGHT;
	renderContext.camera = Camera::Perspective(60, aspect, 0.1f, 1000);
    std::cout << iris::core::debug::Utils::ToString(renderContext.camera.projection) << std::endl;
}

//------------------------------------------------------------------------
// Update your simulation here. deltaTime is the elapsed time since the last update in ms.
// This will be called at no greater frequency than the value of APP_MAX_FRAME_RATE
//------------------------------------------------------------------------
void Update(const float deltaTime)
{
	auto frame_marker = allocator->GetScopedMarker();

	//------------------------------------------------------------------------
	// Example Sprite Code....
	testSprite->Update(deltaTime);
	if (App::GetController().GetLeftThumbStickX() > 0.5f)
	{
		testSprite->SetAnimation(ANIM_RIGHT);
		float x, y;
		testSprite->GetPosition(x, y);
		x += 1.0f;
		testSprite->SetPosition(x, y);
	}
	if (App::GetController().GetLeftThumbStickX() < -0.5f)
	{
		testSprite->SetAnimation(ANIM_LEFT);
		float x, y;
		testSprite->GetPosition(x, y);
		x -= 1.0f;
		testSprite->SetPosition(x, y);
	}
	if (App::GetController().GetLeftThumbStickY() > 0.5f)
	{
		testSprite->SetAnimation(ANIM_FORWARDS);
		float x, y;
		testSprite->GetPosition(x, y);
		y += 1.0f;
		testSprite->SetPosition(x, y);
	}
	if (App::GetController().GetLeftThumbStickY() < -0.5f)
	{
		testSprite->SetAnimation(ANIM_BACKWARDS);
		float x, y;
		testSprite->GetPosition(x, y);
		y -= 1.0f;
		testSprite->SetPosition(x, y);
	}

	if (App::GetController().CheckButton(App::BTN_DPAD_UP, false))
	{
		testSprite->SetScale(testSprite->GetScale() + 0.1f);
	}
	if (App::GetController().CheckButton(App::BTN_DPAD_DOWN, false))
	{
		testSprite->SetScale(testSprite->GetScale() - 0.1f);
	}
	if (App::GetController().CheckButton(App::BTN_DPAD_LEFT, false))
	{
		testSprite->SetAngle(testSprite->GetAngle() + 0.1f);
	}
	if (App::GetController().CheckButton(App::BTN_DPAD_RIGHT, false))
	{
		testSprite->SetAngle(testSprite->GetAngle() - 0.1f);
	}
	if (App::GetController().CheckButton(App::BTN_A, true))
	{
		testSprite->SetAnimation(-1);
	}
	//------------------------------------------------------------------------
	// Sample Sound.
	//------------------------------------------------------------------------
	if (App::GetController().CheckButton(App::BTN_B, true))
	{
		App::PlayAudio("./Data/TestData/Test.wav", true);
	}
	if (App::GetController().CheckButton(App::BTN_X, true))
	{
		App::StopAudio("./Data/TestData/Test.wav");
	}
}

Span<VertexPNC> GetVerticesFromFaces(ArenaAllocator* alloc, ReadOnlySpan<Face> input)
{
	auto out = Span{alloc->PushArrayNonZero<VertexPNC>(input.Size() * 3), input.Size() * 3};
	for (size_t i = 0; i < input.Size(); i++)
	{
		out[i * 3 + 0] = input[i].vertices[0];
		out[i * 3 + 1] = input[i].vertices[1];
		out[i * 3 + 2] = input[i].vertices[2];
	}
	return out;
}

using VertexShader = Span<VertexPC>(*)(RenderingContext& context, const ReadOnlySpan<VertexPNC> input);

Span<VertexPC> PerformShaderMagic(RenderingContext& context, const ReadOnlySpan<VertexPNC> input)
{
	auto out = Span{context.allocator.PushArrayNonZero<VertexPC>(input.Size()), input.Size()};
	for (size_t i = 0; i < input.Size(); i++)
	{
		out[i].position = renderContext.camera.TransformPosition(input[i].position);
		out[i].color = input[i].color;
	}
	return out;
}

VertexShader simple = PerformShaderMagic;
VertexShader flat = [](RenderingContext& ctx, const ReadOnlySpan<VertexPNC> input) {
    auto out = Span{ctx.allocator.PushArrayNonZero<VertexPC>(input.Size()), input.Size()};
    for (size_t i = 0; i < input.Size(); i++)
    {
        out[i].position = renderContext.camera.TransformPosition(input[i].position);
        out[i].color = input[i].color * std::max(input[i].normal.Dot(-Vec4(1, 1, 0, 0).Normalized()), 1.0f);
    }
    return out;
};

//------------------------------------------------------------------------
// Add your display calls here (DrawLine,Print, DrawSprite.) 
// See App.h 
//------------------------------------------------------------------------
void Render()
{
	//------------------------------------------------------------------------
	// Example Sprite Code....
	testSprite->Draw();
	//------------------------------------------------------------------------

	//------------------------------------------------------------------------
	// Example Text.
	//------------------------------------------------------------------------
	using namespace iris::core::math;
	using namespace iris::graphics;

	static float a = 0.0f;
	float g = 1.0f;
	float b = 1.0f;
	a += 0.1f;

	auto q = Quad(1.0f, Color::Magenta());
	{
		auto marker = allocator->GetScopedMarker();

		const auto vertices = GetVerticesFromFaces(allocator, q.GetFaces());
		const auto final = flat(renderContext, vertices.ReadOnly());

		for (size_t i = 0; i < final.Size(); i += 3)
		{
			const auto& v1 = final[i];
			const auto& v2 = final[i + 1];
			const auto& v3 = final[i + 2];
			App::DrawTriangle(
				v1.position.x, v1.position.y, v1.position.z, v1.position.w,
				v2.position.x, v2.position.y, v2.position.z, v2.position.w,
				v3.position.x, v3.position.y, v3.position.z, v3.position.w,
				v1.color.r, v1.color.g, v1.color.b,
				v2.color.r, v2.color.g, v2.color.b,
				v3.color.r, v3.color.g, v3.color.b
				);
		App::Print(v1.position.x, v1.position.y, iris::core::debug::Utils::ToString(v1.position).c_str());
		App::Print(v2.position.x, v2.position.y, iris::core::debug::Utils::ToString(v2.position).c_str());
		App::Print(v3.position.x, v3.position.y, iris::core::debug::Utils::ToString(v3.position).c_str());
		}
	}


	//------------------------------------------------------------------------
	// Example Line Drawing.
	//------------------------------------------------------------------------
	for (int i = 0; i < 20; i++)
	{
		const float r = 1.0f;

		const float sx = 200 + sinf(a + i * 0.1f) * 60.0f;
		const float sy = 200 + cosf(a + i * 0.1f) * 60.0f;
		const float ex = 700 - sinf(a + i * 0.1f) * 60.0f;
		const float ey = 700 - cosf(a + i * 0.1f) * 60.0f;
		g = (float)i / 20.0f;
		b = (float)i / 20.0f;
		App::DrawLine(sx, sy, ex, ey, r, g, b);
	}

	//------------------------------------------------------------------------
	// Example Triangle Drawing.
	//------------------------------------------------------------------------
	App::DrawTriangle(600.0f, 300.0f, -1, 1, 650.0f, 400.0f, 0, 1, 700.0f, 300.0f, 0, 1, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f);
	App::DrawTriangle(500.0f, 300.0f, 0, 1, 550.0f, 450.0f, 0.5, 1, 700.0f, 340.0f, -0.5, 1, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f);
	App::DrawTriangle(800.0f, 300.0f, 0, 1, 850.0f, 400.0f, 0, 1, 900.0f, 300.0f, 0, 1, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, true);
}
//------------------------------------------------------------------------
// Add your shutdown code here. Called when the APP_QUIT_KEY is pressed.
// Just before the app exits.
//------------------------------------------------------------------------
void Shutdown()
{
	//------------------------------------------------------------------------
	// Example Sprite Code....
	delete testSprite;
	//------------------------------------------------------------------------
}