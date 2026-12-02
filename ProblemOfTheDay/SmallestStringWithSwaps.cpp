
#include <bits/stdc++.h>
using namespace std;

class DSU {
    vector<int> parent, rank;

public:
    DSU(int n) {
        parent.resize(n);
        rank.resize(n, 0);
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]);

        return parent[x];
    }

    void unite(int x, int y) {
        x = find(x);
        y = find(y);

        if (x == y) return;

        if (rank[x] < rank[y])
            swap(x, y);

        parent[y] = x;

        if (rank[x] == rank[y])
            rank[x]++;
    }
};

class Solution {
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();

        DSU dsu(n);

        for (auto &p : pairs) {
            dsu.unite(p[0], p[1]);
        }

        vector<int> root(n);
        vector<string> letters(n);

        for (int i = 0; i < n; i++) {
            root[i] = dsu.find(i);
            letters[root[i]] += s[i];
        }

        for (auto &chars : letters) {
            sort(chars.begin(), chars.end(), greater<char>());
        }

        for (int i = 0; i < n; i++) {
            s[i] = letters[root[i]].back();
            letters[root[i]].pop_back();
        }

        return s;
    }
};

int main() {
    Solution obj;

    string s = "dcab";
    vector<vector<int>> pairs = {{0, 3}, {1, 2}};

    cout << obj.smallestStringWithSwaps(s, pairs) << endl;

    return 0;
}
