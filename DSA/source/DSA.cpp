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
#include "../Headers/Globals.h"
using namespace std;


int main()
{

	vector<vector<int>> grid = { { 1, 0, 0, 0 },{ 1, 1, 0, 1 },{ 1, 1, 0, 0 },{ 0, 1, 1, 1 } };

	vector<string> ans = findPath(grid);

	//cout << ans.size();

	for (auto a : ans) {
		cout << a << endl;
	}

}