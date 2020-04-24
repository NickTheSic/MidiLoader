#include <iostream>

#include "Midi/MidiFile.h"
#include "Midi/MidiData.h"

using namespace std;

int main()
{
	Midi::MidiFile m("Data/pokemon_corrupted.mid");

	cout << "\nPause...\n";
	std::cin.get();
	return 0;
}