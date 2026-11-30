#pragma once
#include "synth.h"
#include <QAudioSink>
#include <QMediaDevices>
#include <QIODevice>
#include <memory>
#include <cstring>
class AudioEngine : public QIODevice {
 std::unique_ptr<audio::Synth> synth;
 std::unique_ptr<QAudioSink> sink;
 int channels=1;
public:
 ~AudioEngine() override {if(sink)sink->stop();}
 void start(){auto dev=QMediaDevices::defaultAudioOutput();if(dev.isNull())return;QAudioFormat f;f.setSampleRate(44100);f.setChannelCount(1);f.setSampleFormat(QAudioFormat::Int16);if(!dev.isFormatSupported(f)){f=dev.preferredFormat();f.setSampleFormat(QAudioFormat::Int16);}if(!dev.isFormatSupported(f))return;channels=f.channelCount();synth=std::make_unique<audio::Synth>(f.sampleRate());open(ReadOnly);sink=std::make_unique<QAudioSink>(dev,f);sink->start(this);}
 void pause(bool p){if(sink){if(p)sink->suspend();else sink->resume();}}
 void select(int k){if(synth)synth->select(k);}
 void play(audio::Effect e){if(synth)synth->play(e);}
 void volumes(int m,int e){if(synth){synth->musicVolume=m;synth->effectsVolume=e;}}
 bool isSequential() const override{return true;}
 qint64 bytesAvailable() const override{return 8192+QIODevice::bytesAvailable();}
protected:
 qint64 readData(char *data,qint64 max) override {if(!synth)return 0;int n=int(std::min<qint64>(max/(2*channels),4096));std::array<int16_t,4096> buf{};synth->render(buf.data(),n);for(int i=0;i<n;++i)for(int c=0;c<channels;++c)std::memcpy(data+2*(i*channels+c),&buf[i],2);return n*2*channels;}
 qint64 writeData(const char*,qint64) override{return -1;}
};
