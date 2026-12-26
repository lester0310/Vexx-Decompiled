#ifndef GAME_SOUND_PARMS_HPP
#define GAME_SOUND_PARMS_HPP
// The parameters of the sound objects. ItemObject.cpp writes the class tables; the methods are in engine_audio_containers_suite.cpp.
// audio_driver.hpp includes this after CGameClassAllocator.
#pragma interface

// The 3D parameters of an object, 52 bytes in the file.
class SL_3DParms {
public:
    float parms[13];
    // 52: virtual table
    void Load3DParmsFromBuffer(const char* buffer);
    virtual ~SL_3DParms();
    virtual int ParmSize();
};

// The parameters of an object as they are in the file. Each type of object has its own class.
class SL_Parms : public CGameClassAllocator {
public:
    int priority;  // 4
    float volume;  // 8, a factor
    float volumeVariance;  // 12, the largest random change of the volume
    float pitch;  // 16, this one and the next two are added to the value of the instance
    float pitchVariance;   // 20
    float pitchStep;       // 24
    float pan;  // 28
    float panVariance;     // 32
    float panPosition;  // 36, for PARM_2
    float panPositionVariance;  // 40
    float parm11;  // 44
    float parm12;  // 48
    int field52;
    SL_3DParms* parms3D;  // 56
    // 60: virtual table
    SL_Parms(const char* buffer);
    virtual ~SL_Parms();
    virtual int ParmSize();
    virtual int LoopCount();
    virtual void LoopCount(int);
    virtual int LoopStart();
    virtual void LoopStart(unsigned int);
    virtual int LoopEnd();
    virtual void LoopEnd(unsigned int);
    virtual int Frequency();
    virtual void Frequency(unsigned int);
    virtual float MinDistance();
    virtual void MinDistance(float);
    virtual float MaxDistance();
    virtual void MaxDistance(float);
    virtual float InnerAngle();
    virtual void InnerAngle(float);
    virtual float OuterAngle();
    virtual void OuterAngle(float);
    virtual int OuterVolume();
    virtual void OuterVolume(int);
    virtual float Occlusion();
    virtual void Occlusion(float);
    virtual float Obstruction();
    virtual void Obstruction(float);
    virtual float PlayChance();
    virtual void PlayChance(float);
    virtual float TimeValue();
    virtual void TimeValue(float);
    virtual float TimeVariance();
    virtual void TimeVariance(float);
    virtual int Polyphony();
    virtual void Polyphony(unsigned int);
    virtual int PolyValue();
    virtual int MaxPlayCount();
    virtual void MaxPlayCount(unsigned int);
    virtual int NumItems();
    virtual void NumItems(unsigned int);
    virtual int NumVars();
    virtual void NumVars(unsigned int);
    virtual int BlockAlign();
    virtual void BlockAlign(unsigned short);
    virtual int SampleFmt();
};
class SL_StreamParms : public SL_Parms {
public:
    int parms64[2];
    int sampleRate;             // 72
    unsigned short interleave;  // 76
    SL_StreamParms(const char* buffer, bool is3D, const char* buffer3D);
    virtual ~SL_StreamParms();
    virtual int ParmSize();
    virtual int Frequency();
    virtual void Frequency(unsigned int);
    virtual float TimeValue();
    virtual float TimeVariance();
    virtual int BlockAlign();
    virtual void BlockAlign(unsigned short);
};
class SL_DigitalParms : public SL_Parms {
public:
    int parms64[6];
    int sampleRate;             // 88
    unsigned short interleave;  // 92
    SL_DigitalParms(const char* buffer, bool is3D, const char* buffer3D);
    virtual ~SL_DigitalParms();
    virtual int ParmSize();
    virtual int LoopStart();
    virtual void LoopStart(unsigned int);
    virtual int LoopEnd();
    virtual void LoopEnd(unsigned int);
    virtual int Frequency();
    virtual void Frequency(unsigned int);
    virtual float PlayChance();
    virtual void PlayChance(float);
    virtual float TimeValue();
    virtual float TimeVariance();
    virtual int Polyphony();
    virtual void Polyphony(unsigned int);
    virtual int PolyValue();
    virtual int MaxPlayCount();
    virtual void MaxPlayCount(unsigned int);
    virtual int BlockAlign();
    virtual void BlockAlign(unsigned short);
};
class SL_SequenceParms : public SL_Parms {
public:
    int parms64[3];
    SL_SequenceParms(const char* buffer);
    virtual ~SL_SequenceParms();
    virtual int ParmSize();
};
class SL_ListParms : public SL_Parms {
public:
    int numberOfItems;
    int numberOfVariances;
    int parms72[3];
    SL_ListParms(const char* buffer);
    virtual ~SL_ListParms();
    virtual int ParmSize();
    virtual float TimeValue();
    virtual void TimeValue(float);
    virtual float TimeVariance();
    virtual void TimeVariance(float);
    virtual int Polyphony();
    virtual void Polyphony(unsigned int);
    virtual int PolyValue();
    virtual int MaxPlayCount();
    virtual void MaxPlayCount(unsigned int);
    virtual int NumItems();
    virtual void NumItems(unsigned int);
    virtual int NumVars();
    virtual void NumVars(unsigned int);
};
class SL_ParmsMic {
public:
    int parms[15];
    // 60: virtual table
    SL_ParmsMic(const char* buffer);
    virtual ~SL_ParmsMic();
    virtual int ParmSize();
};

#endif
