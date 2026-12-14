#include <iostream>
#include <fstream>
#include <string>
#include <chrono>
#include "CustomArray.hpp"
#include "SentimentAnalyzer.hpp"

using namespace std;

void processReviewsInRange(const string& filename, CustomArray<string>& positiveWords, CustomArray<string>& negativeWords, const string& range) {
    ifstream file(filename);
    string line;
    int count = 0;

    // Overall statistics
    int totalPosCount = 0, totalNegCount = 0;
    int totalReviews = 0;
    CustomArray<string> wordFrequencies(10000);  // Use a large size to store word frequencies

    if (!file.is_open()) {
        cerr << "Error: Could not open file " << filename << endl;
        return;
    }

    // Skip the first line (header)
    getline(file, line);

    // Parse review range (e.g., "1-2,5-10")
    stringstream ss(range);
    string token;
    CustomArray<int> reviewNumbers(20491);

    while (getline(ss, token, ',')) {
        size_t dashPos = token.find('-');
        if (dashPos != string::npos) {
            int start = stoi(token.substr(0, dashPos));
            int end = stoi(token.substr(dashPos + 1));
            for (int i = start; i <= end; ++i) {
                reviewNumbers.add(i);
            }
        } else {
            reviewNumbers.add(stoi(token));
        }
    }

    // Process reviews
    while (getline(file, line)) {
        count++;
        if (reviewNumbers.linearSearch(count) != -1) {
            size_t commaPos = line.rfind(',');
            if (commaPos != string::npos) {
                string review = line.substr(0, commaPos);
                int rating = stoi(line.substr(commaPos + 1));

                // Analyze review sentiment
                int posCount = 0, negCount = 0;
                SentimentAnalyzer::analyzeReview(review, positiveWords, negativeWords, posCount, negCount, wordFrequencies);

                // Calculate sentiment score
                double sentimentScore = SentimentAnalyzer::calculateSentimentScore(posCount, negCount);

                // Output result for this review (sentiment score and comparison)
                SentimentAnalyzer::outputReviewResult(review, rating, posCount, negCount, sentimentScore);

                // Update overall statistics
                totalPosCount += posCount;
                totalNegCount += negCount;
                totalReviews++;
            }
        }
    }

    // Sort word frequencies array and output overall analysis
    wordFrequencies.sort();
    SentimentAnalyzer::outputOverallSentimentAnalysis(totalReviews, totalPosCount, totalNegCount, wordFrequencies);
}

int main() {
    CustomArray<string> positiveWords(5000);
    CustomArray<string> negativeWords(5000);

    // Load word lists
    auto startLoad = chrono::high_resolution_clock::now();
    SentimentAnalyzer::loadWords("positive-words.txt", positiveWords);
    SentimentAnalyzer::loadWords("negative-words.txt", negativeWords);
    auto endLoad = chrono::high_resolution_clock::now();
    chrono::duration<double> loadDuration = endLoad - startLoad;
    cout << "Time taken to load words: " << loadDuration.count() << " seconds" << endl;

    // Input review range
    string range;
    cout << "Enter the range of reviews to analyze (e.g., 1-2,5-10): ";
    cin >> range;

    // Analyze reviews in the given range
    auto startProcess = chrono::high_resolution_clock::now();
    processReviewsInRange("tripadvisor_hotel_reviews.csv", positiveWords, negativeWords, range);
    auto endProcess = chrono::high_resolution_clock::now();
    chrono::duration<double> processDuration = endProcess - startProcess;
    cout << "Time taken to process reviews: " << processDuration.count() << " seconds" << endl;

    return 0;
}
