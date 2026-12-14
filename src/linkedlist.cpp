#include "sentiment_analysis.hpp"
#include <chrono>  // For timing

// WordFreqNode Constructor
WordFreqNode::WordFreqNode(const string& w, int c) : word(w), count(c), next(nullptr) {}

// WordFreqList Constructor
WordFreqList::WordFreqList() {
    head = nullptr;
}

// Insert a word into the linked list in sorted order based on frequency
void WordFreqList::insert(const string& word, int count) {
    WordFreqNode* newNode = new WordFreqNode(word, count);
    if (!head || head->count > count) {
        newNode->next = head;
        head = newNode;
    } else {
        WordFreqNode* current = head;
        while (current->next && current->next->count <= count) {
            current = current->next;
        }
        newNode->next = current->next;
        current->next = newNode;
    }
}

// Check if a word exists in the list
bool WordFreqList::exists(const string& word) {
    WordFreqNode* temp = head;
    while (temp) {
        if (temp->word == word) {
            return true;
        }
        temp = temp->next;
    }
    return false;
}

// Write the word frequencies to the output file
void WordFreqList::writeToFile(ofstream& outputFile) {
    WordFreqNode* temp = head;
    while (temp != nullptr) {
        outputFile << temp->word << " = " << temp->count << " times" << endl;
        temp = temp->next;
    }
}

// Get the minimum used word
string WordFreqList::getMinWord() {
    return head ? head->word : "";
}

// Get the maximum used word
string WordFreqList::getMaxWord() {
    WordFreqNode* temp = head;
    while (temp && temp->next != nullptr) {
        temp = temp->next;
    }
    return temp ? temp->word : "";
}

// Get the minimum word count
int WordFreqList::getMinCount() {
    return head ? head->count : 0;
}

// Get the maximum word count
int WordFreqList::getMaxCount() {
    WordFreqNode* temp = head;
    while (temp && temp->next != nullptr) {
        temp = temp->next;
    }
    return temp ? temp->count : 0;
}

// Node Constructor
Node::Node() : next(nullptr) {}

// LinkedList Constructor
LinkedList::LinkedList() {
    head = nullptr;
}

