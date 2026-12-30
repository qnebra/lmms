INCLUDE(BuildPlugin)

BUILD_PLUGIN(audiofileprocessor
	AudioFileProcessor.cpp
	AudioFileProcessor.h
	AudioFileProcessorView.cpp
	AudioFileProcessorView.h
	AudioFileProcessorWaveView.cpp
	AudioFileProcessorWaveView.h
	SamplePitchShifter.cpp
	SamplePitchShifter.h
	MOCFILES AudioFileProcessor.h AudioFileProcessorView.h AudioFileProcessorWaveView.h
	EMBEDDED_RESOURCES *.png
)
