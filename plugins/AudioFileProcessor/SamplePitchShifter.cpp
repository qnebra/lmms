/*
 * SamplePitchShifter.cpp - duration-preserving pitch shifter for samples
 *
 * This file is part of LMMS - https://lmms.io
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public
 * License as published by the Free Software Foundation; either
 * version 2 of the License, or (at your option) any later version.
 */

#include "SamplePitchShifter.h"

#include <algorithm>
#include <cmath>
#include <numbers>

#include "interpolation.h"

namespace lmms
{

namespace
{

constexpr double GrainLengthSeconds = 0.08;
constexpr double MinimumLatencySeconds = 0.01;
constexpr int GrainOverlap = 2;

}

SamplePitchShifter::SamplePitchShifter(int sampleRate, double pitchRatio)
	: m_grainSize(static_cast<int>(sampleRate * GrainLengthSeconds))
	, m_latency(static_cast<int>(
		std::max(m_grainSize * (std::max(pitchRatio, 1.0) - 1.0), sampleRate * MinimumLatencySeconds)))
	, m_pitchRatio(pitchRatio)
{
	m_grainSize = std::max(m_grainSize, 1);
	m_latency = std::max(m_latency, 2);

	const auto requiredFrames = m_latency + m_grainSize + 4;
	m_ringBuffer.resize(requiredFrames);
	m_grains.reserve(GrainOverlap + 1);
}

void SamplePitchShifter::process(SampleFrame* buffer, int frames)
{
	for (int frame = 0; frame < frames; ++frame)
	{
		m_ringBuffer[m_writePosition] = buffer[frame];
		m_writePosition = (m_writePosition + 1) % m_ringBuffer.size();

		if (m_samplesUntilGrain <= 0)
		{
			spawnGrain();
			m_samplesUntilGrain += std::max(m_grainSize / GrainOverlap, 1);
		}
		--m_samplesUntilGrain;

		auto shifted = SampleFrame{};
		for (auto it = m_grains.begin(); it != m_grains.end();)
		{
			if (it->phase >= 1.0)
			{
				*it = m_grains.back();
				m_grains.pop_back();
				continue;
			}

			const auto window = std::sin(std::numbers::pi_v<double> * it->phase);
			const auto windowSquared = window * window;
			shifted[0] += static_cast<float>(sampleAt(it->position, 0) * windowSquared);
			shifted[1] += static_cast<float>(sampleAt(it->position, 1) * windowSquared);

			it->position += it->speed;
			if (it->position >= m_ringBuffer.size()) { it->position -= m_ringBuffer.size(); }
			it->phase += 1.0 / m_grainSize;
			++it;
		}

		buffer[frame] = shifted;
	}
}

float SamplePitchShifter::sampleAt(double position, int channel) const
{
	const auto index = static_cast<int>(position);
	const auto fraction = static_cast<float>(position - index);
	const auto ringSize = static_cast<int>(m_ringBuffer.size());
	const auto at = [this, ringSize](int offset) -> const SampleFrame&
	{
		const auto wrapped = (offset + ringSize) % ringSize;
		return m_ringBuffer[wrapped];
	};

	return hermiteInterpolate(
		at(index - 1)[channel],
		at(index)[channel],
		at(index + 1)[channel],
		at(index + 2)[channel],
		fraction);
}

void SamplePitchShifter::spawnGrain()
{
	auto position = m_writePosition - m_latency;
	if (position < 0) { position += m_ringBuffer.size(); }
	m_grains.push_back({static_cast<double>(position), 0.0, m_pitchRatio});
}

} // namespace lmms
