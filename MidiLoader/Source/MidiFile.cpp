#include "MidiFile.h"

#include <fstream>
#include <iostream>

#include "MidiData.h"

MidiFile::MidiFile()
{

}

MidiFile::MidiFile(const std::string& filename)
{
	ParseData(filename);
}

MidiFile::~MidiFile()
{

}


#define FileReadBytes(n); inFile.read(reinterpret_cast<char*>(&n), sizeof(n));
bool MidiFile::ParseData(const std::string& filename)
{
	std::ifstream inFile;
	inFile.open(filename, std::ios::in | std::ios::binary);

	if (!inFile.is_open())
	{
		std::cout << "File not found  or Couldn't open file" << std::endl;
		return false;
	}

	//Helper Functions
	auto USwap32 = [](uint32_t n)
	{
		return (((n >> 24) & 0xFF) |
			((n >> 8) & 0xFF00) |
			((n << 8) & 0xFF0000) |
			((n << 24) & 0xFF000000));
	};

	auto USwap16 = [](uint16_t n)
	{
		return(((n >> 8) & 0xFF) |
			((n << 8) & 0xFF00));
	};

	auto VariableLength = [&inFile]()
	{
		uint32_t nValue = 0;
		uint8_t nGet = 0;

		inFile.read(reinterpret_cast<char*>(&nGet), sizeof(nGet));

		nValue = nGet;

		if (nGet & 0x80)
		{
			nValue &= 0x7f;

			do
			{
				inFile.read(reinterpret_cast<char*>(&nGet), sizeof(nGet));

				nValue = (nValue << 7) | (nGet & 0x7f);

			} while (nGet & 0x80);
		}

		return nValue;
	};

	uint32_t n32 = 0;
	uint16_t n16 = 0;

	inFile.read(reinterpret_cast<char*>(&n32), sizeof(n32));
	uint32_t nHeader = USwap32(n32);

	if (nHeader != 0x4D546864)
	{
		std::cout << "Not a standard midi file" << std::endl;
		inFile.close();
		return false;
	}

	inFile.read(reinterpret_cast<char*>(&n32), sizeof(n32));
	uint32_t nHeaderLength = USwap32(n32);

	inFile.read(reinterpret_cast<char*>(&n16), sizeof(n16));
	uint16_t nFormat = USwap16(n16);

	inFile.read(reinterpret_cast<char*>(&n16), sizeof(n16));
	uint16_t nTracks = USwap16(n16);

	inFile.read(reinterpret_cast<char*>(&n16), sizeof(n16));
	int16_t nDivision = USwap16(n16);

	for (uint16_t t = 0; t < nTracks; t++)
	{
		std::cout << "==New Track==" << std::endl;

		//Read track header
		inFile.read(reinterpret_cast<char*>(&n32), sizeof(n32));
		uint32_t nTrackHeader = USwap32(n32);

		if (nTrackHeader != 0x4D54726B)
		{
			std::cout << "Didn't read the Track header" << std::endl;
			//printf("Track Header: %X", nTrackHeader);
			inFile.close();
			return false;
		}

		inFile.read(reinterpret_cast<char*>(&n32), sizeof(n32));
		uint32_t nTrackLength = USwap32(n32);

		uint32_t nDeltaTime = VariableLength();

		for (uint32_t trackLen = 0; trackLen < nTrackLength; trackLen++)
		{
			std::cout << " =New Event= " << std::endl;
			bool bEndOfTrack = false;

			while (!bEndOfTrack || !inFile.eof())
			{
				uint8_t nStatus;
				FileReadBytes(nStatus);

				uint32_t nTrackVariableLength = VariableLength();

				if (nStatus == 0xFF)
				{
					uint8_t nTrackType = 0;
					FileReadBytes(nTrackType);

					//------Meta Events
					if (nTrackType == 0x00)
					{
						printf("=Sequence Event=");
						SequenceEvent sEvent;
						m_TrackEvents.push_back(sEvent);
					}

					if (nTrackType == 0x01)
					{
						printf("=Text Event=");
						TextEvent tEvent;
						m_TrackEvents.push_back(tEvent);
					}

					if (nTrackType == 0x02)
					{
						printf("=Copyright=");
						CopyrightEvent cEvent;
						m_TrackEvents.push_back(cEvent);
					}

					if (nTrackType == 0x03)
					{
						printf("=Track Name=");
						TrackNameEvent tnEvent;
						m_TrackEvents.push_back(tnEvent);
					}

					if (nTrackType == 0x04)
					{
						printf("=Instrument=");
						InstrumentEvent iEvent;
						m_TrackEvents.push_back(iEvent);
					}

					if (nTrackType == 0x05)
					{
						printf("=Lyric=");
						LyricEvent lEvent;
						m_TrackEvents.push_back(lEvent);
					}

					if (nTrackType == 0x06)
					{
						printf("=Marker=");
						MarkerEvent mEvent;
						m_TrackEvents.push_back(mEvent);
					}

					if (nTrackType == 0x07)
					{
						printf("=Cue=");
						CueEvent cEvent;
						m_TrackEvents.push_back(cEvent);
					}

					if (nTrackType == 0x20)
					{
						printf("=Channel=");
						ChannelEvent cEvent;
						m_TrackEvents.push_back(cEvent);
					}

					if (nTrackType == 0x21)
					{
						printf("=Port=");
						PortEvent pEvent;
						m_TrackEvents.push_back(pEvent);
					}

					if (nTrackType == 0x2F)
					{
						printf(" =End of Track= ");
						EndOfTrackEvent track;
						m_TrackEvents.push_back(track);
						bEndOfTrack = true;
					}

					if (nTrackType == 0x51)
					{
						printf("=Tempo=");
						TempoEvent tEvent;
						m_TrackEvents.push_back(tEvent);
					}

					if (nTrackType == 0x54)
					{
						printf("SMPTE\n");
						SMPTEEvent sEvent;
						m_TrackEvents.push_back(sEvent);
					}

					if (nTrackType == 0x58)
					{
						TimeSignatureEvent tsE;
						m_TrackEvents.push_back(tsE);
					}

					if (nTrackType == 0x59)
					{
						KeySignatureEvent ksE;
						m_TrackEvents.push_back(ksE);
					}

					if (nTrackType == 0x7F)
					{
						ProprietaryEvent pEvent;
						m_TrackEvents.push_back(pEvent);
					}
				}
			} 
		}

	}

	std::cout << "File Loaded Succesfully" << std::endl;
	inFile.close();
	return true;
}
#undef FileReadBytes
