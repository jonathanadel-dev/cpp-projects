#include <iostream>
#include <vector>
#include <map>
#include <unordered_map>
#include <queue>
#include <list>
#include <set>
#include <stack>
#include <functional>
#include <algorithm>
using namespace std;


// Power
double myPow(double x, int n) {

    long long exp = n;
    bool negative = exp < 0;
    if (negative) exp = -exp;

    function<double(double, long long)> power = [&](double base, long long r) -> double {
        if (r == 0) return 1;

        double half = power(base, r / 2);
        if (r % 2 == 0) return half * half;
        return half * half * base;
        };

    double result = power(x, exp);
    return negative ? 1 / result : result;

}


// Generate parentheses
vector<string> generateParenthesis(int n) {

    vector<string> ans;
    string currentString;

    function<void(int, int)> comb = [&](int open, int close) {
        if (currentString.size() == 2 * n) {
            ans.push_back(currentString);
            return;
        }

        if (close < open) {
            currentString.push_back(')');
            comb(open, close + 1);
            currentString.pop_back();
        }

        if (open < n) {
            currentString.push_back('(');
            comb(open + 1, close);
            currentString.pop_back();
        }

        };

    comb(0, 0);

    return ans;

}


// Generate AB strings
vector<string> generateABStrings(int n) {
    vector<string> ans;
    string current = "";

    function<void()> generate = [&]() {

        if (current.size() == n) {
            ans.push_back(current);
            return;
        }

        current.push_back('A');
        generate();
        current.pop_back();

        current.push_back('B');
        generate();
        current.pop_back();

    };

    generate();

    return ans;

}


// Superset
vector<vector<int>> superset(vector<int>& nums) {

    vector<vector<int>> ans;
    vector<int> current;

    function<void(int)> subset = [&](int start) {

        ans.push_back(current);

        for (int i = start; i < nums.size(); i++) {

            current.push_back(nums[i]);
            subset(i + 1);
            current.pop_back();

        }

        };

    subset(0);

    return ans;

}


// Permute
vector<vector<int>> permute(vector<int>& nums) {

    int n = nums.size();
    vector<vector<int>> ans;
    vector<int> current;
    vector<bool> used(n, false);

    function<void()> p = [&]() {

        if (current.size() == n) {
            ans.push_back(current);
            return;
        }

        for (int i = 0; i < n; i++) {

            if (used[i]) continue;

            used[i] = true;
            current.push_back(nums[i]);

            p();

            used[i] = false;
            current.pop_back();

        }

        };

    p();
    return ans;

}


// Letter combinations
vector<string> letterCombinations(string digits) {

    vector<string> ans;
    string current;


    // Get integer chars
    function<vector<char>(char)> getChars = [&](char number) -> vector<char> {

        vector<char> chars;

        switch (number) {
        case '2':
            chars.push_back('a');
            chars.push_back('b');
            chars.push_back('c');
            break;
        case '3':
            chars.push_back('d');
            chars.push_back('e');
            chars.push_back('f');
            break;
        case '4':
            chars.push_back('g');
            chars.push_back('h');
            chars.push_back('i');
            break;
        case '5':
            chars.push_back('j');
            chars.push_back('k');
            chars.push_back('l');
            break;
        case '6':
            chars.push_back('m');
            chars.push_back('n');
            chars.push_back('o');
            break;
        case '7':
            chars.push_back('p');
            chars.push_back('q');
            chars.push_back('r');
            chars.push_back('s');
            break;
        case '8':
            chars.push_back('t');
            chars.push_back('u');
            chars.push_back('v');
            break;
        case '9':
            chars.push_back('w');
            chars.push_back('x');
            chars.push_back('y');
            chars.push_back('z');
            break;
        }

        return chars;

        };


    // Generate strings
    function<void(int)> generate = [&](int start) {

        if (current.size() == digits.size()) {
            ans.push_back(current);
            return;
        }

        vector<char> chars = getChars(digits[start]);

        for (char c : chars) {
            current.push_back(c);
            generate(start + 1);
            current.pop_back();
        }

        };


    generate(0);
    return ans;

}


// Combination sum
vector<vector<int>> combinationSum(vector<int>& candidates, int target) {

    vector<vector<int>> ans;
    vector<int> current;

    function<void(int)> sum = [&](int start) {

        // Base case
        int currentSum = 0;
        for (int i = 0; i < current.size(); i++) {
            currentSum += current[i];
            if (currentSum == target) {
                ans.push_back(current);
                return;
            }
            else if (currentSum > target) return;
        }

        for (int i = start; i < candidates.size(); i++) {
            current.push_back(candidates[i]);
            sum(i);
            current.pop_back();
        }

        };

    sum(0);
    return ans;

}


