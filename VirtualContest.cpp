#include <iostream>
#include <vector>
#include <set>
#include <algorithm>

using namespace std;

int main() {
    // Faster I/O
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    cin >> t; // Read the number of test cases

    while (t--) { // Loop for each test case
        int n, k;
        long long x;
        cin >> n >> k >> x;

        // Use a set to store friend positions for fast lookup
        set<long long> friend_positions;
        for (int i = 0; i < n; i++) {
            long long pos;
            cin >> pos;
            friend_positions.insert(pos);
        }

        // This set will store our chosen teleport locations
        set<long long> teleports;

        // 1. First pass: Greedily take "empty" spots, starting from x
        for (long long i = 0; i <= x; i++) {
            if (teleports.size() == k) {
                break; // We found k teleports
            }

            // check if 'i' is NOT a friend's position
            if (friend_positions.find(i) == friend_positions.end()) {
                teleports.insert(i);
            }
        }

        // 2. Second pass: If we still need more teleports,
        //    take friend positions (this is for cases like sample 2)
        for (long long i = 0; i <= x; i++) {
            if (teleports.size() == k) {
                break; // We found k teleports
            }
            
            // This time, add friend positions if we haven't already
            if (friend_positions.find(i) != friend_positions.end()) {
                teleports.insert(i);
            }
        }

        // 3. Print the answer for this test case
        bool first = true;
        for (long long pos : teleports) {
            if (!first) {
                cout << " "; // Add spaces between numbers
            }
            cout << pos;
            first = false;
        }
        cout << "\n"; // Add a newline at the end
    }

    return 0;
}