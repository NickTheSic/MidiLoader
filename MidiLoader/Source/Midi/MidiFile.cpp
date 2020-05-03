#include "MidiFile.h"

#include <fstream>
#include <iostream>

#include "MidiData.h"
#include "MetaEvents.h"
#include "DataTypes.h"

namespace Midi
{
	MidiFile::MidiFile()
	{

	}

	MidiFile::MidiFile(const std::string& filename)
	{
		LoadMidi(filename);
	}

	MidiFile::~MidiFile()
	{

	}

#define FileReadBytes(n); inFile.read(reinterpret_cast<char*>(&n), sizeof(n));
	bool MidiFile::LoadMidi(const std::string& filename)
	{
		std::ifstream inFile;
		inFile.open(filename, std::ios::in | std::ios::binary);

		if (!inFile.is_open())
		{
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
		uint8_t n8 = 0;

		inFile.read(reinterpret_cast<char*>(&n32), sizeof(n32));
		uint32_t nHeader = USwap32(n32);

		if (nHeader != 0x4D546864)
		{
			inFile.close();
			return false;
		}

		inFile.read(reinterpret_cast<char*>(&n32), sizeof(n32));
		uint32_t nHeaderLength = USwap32(n32);

		inFile.read(reinterpret_cast<char*>(&n16), sizeof(n16));
		nFormat = USwap16(n16);

		inFile.read(reinterpret_cast<char*>(&n16), sizeof(n16));
		nTracks = USwap16(n16);

		inFile.read(reinterpret_cast<char*>(&n16), sizeof(n16));
		nDivision = USwap16(n16);

		for (uint16_t t = 0; t < nTracks; t++)
		{
			//Read track header
			inFile.read(reinterpret_cast<char*>(&n32), sizeof(n32));
			uint32_t nTrackHeader = USwap32(n32);

			if (nTrackHeader != 0x4D54726B)
			{
				inFile.close();
				return false;
			}

			inFile.read(reinterpret_cast<char*>(&n32), sizeof(n32));
			uint32_t nTrackLength = USwap32(n32);

			bool bEndOfTrack = false;

			while (!bEndOfTrack && !inFile.eof())
			{
				uint32_t nTrackDeltaTime = VariableLength();

				uint8_t nStatus;
				FileReadBytes(nStatus);

				if (nStatus == 0xFF) //Then we are a Meta Event
				{
					uint8_t nTrackType = 0;
					FileReadBytes(nTrackType);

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
						uint16_t s = 0;
						s = (s | trackData[0]) << 7;
						s = (s | trackData[1]);
						SequenceEvent sEvent(s);
						m_TrackEvents.push_back(sEvent);
					}

					else if (nTrackType == 0x01)
					{
						TextEvent tEvent(trackData);
						m_TrackEvents.push_back(tEvent);
					}

					else if (nTrackType == 0x02)
					{
						CopyrightEvent cEvent(trackData);
						m_TrackEvents.push_back(cEvent);
					}

					else if (nTrackType == 0x03)
					{
						TrackNameEvent tnEvent(trackData);
						m_TrackEvents.push_back(tnEvent);
					}

					else if (nTrackType == 0x04)
					{
						InstrumentEvent iEvent(trackData);
						m_TrackEvents.push_back(iEvent);
					}

					else if (nTrackType == 0x05)
					{
						LyricEvent lEvent(trackData);
						m_TrackEvents.push_back(lEvent);
					}

					else if (nTrackType == 0x06)
					{
						MarkerEvent mEvent(trackData);
						m_TrackEvents.push_back(mEvent);
					}

					else if (nTrackType == 0x07)
					{
						CueEvent cEvent(trackData);
						m_TrackEvents.push_back(cEvent);
					}

					else if (nTrackType == 0x20)
					{
						ChannelEvent cEvent(trackData[0]);
						m_TrackEvents.push_back(cEvent);
					}

					else if (nTrackType == 0x21)
					{
						PortEvent pEvent(trackData[0]);
						m_TrackEvents.push_back(pEvent);
					}

					else if (nTrackType == 0x2F)
					{
						bEndOfTrack = true;
						EndOfTrackEvent track;
						m_TrackEvents.push_back(track);
					}

					else if (nTrackType == 0x51)
					{
						TempoEvent tEvent(trackData[0], trackData[1], trackData[2]);
						m_TrackEvents.push_back(tEvent);
					}

					else if (nTrackType == 0x54)
					{
						SMPTEEvent sEvent(&trackData[0]); //I know the size of this has to be 5
						m_TrackEvents.push_back(sEvent);
					}

					else if (nTrackType == 0x58)
					{
						TimeSignatureEvent tsE(&trackData[0]);
						m_TrackEvents.push_back(tsE);
					}

					else if (nTrackType == 0x59)
					{
						KeySignatureEvent ksE(trackData[0], trackData[1]);
						m_TrackEvents.push_back(ksE);
					}

					else if (nTrackType == 0x7F)
					{
						ProprietaryEvent pEvent(trackData);
						m_TrackEvents.push_back(pEvent);
					}

					//Now that we made the event we can just check the event at the back of the list
					//m_TrackEvents[m_TrackEvents.size() - 1].m_EventType = TrackEvent::TrackType::MetaEvent;
				}

				else if ((nStatus & 0xF0) == 0xB0 || (nStatus & 0xF0) == 0x80 || (nStatus & 0xF0) == 0x90 || (nStatus & 0xF0) == 0xA0
					|| (nStatus & 0xF0) == 0xE0)
				{
					//Midi Event TODO Fix the actual check
					FileReadBytes(n16);
					MidiEvent m(nStatus, (n16 & 0xff), (n16 & 0xff00) >> 7);
					m_TrackEvents.push_back(m);
				}

				else if ((nStatus & 0xF0) == 0xC0 || (nStatus & 0xF0) == 0xD0)
				{
					FileReadBytes(n8);
					MidiEvent m(nStatus, n8, 0);
					m_TrackEvents.push_back(m);
				}
				else if (nStatus == 0xF0 || nStatus == 0xF7)
				{
					uint32_t varlen = VariableLength();
					std::vector<uint8_t> trackData;

					for (uint32_t i = 0; i < varlen; i++)
					{
						FileReadBytes(n8);
						trackData.push_back(n8);
					}
					//TODO Close enough to a real sysex event
					SysexEvent t(trackData);
					m_TrackEvents.push_back(t);
				}
				m_TrackEvents[m_TrackEvents.size() - 1].m_DeltaTime = nTrackDeltaTime;
			}
		}
		inFile.close();
		return true;
	}
#undef FileReadBytes

