#include <fstream>
#include <string>
#include <vector>

void string_tolower(std::string& word) {
    for (char& letter : word) {
        letter = std::tolower(letter);
    }
}

void alphabetize(std::vector<std::string>& words) {
    for (std::string& word : words) string_tolower(word);

    // Insertion Sort
    for (int i = 1; i < words.size(); i++) {
        std::string key = words[i];
        std::size_t j = i - 1;

        while (j >= 0 && key < words[j]) {
            words[j + 1] = words[j];
            j--;
        }
        
        words[j + 1] = key;
    }
}

int main() {
    // Open Read File
    std::ifstream in_file("text.txt");

    // Extract Words
    std::vector<std::string> words;
    std::string word;
    while (in_file >> word) words.push_back(word);

    // Alphabetize Words
    alphabetize(words);

    // Write
    std::ofstream out_file("text_alphabetized.txt");
    for (const std::string& word : words) out_file << word << " ";

    return 0;
}
