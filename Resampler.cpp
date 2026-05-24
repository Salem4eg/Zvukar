#include "Resampler.h"
#include <QtConcurrent/QtConcurrent>

Resampler::Resampler(QObject *parent)
	: QObject(parent), supportedHz(48000)
{}

Resampler::~Resampler()
{
	stopResampling();
}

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

void Resampler::resampleByParts(const AudioData& data)
{
	qDebug() << "-----Resampling started";
	if (data.hz == supportedHz)
	{
		qDebug() << "-----Resampling was not needed";
		resampledParts.push_back(std::move(data.samples));
		emit partResampled();

		return;
	}

	stop.store(false);

	resamplingFuture = QtConcurrent::run([this, data]()
	{
		int error;
		double ratio = double(supportedHz) / data.hz;

		auto state = src_new(0, data.channels, &error);
		if (!state)
		{
			throw std::exception(src_strerror(error));
		}

		int samplesPerSecond = data.hz * data.channels;
		int totalSamples = data.samples.size();
		int resampledSamplesSize = totalSamples * ratio + 1;

		SRC_DATA srcData;
		srcData.src_ratio = ratio;

		for (size_t i = 0; i < totalSamples; i += samplesPerSecond)
		{
			if (stop.load())
			{
				src_delete(state);
				return;
			}

			int samplesToProcess = std::min(samplesPerSecond, totalSamples - int(i));
			QList<float> out;
			out.resize(samplesToProcess * ratio + 1);

			srcData.data_in = data.samples.data() + i;
			srcData.input_frames = samplesToProcess / data.channels;
			srcData.data_out = out.data();
			srcData.output_frames = out.size() / data.channels;
			srcData.end_of_input = (i + samplesToProcess >= totalSamples) ? 1 : 0;

			error = src_process(state, &srcData);
			if (error)
			{
				src_delete(state);
				throw std::exception(src_strerror(error));
			}

			out.resize(srcData.output_frames_gen * data.channels);

			resampledParts.push_back(std::move(out));
			qDebug() << "-----Resampled part, size: " << resampledParts.back().size();
			emit partResampled();
		}
	});
}

void Resampler::stopResampling()
{
	stop.store(true);

	if (resamplingFuture.isRunning())
	{
		resamplingFuture.waitForFinished();
	}

	resampledParts.clear();
	qDebug() << "-----Resampling stopped";
}
// Для того, щоб уникнути ситуації, коли ресемплинг зупинений, а готова частина все одно передається до плеєра
// створений буфер у ресемплері, який синхронізований з stopResampling і не дасть старе аудіо, коли буде готуватись нове
QList<float> Resampler::takeResampledPart()
{
	if (resampledParts.isEmpty())
		return {};

	QList<float> part = std::move(resampledParts.front());
	resampledParts.pop_front();

	return part;
}


