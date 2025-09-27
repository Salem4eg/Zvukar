#include "Resampler.h"

Resampler::Resampler(QObject *parent)
	: QObject(parent), supportedHz(48000)
{}

Resampler::~Resampler()
{}

void Resampler::resampleAudio(AudioData & data)
{
	if (data.hz == supportedHz)
		return;

	double ratio = double(supportedHz) / data.hz;
	QList<float> out;
	out.resize(data.samples.size() * ratio + 1);

	SRC_DATA srcData;
	srcData.data_in = data.samples.data();
	srcData.data_out = out.data();
	srcData.input_frames = data.samples.size() / data.channels;
	srcData.output_frames = out.size() / data.channels;
	srcData.src_ratio = ratio;
	srcData.end_of_input = 1;

	int error = src_simple(&srcData, 0, 2);
	if (error)
	{
		throw std::exception(src_strerror(error));
	}

	out.resize(srcData.output_frames_gen * data.channels);
	data.samples = out;
	data.hz = supportedHz;
	data.position = 0;
}

