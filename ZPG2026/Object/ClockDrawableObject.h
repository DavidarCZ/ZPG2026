/**
 * @file ClockDrawableObject.h
 *
 * @author SKL0067
 **/
#pragma once

#include "DrawableObject.h"
#include <chrono>
#include <ctime>

class ClockDrawableObject final : public DrawableObject
{
public:
	ClockDrawableObject(ShaderProgram* program, Model* model)
		: DrawableObject(program, model),
		  clockProgram(program)
	{
	}

	void draw(const RenderContext& context) override
	{
		updateHandAngles();
		clockProgram->setUniform("redHandAngle", redHandAngle);
		clockProgram->setUniform("greenHandAngle", greenHandAngle);
		clockProgram->setUniform("blueHandAngle", blueHandAngle);
		DrawableObject::draw(context);
	}

private:
	void updateHandAngles()
	{
		const auto now = std::chrono::system_clock::now();
		const std::time_t timeValue = std::chrono::system_clock::to_time_t(now);
		std::tm localTime{};
		localtime_s(&localTime, &timeValue);

		const auto milliseconds = std::chrono::duration_cast<std::chrono::milliseconds>(
			now.time_since_epoch()).count() % 1000;
		const float seconds = static_cast<float>(localTime.tm_sec) + static_cast<float>(milliseconds) / 1000.0f;
		const float minutes = static_cast<float>(localTime.tm_min) + seconds / 60.0f;
		const float hours = static_cast<float>(localTime.tm_hour % 12) + minutes / 60.0f;

		redHandAngle = -seconds * 6.0f;
		greenHandAngle = -minutes * 6.0f;
		blueHandAngle = -hours * 30.0f;
	}

	ShaderProgram* clockProgram;
	float redHandAngle = 0.0f;
	float greenHandAngle = 0.0f;
	float blueHandAngle = 0.0f;
};