// Insert new data into the linked list
void LinkedList::insert(string value, int rating, int sentimentScore, const WordFreqList& positiveWords, const WordFreqList& negativeWords) {
    Node* newNode = new Node();
    newNode->data = value;
    newNode->rating = rating;
    newNode->sentimentScore = sentimentScore;
    newNode->positiveWords = positiveWords;
    newNode->negativeWords = negativeWords;
    if (!head) {
        head = newNode;
    } else {
        Node* temp = head;
        while (temp->next) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

// Write the linked list to the results.txt file
void LinkedList::writeToFile(const string& filename) {
    ofstream outputFile(filename);
    if (!outputFile.is_open()) {
        cerr << "Error: Cannot open output file: " << filename << endl;
        return;
    }

    Node* temp = head;
    while (temp != nullptr) {
        outputFile << "Review: " << temp->data << endl;
        outputFile << "Rating: " << temp->rating << endl;

        // Display positive words
        outputFile << "Positive Words = " << countWords(temp->positiveWords.head) << ":" << endl;
        temp->positiveWords.writeToFile(outputFile);

        // Display negative words
        outputFile << "Negative Words = " << countWords(temp->negativeWords.head) << ":" << endl;
        temp->negativeWords.writeToFile(outputFile);

        // Determine sentiment class (Positive, Neutral, Negative)
        string sentimentClass;
        if (temp->sentimentScore >= 4) {
            sentimentClass = "Positive";
        } else if (temp->sentimentScore <= 2) {
            sentimentClass = "Negative";
        } else {
            sentimentClass = "Neutral";
        }

        // Display Sentiment Score and Classification
        outputFile << "Sentiment score (1 – 5) is " << temp->sentimentScore << ", thus the rating should be classified as " << sentimentClass << "." << endl;

        if (temp->rating == temp->sentimentScore) {
            outputFile << "The sentiment score matches the user rating." << endl;
        } else {
            outputFile << "The sentiment score does not match the user rating." << endl;
        }
        outputFile << "---------------------------------" << endl;
        temp = temp->next;
    }

    outputFile.close();
    cout << "Results written to " << filename << endl;
}

// Helper function to count words in a linked list
int LinkedList::countWords(WordFreqNode* head) {
    int count = 0;
    WordFreqNode* temp = head;
    while (temp != nullptr) {
        count++;
        temp = temp->next;
    }
    return count;
}

// Utility function to trim leading and trailing spaces from a string
string trim(const string& str) {
    size_t first = str.find_first_not_of(' ');
    if (first == string::npos) return "";
    size_t last = str.find_last_not_of(' ');
    return str.substr(first, last - first + 1);
}

// Normalize sentiment score to a rating between 1-5
int normalizeScore(int rawScore, int minScore, int maxScore) {
    float normalized = (float)(rawScore - minScore) / (maxScore - minScore);
    return 1 + (4 * normalized);  // Convert to 1-5 scale
}

// Load words from a file into a custom linked list
void loadWords(const string& filename, WordFreqList& list) {
    ifstream file(filename);
    string word;
    if (file.is_open()) {
        while (getline(file, word)) {
            list.insert(word, 1);
        }
        file.close();
    } else {
        cout << "Unable to open file: " << filename << endl;
    }
}

// Calculate sentiment and track word frequencies
void calculateSentiment(string review, WordFreqList& positiveWords, WordFreqList& negativeWords, WordFreqList& positiveList, WordFreqList& negativeList, map<string, int>& wordFrequency) {
    stringstream ss(review);
    string word;

    while (ss >> word) {
        word = trim(word);
        if (positiveWords.exists(word)) {
            positiveList.insert(word, 1);
            wordFrequency[word]++;
        } else if (negativeWords.exists(word)) {
            negativeList.insert(word, 1);
            wordFrequency[word]++;
        }
    }
}

// Write overall sentiment analysis to a file
void writeOverallSentiment(const string& filename, int totalReviews, int totalPositiveCount, int totalNegativeCount, map<string, int>& wordFrequency) {
    ofstream outputFile(filename);
    if (!outputFile.is_open()) {
        cerr << "Error: Cannot open output file: " << filename << endl;
        return;
    }

    // Write total counts of positive and negative words
    outputFile << "Total Reviews = " << totalReviews << endl;
    outputFile << "Total Counts of positive words = " << totalPositiveCount << endl;
    outputFile << "Total Counts of negative words = " << totalNegativeCount << endl;

    // Create a linked list for word frequencies and insert sorted words
    WordFreqList sortedWordFreq;
    for (const auto& entry : wordFrequency) {
        sortedWordFreq.insert(entry.first, entry.second);
    }

    // Write frequency of each word
    outputFile << "Frequency of each word used in overall reviews, listed in ascending order based on frequency:" << endl;
    sortedWordFreq.writeToFile(outputFile);

    // Display maximum and minimum used words
    outputFile << "Maximum used word in the reviews: " << sortedWordFreq.getMaxWord() << " = " << sortedWordFreq.getMaxCount() << " times" << endl;
    outputFile << "Minimum used word in the reviews: " << sortedWordFreq.getMinWord() << " = " << sortedWordFreq.getMinCount() << " times" << endl;

    outputFile.close();
    cout << "Overall sentiment analysis written to " << filename << endl;
}

// Main function
int main() {
    // Start timer for the entire program
    auto program_start = std::chrono::high_resolution_clock::now();

    LinkedList reviews;
    WordFreqList positiveWords;
    WordFreqList negativeWords;

    // Time loading of positive and negative words
    auto load_words_start = std::chrono::high_resolution_clock::now();
    loadWords("positive-words.txt", positiveWords);
    loadWords("negative-words.txt", negativeWords);
    auto load_words_end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> load_words_duration = load_words_end - load_words_start;
    std::cout << "Time taken to load words: " << load_words_duration.count() << " seconds" << std::endl;

    // Variables to track overall statistics
    int totalPositiveCount = 0;
    int totalNegativeCount = 0;
    map<string, int> wordFrequency;  // Track word frequency for all words
    int totalReviews = 0;

    // Time reading reviews and processing
    auto process_start = std::chrono::high_resolution_clock::now();
    ifstream file("tripadvisor_hotel_reviews.csv");
    if (!file.is_open()) {
        cerr << "Error: Cannot open CSV file: tripadvisor_hotel_reviews.csv" << endl;
        return 1;
    }

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;

        // Parse the line by detecting the last comma (for rating)
        size_t lastComma = line.find_last_of(',');

        if (lastComma != string::npos) {
            // Extract the comment (review text) and rating
            string comment = line.substr(0, lastComma);
            string ratingStr = line.substr(lastComma + 1);

            // Trim extra spaces
            comment = trim(comment);
            ratingStr = trim(ratingStr);

            // Convert the rating to integer
            int rating = 0;
            try {
                rating = stoi(ratingStr);  // Convert rating from string to integer
            } catch (invalid_argument& e) {
                rating = 0;  // Default to 0 if conversion fails
            }

            // Calculate the sentiment score and positive/negative word lists
            WordFreqList positiveList, negativeList;
            calculateSentiment(comment, positiveWords, negativeWords, positiveList, negativeList, wordFrequency);

            // Count positive and negative words for this review
            int positiveWordCount = 0, negativeWordCount = 0;
            WordFreqNode* pos = positiveList.head;
            while (pos != nullptr) {
                positiveWordCount += pos->count;
                pos = pos->next;
            }
            WordFreqNode* neg = negativeList.head;
            while (neg != nullptr) {
                negativeWordCount += neg->count;
                neg = neg->next;
            }

            // Increment overall counts
            totalPositiveCount += positiveWordCount;
            totalNegativeCount += negativeWordCount;

            // Calculate raw sentiment score
            int rawSentimentScore = positiveWordCount - negativeWordCount;
            int normalizedSentimentScore = normalizeScore(rawSentimentScore, -10, 10);  // Assuming min/max raw scores

            // Insert the review, rating, sentiment score, and word lists into the linked list
            reviews.insert(comment, rating, normalizedSentimentScore, positiveList, negativeList);

            totalReviews++;
        }
    }

    file.close();
    auto process_end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> process_duration = process_end - process_start;
    std::cout << "Time taken to process reviews: " << process_duration.count() << " seconds" << std::endl;

    // Time writing results to file
    auto write_file_start = std::chrono::high_resolution_clock::now();
    reviews.writeToFile("results.txt");
    writeOverallSentiment("overall_sentiment.txt", totalReviews, totalPositiveCount, totalNegativeCount, wordFrequency);
    auto write_file_end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> write_file_duration = write_file_end - write_file_start;
    std::cout << "Time taken to write results: " << write_file_duration.count() << " seconds" << std::endl;

    // End timer for the entire program
    auto program_end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> program_duration = program_end - program_start;
    std::cout << "Total time taken: " << program_duration.count() << " seconds" << std::endl;

    return 0;
}
