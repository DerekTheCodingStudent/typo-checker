#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <cctype>
#include <sstream>
#include <algorithm> 
using namespace std;


int main(int argc, char* argv[]) {
	if (argc != 2) {
		printf("Please pass only one argument to the executable.\n");
		return 1;
	}
	// The element accessed will correspond to the position of the letter in the alphabet
	map<int, vector<string>> wordList;
	string buffer;
	ifstream wordFile("english_words.txt");

	while(getline(wordFile, buffer)) {
		if(isalpha(buffer[0])) {
			for(char&c : buffer) {
				c = tolower(c);
			}			
			int pos = buffer[0] - 'a';
			wordList[pos].emplace_back(buffer);
		}
	}
	wordFile.close();
	ifstream userFile(argv[1]);	

	int fileLinePosition = 1;
	string word;	
	while(getline(userFile, buffer)) {
		for(char&c : buffer) {
			c = tolower(c);
		}
			
		stringstream tokenizer(buffer);

		while(tokenizer >> word) {
			int pos = word[0] - 'a';
			vector<string> subsetWordList = wordList[pos]; 
			bool isMatch = false;			
			for(string subword : subsetWordList) {
				word.erase(remove_if(word.begin(), word.end(), [](char c) { return !isalpha(c); }), word.end());
				if(subword.compare(word) == 0) {
					isMatch = true;
					break;
				}
			}

			if(isMatch == false) {
				cout << "There is a typo on line " << fileLinePosition << " with the word " << word << "." << endl;
			}
			
		}
		fileLinePosition += 1;
	}

	userFile.close();
	return 0;
}
