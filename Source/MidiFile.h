#pragma once
#include <string>
#include <vector>

struct MidiTrack;

class MidiFile
{
	//temp public
public:
	std::vector<MidiTrack> m_MidiTracks;

public:
	MidiFile();
	MidiFile(const std::string& filename);

	~MidiFile();

	bool ParseData(const std::string& filename);
};

