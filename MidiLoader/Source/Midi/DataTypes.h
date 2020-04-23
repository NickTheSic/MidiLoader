#pragma once

namespace Midi
{
	struct Tempo
	{
		uint8_t t1;
		uint8_t t2;
		uint8_t t3;

		inline uint32_t Value();

		Tempo operator= (const uint32_t& val);
		Tempo operator= (const Tempo& t);
	};

	struct SMPTEOffset
	{
		uint8_t hours;
		uint8_t minutes;
		uint8_t seconds;
		uint8_t frames;
		uint8_t subframes;

		SMPTEOffset operator= (const SMPTEOffset& sm);
	};


	struct TimeSignature
	{
		uint8_t numerator;
		uint8_t denominator;
		uint8_t click;
		uint8_t quaternote;

		TimeSignature operator= (const TimeSignature& t);
	};
}