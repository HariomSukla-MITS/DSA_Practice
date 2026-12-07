#include <vector>
#include <string>
#include <unordered_map>

using namespace std;

class Solution {
public:
    vector<int> findSubstring(string s, vector<string>& words) {
        vector<int> result;
        if (s.empty() || words.empty()) return result;

        int wordLen = words[0].size();
        int wordCount = words.size();
        int totalLen = wordLen * wordCount;
        int n = s.size();

        if (n < totalLen) return result;

        // Store frequency of each word in 'words'
        unordered_map<string, int> targetFreq;
        for (const string& word : words) {
            targetFreq[word]++;
        }

        // Slide the window starting from each possible offset (0 to wordLen - 1)
        for (int i = 0; i < wordLen; ++i) {
            int left = i;
            int right = i;
            int count = 0;
            unordered_map<string, int> windowFreq;

            while (right + wordLen <= n) {
                string word = s.substr(right, wordLen);
                right += wordLen;

                if (targetFreq.count(word)) {
                    windowFreq[word]++;
                    count++;

                    // Shrink the window from the left if a word appears too many times
                    while (windowFreq[word] > targetFreq[word]) {
                        string leftWord = s.substr(left, wordLen);
                        windowFreq[leftWord]--;
                        count--;
                        left += wordLen;
                    }

                    // If all words match, record the starting index
                    if (count == wordCount) {
                        result.push_back(left);
                    }
                } else {
                    // Reset the window if an invalid word is encountered
                    windowFreq.clear();
                    count = 0;
                    left = right;
                }
            }
        }

        return result;
    }
};