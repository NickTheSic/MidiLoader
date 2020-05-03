#include <stdint.h>
#include "DataTypes.h"

namespace Midi
{
	//--------Tempo 
	uint32_t Tempo::Value()
	{
		uint32_t t = 0;
		t |= t1 << 16;
		t |= t2 << 8;
		t |= t3;
		return t;
	}

	Tempo Tempo::operator=(const uint32_t& val)
	{
		t1 = (val >> 16) & 0xff;
		t2 = (val >> 8) & 0xff;
		t3 = val & 0xff;
		return *this;
	}

	Tempo Tempo::operator=(const Tempo& t)
	{
		t1 = t.t1;
		t2 = t.t2;
		t3 = t.t3;

		return *this;
	}

	//------- Operator=
	SMPTEOffset SMPTEOffset::operator=(const SMPTEOffset& sm)
	{
		hours = sm.hours;
		minutes = sm.minutes;
		seconds = sm.seconds;
		frames = sm.frames;
		subframes = sm.subframes;

		return *this;
	}

	TimeSignature TimeSignature::operator=(const TimeSignature& t)
	{
		numerator = t.numerator;
		denominator = t.denominator;
		click = t.click;
		quaternote = t.quaternote;
		return *this;
	}
}