// Count good numbers
int countGoodNumbers(long long n) {

    const int MOD = 1e9 + 7;

    function<long long(long long, long long)> power = [&](long long base, long long exp) -> long long {
        if (exp == 0) return 1;
        long long half = power(base, exp / 2);
        long long result = half * half % MOD;
        if (exp % 2 != 0) result = result * base % MOD;
        return result;
        };

    long long evenCount = (n + 1) / 2, oddCount = n / 2;
    return power(5, evenCount) * power(4, oddCount) % MOD;

}


// Reverse stack
void reverseStack(stack<int>& st) {

    function<void(int)> pushToBottom = [&](int x) {
        if (st.empty()) {
            st.push(x);
            return;
        }
        int top = st.top();
        st.pop();
        pushToBottom(x);
        st.push(top);
    };

    function<void()> reverse = [&]() {
        if (st.empty()) return;
        int el = st.top();
        st.pop();
        reverse();
        pushToBottom(el);
    };

    reverse();

}


// Check subsequence sum
bool checkSubsequenceSum(vector<int>& nums, int k) {

    bool isFound = false;
    vector<int> seq;

    function<void(int)> findSeq = [&](int start) {

        int sum = 0;
        for (int i = 0; i < seq.size(); i++) {
            sum += seq[i];
            if (sum == k) {
                isFound = true;
                return;
            }
            if (sum > k) return;
        }

        for (int i = start; i < nums.size(); i++) {
            seq.push_back(nums[i]);
            findSeq(i + 1);
            seq.pop_back();
        }

        };

    findSeq(0);

    return isFound;

}


// Count subsequences with target sum
int countSubsequenceWithTargetSum(vector<int>& nums, int k) {
    int count = 0;
    vector<int> seq;

    function<void(int)> findSeq = [&](int start) {

        int sum = 0;
        for (int i = 0; i < seq.size(); i++) {
            sum += seq[i];
            if (sum == k) {
                count++;
                return;
            }
            if (sum > k) return;
        }

        for (int i = start; i < nums.size(); i++) {
            seq.push_back(nums[i]);
            findSeq(i + 1);
            seq.pop_back();
        }

        };

    findSeq(0);

    return count;
}


// Generate binary strings
vector<string> generateBinaryStrings(int n) {

    vector<string> ans;
    string current = "";

    function<void()> generate = [&]() {

        if (current.size() == n) {
            bool isNonCon = true;
            for (int i = 0; i < n; i++) {
                if (i + 1 < n && current[i] == '1' && current[i + 1] == '1') {
                    isNonCon = false;
                    break;
                }
            }
            if (isNonCon) ans.push_back(current);
            return;
        }

        current.push_back('0');
        generate();
        current.pop_back();

        current.push_back('1');
        generate();
        current.pop_back();

        };

    generate();

    return ans;

}


// Combination sum two
vector<vector<int>> combinationSum2(vector<int>& candidates, int target) {

    sort(candidates.begin(), candidates.end());
    vector<vector<int>> ans;
    vector<int> current;

    function<void(int)> generate = [&](int start) {

        int sum = 0;
        bool isTarget = false;
        for (int i = 0; i < current.size(); i++) {
            sum += current[i];
            if (sum == target) {
                ans.push_back(current);
                return;
            }
            if (sum > target) return;
        }

        for (int i = start; i < candidates.size(); i++) {
            if (i > start && candidates[i] == candidates[i - 1]) continue;
            current.push_back(candidates[i]);
            generate(i + 1);
            current.pop_back();
        }

        };

    generate(0);
    return ans;

}


// Subset with duuplicates
vector<vector<int>> subsetsWithDup(vector<int>& nums) {

    sort(nums.begin(), nums.end());
    vector<vector<int>> ans;
    vector<int> current;

    function<void(int)> generate = [&](int start) {

        ans.push_back(current);

        if (start >= nums.size()) return;

        for (int i = start; i < nums.size(); i++) {
            if (i > start && (nums[i] == nums[i - 1])) continue;
            current.push_back(nums[i]);
            generate(i + 1);
            current.pop_back();
        }

        };

    generate(0);
    return ans;

}


