
#include <bits/stdc++.h>
using namespace std;

struct Solver {
    int _n, _conflicts = 0;

    vector<vector<int>> _clauses;
    vector<int> _assign, _level, _reason;
    vector<int> _trail, _trailLim;
    vector<int> _activity;

    int _qhead = 0;

    Solver(int n)
        : _n(n),
          _assign(n + 1, -1),
          _level(n + 1, 0),
          _reason(n + 1, -1),
          _activity(n + 1, 0) {}

    int value(int lit) {
        int v = _assign[abs(lit)];

        if (v == -1)
            return -1;

        return (lit > 0) ? v : 1 - v;
    }

    bool enqueue(int lit, int why) {
        int v = abs(lit);
        int x = (lit > 0);

        if (_assign[v] != -1)
            return _assign[v] == x;

        _assign[v] = x;
        _level[v] = (int)_trailLim.size();
        _reason[v] = why;

        _trail.push_back(lit);

        return true;
    }

    bool addClause(vector<int> c) {
        if (c.empty())
            return false;

        _clauses.push_back(move(c));
        return true;
    }

    int propagate() {
        while (_qhead < (int)_trail.size()) {
            _qhead++;

            for (int i = 0; i < (int)_clauses.size(); i++) {
                auto &c = _clauses[i];

                bool sat = false;
                int unassigned = 0;
                int unit = 0;

                for (int lit : c) {
                    int v = value(lit);

                    if (v == 1) {
                        sat = true;
                        break;
                    }

                    if (v == -1) {
                        unassigned++;
                        unit = lit;
                    }
                }

                if (sat)
                    continue;

                if (unassigned == 0)
                    return i;

                if (unassigned == 1) {
                    if (!enqueue(unit, i))
                        return i;
                }
            }
        }

        return -1;
    }

    void backtrack(int lev) {
        while ((int)_trailLim.size() > lev) {
            int start = _trailLim.back();
            _trailLim.pop_back();

            while ((int)_trail.size() > start) {
                int v = abs(_trail.back());

                _assign[v] = -1;
                _reason[v] = -1;

                _trail.pop_back();
            }
        }

        _qhead = (int)_trail.size();
    }

    int choose() {
        int best = 0;

        for (int i = 1; i <= _n; i++) {
            if (_assign[i] == -1 &&
                (!best || _activity[i] > _activity[best])) {
                best = i;
            }
        }

        return best;
    }

    bool solve() {
        while (true) {
            int conflict = propagate();

            if (conflict != -1) {
                _conflicts++;

                if (_trailLim.empty())
                    return false;

                backtrack((int)_trailLim.size() - 1);
                continue;
            }

            int v = choose();

            if (!v)
                return true;

            _trailLim.push_back((int)_trail.size());

            enqueue(v, -1);
        }
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    Solver s(3);

    s.addClause({1, 2});
    s.addClause({-1, 3});
    s.addClause({-2, -3});

    if (s.solve())
        cout << "SATISFIABLE\n";
    else
        cout << "UNSATISFIABLE\n";

    cout << "Conflicts: " << s._conflicts << '\n';

    return 0;
}
