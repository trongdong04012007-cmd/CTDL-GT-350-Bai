#include <cassert>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

using namespace std;

// Tim so lan tung xuc xac it nhat de di tu o 1 den o n tren ban co Ran va Thang
int minDiceThrows(int n, const vector<pair<int, int> >& ladders,
                  const vector<pair<int, int> >& snakes) {
    if (n <= 1) {
        return 0;
    }

    // boardMove[i] != -1 nghia la o i co thang hoac ran dan toi boardMove[i]
    vector<int> boardMove(n + 1, -1);
    for (size_t i = 0; i < ladders.size(); ++i) {
        int u = ladders[i].first;
        int v = ladders[i].second;
        if (u >= 1 && u <= n && v >= 1 && v <= n) {
            boardMove[u] = v;
        }
    }
    for (size_t i = 0; i < snakes.size(); ++i) {
        int u = snakes[i].first;
        int v = snakes[i].second;
        if (u >= 1 && u <= n && v >= 1 && v <= n) {
            boardMove[u] = v;
        }
    }

    vector<bool> visited(n + 1, false);
    // Queue luu cap (o hien tai, so lan tung xuc xac)
    queue<pair<int, int> > q;

    visited[1] = true;
    q.push(make_pair(1, 0));

    while (!q.empty()) {
        pair<int, int> cur = q.front();
        q.pop();

        int cell = cur.first;
        int throws = cur.second;

        if (cell == n) {
            return throws;
        }

        // Thu 6 mat xuc xac tu 1 den 6
        for (int dice = 1; dice <= 6; ++dice) {
            int nextCell = cell + dice;
            if (nextCell > n) {
                break;
            }

            // Neu o ke tiep co thang hoac ran thi di chuyen ngay den o dich
            int dest = (boardMove[nextCell] != -1) ? boardMove[nextCell] : nextCell;
            if (!visited[dest]) {
                visited[dest] = true;
                q.push(make_pair(dest, throws + 1));
            }
        }
    }

    return -1;
}

int main() {
    // Test 1: Ban co 30 o kinh dien voi nhieu thang va ran
    {
        int n = 30;
        vector<pair<int, int> > ladders;
        ladders.push_back(make_pair(3, 22));
        ladders.push_back(make_pair(5, 8));
        ladders.push_back(make_pair(11, 26));
        ladders.push_back(make_pair(20, 29));

        vector<pair<int, int> > snakes;
        snakes.push_back(make_pair(27, 1));
        snakes.push_back(make_pair(21, 9));
        snakes.push_back(make_pair(17, 4));
        snakes.push_back(make_pair(19, 7));

        // 1 -> (roll 2) 3->22 -> (roll 6) 28 -> (roll 2) 30 => 3 throws
        int out = minDiceThrows(n, ladders, snakes);
        int expected = 3;

        cout << "Test 1:\n";
        cout << "  Input: N=30, 4 ladders (3->22, 5->8, 11->26, 20->29), 4 snakes\n";
        cout << "  Output: " << out << "\n";
        cout << "  Expected: " << expected << "\n";
        assert(out == expected);
    }

    // Test 2: Ban co 100 o khong co ran/thang va ban co 1 o
    {
        vector<pair<int, int> > emptyVec;
        int out100 = minDiceThrows(100, emptyVec, emptyVec);
        int expected100 = 17;  // ceil((100 - 1) / 6.0) = 17

        int out1 = minDiceThrows(1, emptyVec, emptyVec);
        int expected1 = 0;

        cout << "Test 2:\n";
        cout << "  Input: N=100 (no snakes/ladders) and N=1\n";
        cout << "  Output (N=100): " << out100 << ", Output (N=1): " << out1 << "\n";
        cout << "  Expected (N=100): " << expected100 << ", Expected (N=1): " << expected1 << "\n";
        assert(out100 == expected100);
        assert(out1 == expected1);
    }

    // Test 3: Truong hop khong the ve dich (ca 6 o sau o 1 deu co ran quay ve 1)
    {
        int n = 15;
        vector<pair<int, int> > ladders;
        vector<pair<int, int> > snakes;
        for (int c = 2; c <= 7; ++c) {
            snakes.push_back(make_pair(c, 1));
        }

        int out = minDiceThrows(n, ladders, snakes);
        int expected = -1;

        cout << "Test 3:\n";
        cout << "  Input: N=15, cells 2..7 all have snakes back to 1\n";
        cout << "  Output: " << out << "\n";
        cout << "  Expected: " << expected << "\n";
        assert(out == expected);
    }

    cout << "All tests passed!\n";
    return 0;
}
