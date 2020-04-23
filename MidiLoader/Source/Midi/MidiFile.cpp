#include "MidiFile.h"

#include <fstream>
#include <iostream>

#include "MidiData.h"
#include "MetaEvents.h"

namespace Midi
{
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
			std::cout << "File not found  or Couldn't open file\n" << std::endl;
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
			//printf("Variable Length is: %i\n", nValue);
			return nValue;
		};

		uint32_t n32 = 0;
		uint16_t n16 = 0;
		uint8_t n8 = 0;

		inFile.read(reinterpret_cast<char*>(&n32), sizeof(n32));
		uint32_t nHeader = USwap32(n32);

		if (nHeader != 0x4D546864)
		{
			std::cout << "Not a standard midi file\n" << std::endl;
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
				inFile.close();
				return false;
			}

			inFile.read(reinterpret_cast<char*>(&n32), sizeof(n32));
			uint32_t nTrackLength = USwap32(n32);

			bool bEndOfTrack = false;

			while (!bEndOfTrack && !inFile.eof())
			{
				uint32_t nTrackDeltaTime = VariableLength();

				
				{
					//printf("Reading track\n");

					uint8_t nStatus;
					FileReadBytes(nStatus);

					if (nStatus == 0xFF) //Then we are a Meta Event
					{
						uint8_t nTrackType = 0;
						FileReadBytes(nTrackType);

						//printf("*%X%X*\n", nStatus, nTrackType);

						uint32_t nTrackDataLength = VariableLength();

						std::vector<uint8_t> trackData;

						for (uint32_t dataRead = 0; dataRead < nTrackDataLength; dataRead++)
						{
							FileReadBytes(n8);
							trackData.push_back(n8);
						}

						//------Meta Events
						if (nTrackType == 0x00)
						{
							//TODO: Fix the following
							//printf("=Sequence Event=\n");
							uint16_t s = 0;
							//s = (s | trackData[0]) << 7;
							//s = (s | trackData[1]);
							SequenceEvent sEvent(s);
							m_TrackEvents.push_back(sEvent);
						}

						else if (nTrackType == 0x01)
						{
							//printf("=Text Event=\n");
							TextEvent tEvent(trackData);
							m_TrackEvents.push_back(tEvent);
						}

						else if (nTrackType == 0x02)
						{
							//printf("=Copyright=\n");
							CopyrightEvent cEvent(trackData);
							m_TrackEvents.push_back(cEvent);
						}

						else if (nTrackType == 0x03)
						{
							//printf("=Track Name=\n");
							TrackNameEvent tnEvent(trackData);
							m_TrackEvents.push_back(tnEvent);
						}

						else if (nTrackType == 0x04)
						{
							//printf("=Instrument=\n");
							InstrumentEvent iEvent(trackData);
							m_TrackEvents.push_back(iEvent);
						}

						else if (nTrackType == 0x05)
						{
							//printf("=Lyric=\n");
							LyricEvent lEvent(trackData);
							m_TrackEvents.push_back(lEvent);
						}

						else if (nTrackType == 0x06)
						{
							//printf("=Marker=\n");
							MarkerEvent mEvent(trackData);
							m_TrackEvents.push_back(mEvent);
						}

						else if (nTrackType == 0x07)
						{
							//printf("=Cue=\n");
							CueEvent cEvent(trackData);
							m_TrackEvents.push_back(cEvent);
						}

						else if (nTrackType == 0x20)
						{
							//printf("=Channel=\n");
							ChannelEvent cEvent(trackData[0]);
							m_TrackEvents.push_back(cEvent);
						}

						else if (nTrackType == 0x21)
						{
							//printf("=Port=\n");
							PortEvent pEvent(trackData[0]);
							m_TrackEvents.push_back(pEvent);
						}

						else if (nTrackType == 0x2F)
						{
							bEndOfTrack = true;
							//printf(" =End of Track= \n");
							EndOfTrackEvent track;
							m_TrackEvents.push_back(track);
						}

						else if (nTrackType == 0x51)
						{
							//printf("=Tempo=");
							TempoEvent tEvent(trackData[0], trackData[1], trackData[2]);
							m_TrackEvents.push_back(tEvent);
						}

						else if (nTrackType == 0x54)
						{
							//printf("SMPTE\n");
							SMPTEEvent sEvent(&trackData[0]); //I know the size of this has to be 5
							m_TrackEvents.push_back(sEvent);
						}

						else if (nTrackType == 0x58)
						{
							//printf("=Time Signatrue=\n");
							TimeSignatureEvent tsE(&trackData[0]);
							m_TrackEvents.push_back(tsE);
						}

						else if (nTrackType == 0x59)
						{
							//printf("=Key Signature=\n");
							KeySignatureEvent ksE(trackData[0], trackData[1]);
							m_TrackEvents.push_back(ksE);
						}

						else if (nTrackType == 0x7F)
						{
							//printf("=Proprietary Event\n");
							ProprietaryEvent pEvent(trackData);
							m_TrackEvents.push_back(pEvent);
						}

						//Now that we made the event we can just check the event at the back of the list
						m_TrackEvents[m_TrackEvents.size() - 1].m_EventType = TrackEvent::TrackType::MetaEvent;
					}

					else if ((nStatus & 0xF0) == 0xB0 || (nStatus & 0xF0) == 0x80 || (nStatus & 0xF0) == 0x90 || (nStatus & 0xF0) == 0xA0
						|| (nStatus & 0xF0) == 0xE0)
					{
						//printf("2 byte midi\n");
							//Midi Event TODO Fix the actual check
						FileReadBytes(n16);

						MidiEvent m(nStatus, (n16 & 0xff), (n16 & 0xff00) >> 7);
						m_TrackEvents.push_back(m);
					}

					else if ((nStatus & 0xF0) == 0xC0 || (nStatus & 0xF0) == 0xD0)
					{
						//printf("1 byte midi\n");
							//Midi Event TODO Fix the actual check
						FileReadBytes(n8);

						MidiEvent m(nStatus, n8, 0);
						m_TrackEvents.push_back(m);
					}

					else if (nStatus == 0xF0 || nStatus == 0xF7)
					{
						//printf("=Sysex event=/n");
						uint32_t varlen = VariableLength();

						for (uint32_t i = 0; i < varlen; i++)
						{
							FileReadBytes(n8);
						}

						//TODO MAke a real sysex event
						TrackEvent t;
						m_TrackEvents.push_back(t); //Need to add this as a track event
					}

					//Do this check at the end
					//uint32_t nEventDeltaTime = VariableLength();
					m_TrackEvents[m_TrackEvents.size() - 1].m_DeltaTime = nTrackDeltaTime;

				}
			}

		}

		std::cout << "File Loaded Succesfully" << std::endl;
		inFile.close();
		return true;
	}
#undef FileReadBytes

};