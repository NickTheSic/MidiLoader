#include <iostream>

#include "MidiFile.h"
#include "MidiData.h"

using namespace std;

int main()
{
	MidiFile m("Data/Simple.mid");

	cout << "\nPause...\n";
	std::cin.get();
	return 0;
}