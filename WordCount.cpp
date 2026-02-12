// WordCount.cpp

#include "WordCount.h"


// Default constructor
WordCount::WordCount() {
}

// Simple hash function. Do not modify.
size_t WordCount::hash(std::string word) const {
	size_t accumulator = 0;
	for (size_t i = 0; i < word.size(); i++) {
		accumulator += word.at(i);
	}
	return accumulator % CAPACITY;
}

int WordCount::getTotalWords() const {
	int sum = 0;
	for (size_t i = 0; i < CAPACITY; i++){
		for (const auto& l : table[i]){
			sum += l.second;
		}
	}
	return sum;
}

int WordCount::getNumUniqueWords() const {
	int count = 0;
  	for (size_t i = 0; i < CAPACITY; i++) {
   		count += table[i].size();
  	}	
  return count;
}

int WordCount::getWordCount(std::string word) const {
	std::string wordF = makeValidWord(word);
  	if (wordF == "") return 0;

  	size_t index = hash(wordF);
  	for (const auto& l : table[index]) {
    if (l.first == wordF) {
      return l.second;
    	}
	}
  	return 0;
}
	
int WordCount::incrWordCount(std::string word) {
	std::string wordF = makeValidWord(word);
  	if (wordF.empty()) return 0;

  	size_t index = hash(wordF);

  	for (auto& l : table[index]) {
    	if (l.first == wordF) {
        l.second++;
        return l.second;
    	}
  	}

  	table[index].push_back({wordF, 1});
 	return 1;
}

int WordCount::decrWordCount(std::string word) {
	std::string wordF = makeValidWord(word);
  	if (wordF.empty()) return -1;

  	size_t index = hash(wordF);

  	for (auto l = table[index].begin(); l != table[index].end(); l++) {
    	if (l->first == wordF) {
			if (l->second > 1) {
				l->second--;
				return l->second;
			} else {
				table[index].erase(l);
				return 0;
			}
    	}
  	}

 	return -1;
}

bool WordCount::isWordChar(char c) {
	return std::isalpha(static_cast<unsigned char>(c));
}

std::string WordCount::makeValidWord(std::string word) {	
    std::string result = "";
   
	int start = 0;
    while (start < (int) word.length() && !isWordChar(word[start])) start++;
    
    int end = (int)word.length() - 1;
    while (end >= start && !isWordChar(word[end])) end--;

    if (start > end) return "";
	
	for (int i = start; i <= end; i++) {
        if (isWordChar(word[i]) || word[i] == '-' || word[i] == '\'') {
            result += std::tolower(static_cast<unsigned char>(word[i]));
        }
    }

    return result;
}
