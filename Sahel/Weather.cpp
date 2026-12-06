#include "Weather.h"
#include "Level.h"
#include <array>
#include <cmath>

#define WEATHER_TIME_RATIO 0.0005f

struct AmbientKeyframe {
    float hour;
    float r;
    float g;
    float b;

    // Converts 0-255 values to 0.0f-1.0f at compile time
    constexpr AmbientKeyframe(float h, float red, float green, float blue)
        : hour(h), r(red / 255.0f), g(green / 255.0f), b(blue / 255.0f) {}
};

Weather::Weather() = default;

void Weather::init(Level& level)
{
	m_ambient = { 1.0f, 1.0f, 1.0f };
    m_dynamic = false;
    m_time = 0.0f;
}

void Weather::update(float deltaTime)
{
	if (m_dynamic) {
		m_time += deltaTime * WEATHER_TIME_RATIO;
		if (m_time >= 24.0f) m_time = 0.0f;

		timeToAmbient();
	}
}

void Weather::timeToAmbient()
{
    static constexpr std::array<AmbientKeyframe, 7> kKeyframes = { {
        {  0.0f,  20.0f,  20.0f,  20.0f },
        {  4.0f,  30.0f,  30.0f,  30.0f },
        {  6.0f, 122.0f, 145.0f, 165.0f },
        { 12.0f, 255.0f, 255.0f, 255.0f },
        { 18.0f, 250.0f, 214.0f, 165.0f },
        { 20.0f,  35.0f,  30.0f,  30.0f },
        { 24.0f,  20.0f,  20.0f,  20.0f }
    } };

    for (std::size_t i = 0; i + 1 < kKeyframes.size(); ++i)
    {
        const auto& start = kKeyframes[i];
        const auto& end = kKeyframes[i + 1];

        if (m_time < end.hour)
        {
            const float t = (m_time - start.hour) / (end.hour - start.hour);
            m_ambient.r = std::lerp(start.r, end.r, t);
            m_ambient.g = std::lerp(start.g, end.g, t);
            m_ambient.b = std::lerp(start.b, end.b, t);
            return;
        }
    }
}

std::string Weather::getStrTime()
{
	int hour = (int)m_time;
	int min = (int)((m_time - hour) * 60);
	std::string strHour = hour < 10 ? "0" + std::to_string(hour) : std::to_string(hour);
	std::string strMin = min < 10 ? "0" + std::to_string(min) : std::to_string(min);
	return strHour + ":" + strMin;
}
