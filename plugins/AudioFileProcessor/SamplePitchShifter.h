/*
 * SamplePitchShifter.h - duration-preserving pitch shifter for samples
 *
 * This file is part of LMMS - https://lmms.io
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public
 * License as published by the Free Software Foundation; either
 * version 2 of the License, or (at your option) any later version.
 */

#ifndef LMMS_SAMPLE_PITCH_SHIFTER_H
#define LMMS_SAMPLE_PITCH_SHIFTER_H

#include <vector>

#include "SampleFrame.h"

namespace lmms
{

class SamplePitchShifter
{
public:
	SamplePitchShifter(int sampleRate, double pitchRatio);

	void process(SampleFrame* buffer, int frames);

private:
	struct Grain
	{
		double position;
		double phase;
		double speed;
	};

	float sampleAt(double position, int channel) const;
	void spawnGrain();

	std::vector<SampleFrame> m_ringBuffer;
	std::vector<Grain> m_grains;
	int m_writePosition = 0;
	int m_grainSize = 0;
	int m_latency = 0;
	int m_samplesUntilGrain = 0;
	double m_pitchRatio;
};

} // namespace lmms

#endif // LMMS_SAMPLE_PITCH_SHIFTER_H