	bool MidiFile::SaveCopyMidi(const std::string& filename)
	{
		std::ofstream outFile(filename, std::ios::out | std::ios::binary | std::ios::trunc);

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

		if (outFile.is_open())
		{
			uint32_t n32 = 0x6468544D;
			uint16_t n16 = 0;

			outFile.write( (char*)&n32, sizeof(n32));

			n32 = 6;
			n32 = USwap32(n32);
			outFile.write((char*)&n32, sizeof(n32));
			//outFile << n32;

#define OutFileWrite(val) outFile.write((char*)&val, sizeof(val));

			n16 = USwap16(nFormat);
			OutFileWrite(n16);
			//outFile << n16;

			n16 = USwap16(nTracks);
			OutFileWrite(n16);
			//outFile << n16;

			n16 = USwap16(nDivision);
			OutFileWrite(n16);
			//outFile << n16;

			for (uint16_t t = 0; t < nTracks; t++)
			{
				n32 = 0x6B72544D;
				OutFileWrite(n32);

				//SAVE the midi file here
				std::vector<uint8_t> midiData;
				m_TrackEvents[t].GetSaveData(midiData);
				n16 = USwap16(midiData.size());
				OutFileWrite(n16);

				for (uint8_t val : midiData)
					OutFileWrite(val);

			}

			outFile.close();
			return true;
		}
		
		outFile.close();
		return false;
	}

};