// Combination sum three
vector<vector<int>> combinationSumThree(int k, int n) {

    vector<vector<int>> ans;
    vector<int> current;

    function<void(int)> generate = [&](int start) {

        int sum = 0;
        for (int i = 0; i < current.size(); i++) sum += current[i];
        if (current.size() >= k) {
            if (sum == n) ans.push_back(current);
            return;
        }

        for (int i = start; i <= min(n, 9); i++) {
            current.push_back(i);
            generate(i + 1);
            current.pop_back();
        }

        };

    generate(1);
    return ans;

}


// Partition
vector<vector<string>> partition(string s) {

    int n = s.size();
    vector<vector<bool>> pal(n, vector<bool>(n, false));
    for (int i = n - 1; i >= 0; i--)
        for (int j = i; j < n; j++)
            pal[i][j] = s[i] == s[j] && (j - i < 2 || pal[i + 1][j - 1]);

    vector<vector<string>> ans;
    vector<string> path;

    function<void(int)> generate = [&](int start) {
        if (start >= n) {
            ans.push_back(path);
            return;
        }
        for (int end = start; end < n; end++) {
            if (!pal[start][end]) continue;
            path.push_back(s.substr(start, end - start + 1));
            generate(end + 1);
            path.pop_back();
        }
        };

    generate(0);
    return ans;

};


// Word exists
bool wordExist(vector<vector<char>>& board, string word) {

    string current = "";
    bool found = false;

    function<void(int, int)> search = [&](int i, int j) {

        if (found) return;
        if (board[i][j] != word[current.size()]) return;

        char c = board[i][j];
        current.push_back(c);
        if (current.size() == word.size()) {
            found = true;
            current.pop_back();
            board[i][j] = c;
            return;
        }
        board[i][j] = '-';

        // Right
        if (j < board[i].size() - 1 && board[i][j + 1] != '-') search(i, j + 1);

        // Left
        if (j > 0 && board[i][j - 1] != '-') search(i, j - 1);

        // Up
        if (i > 0 && board[i - 1][j] != '-') search(i - 1, j);

        // Down
        if (i < board.size() - 1 && board[i + 1][j] != '-') search(i + 1, j);

        current.pop_back();
        board[i][j] = c;

        };

    for (int i = 0; i < board.size(); i++)
        for (int j = 0; j < board[i].size(); j++)
            search(i, j);

    return found;

}


// Solve queens
vector<vector<string>> solveNQueens(int n) {

    vector<vector<string>> ans;
    vector<string> current;

    function<void(int)> generate = [&](int currentRow) {

        if (currentRow >= n) {
            ans.push_back(current);
            return;
        }

        for (int j = 0; j < n; j++) {

            // Set
            string row = "";
            for (int k = 0; k < n; k++) {
                if (k == j) row.push_back('Q');
                else row.push_back('.');
            }


            // Check
            bool isContinue = false;
            for (int k = 0; k < currentRow; k++) {
                string prevRow = current[k];
                if (
                    prevRow[j] == 'Q' |
                    (currentRow + j - k < n && prevRow[currentRow + j - k] == 'Q') |
                    (j - currentRow + k >= 0 && prevRow[j - currentRow + k] == 'Q')
                    ) {
                    isContinue = true;
                    break;
                }
            }
            if (isContinue) continue;


            // Push and next row
            current.push_back(row);
            generate(currentRow + 1);
            current.pop_back();

        }

        };

    generate(0);
    return ans;

}


// Find path
vector<string> findPath(vector<vector<int> >& grid) {

    vector<string> ans;
    string current;
    int n = grid.size();

    function<void(int, int)> traverse = [&](int r, int c) {


        if (grid[r][c] == 0) return;
        if (r == n - 1 && c == n - 1) {
            ans.push_back(current);
            return;
        }

        // Up
        if (r > 0 && grid[r - 1][c] == 1) {
            current.push_back('U');
            grid[r][c] = '#';
            traverse(r - 1, c);
            grid[r][c] = 1;
            current.pop_back();
        }

        // Down
        if (r < n - 1 && grid[r + 1][c] == 1) {
            current.push_back('D');
            grid[r][c] = '#';
            traverse(r + 1, c);
            grid[r][c] = 1;
            current.pop_back();
        }

        // Right
        if (c < n - 1 && grid[r][c + 1] == 1) {
            current.push_back('R');
            grid[r][c] = '#';
            traverse(r, c + 1);
            grid[r][c] = 1;
            current.pop_back();
        }

        // Left
        if (c > 0 && grid[r][c - 1] == 1) {
            current.push_back('L');
            grid[r][c] = '#';
            traverse(r, c - 1);
            grid[r][c] = 1;
            current.pop_back();
        }

    };

    traverse(0, 0);
    return ans;

}