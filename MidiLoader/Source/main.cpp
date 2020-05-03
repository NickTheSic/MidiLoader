#include <iostream>

#include "Midi/MidiFile.h"

using namespace std;

int main()
{
	Midi::MidiFile m("Data/Simple.mid");

	m.SaveCopyMidi("Data/SimpleCopyTest.mid");

	cout << "\nPause...\n";
	std::cin.get();
	return 0;
}