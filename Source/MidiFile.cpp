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

	for (int t = 0; t < nTracks; t++)
	{
		MidiTrack track;

		inFile.read(reinterpret_cast<char*>(&n32), sizeof(n32));
		uint32_t nTrackHeader = USwap32(n32);

		inFile.read(reinterpret_cast<char*>(&n32), sizeof(n32));
		uint32_t nTrackLength = USwap32(n32);
		track.SetTrackLength(nTrackLength);

		uint32_t nDeltaTime = VariableLength();



		m_MidiTracks.push_back(track);
	}

	std::cout << "File Loaded Succesfully" << std::endl;
	inFile.close();
	return true;
}
#undef FileReadBytes
