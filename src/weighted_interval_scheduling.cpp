#include <iostream>
#include <vector>
#include <algorithm>
#include <ctime>
#include <cstdlib>

using namespace std;

vector<int> s(21), f(21), w(21), memo(21, -1);
// Compute p(j) for all j=1 to n
int p(int j)
{
    for (int i = j - 1; i >= 1; i--)
    {
        if (f[i] <= s[j])
        {
            return i;
        }
    }
    return 0;
}

vector<int> select_intervals(const vector<int> &opt)
{
    // selectedT = []
    vector<int> selected;
    // j = n
    int j = opt.size() - 1;

    // while (j /= 0)
        // if (opt(j) = opt(j-1)) j = j-1
        // otherwise add j to selectedT, j = p(j)
    // End while
    while (j > 0)
    {
        if (opt[j] == w[j] + opt[p(j)])
        {
            selected.push_back(j);
            j = p(j);
        }
        else
        {
            j--;
        }
    }

    reverse(selected.begin(), selected.end());
    return selected;
}

int main()
{
    srand(time(0));

    // Generate 20 intervals for input
    for (int i = 1; i <= 20; i++)
    {
        s[i] = rand() % 20 + 1;
        f[i] = s[i] + rand() % 11 + 5;
        w[i] = rand() % 9 + 1;
    }

    // Order the intervals by finishing time
    vector<pair<int, pair<int, int>>> intervals(21);
    for (int i = 1; i <= 20; i++)
    {
        intervals[i] = make_pair(f[i], make_pair(s[i], w[i]));
    }
    sort(intervals.begin() + 1, intervals.end());

    for (int i = 1; i <= 20; i++)
    {
        f[i] = intervals[i].first;
        s[i] = intervals[i].second.first;
        w[i] = intervals[i].second.second;
    }

    // Initialize am array opt[0, 1, ..., n]
    // opt[0] = 0, opt[1]=w1
    vector<int> opt(21);
    opt[0] = 0;
    opt[1] = w[1];

    // for j = 2 to n
    for (int j = 2; j <= 20; j++)
    {
        // opt[j] = max[wj + opt(p(j)), opt(j-1)]
        opt[j] = max(w[j] + opt[p(j)], opt[j - 1]);
        // End for
    }

    vector<int> selected = select_intervals(opt);

    // Output the 20 generated intervals
    cout << "Generated intervals (sorted by finish time):\n";
    cout << "Index\tStart\tFinish\tWeight\n";
    for (int i = 1; i <= 20; i++)
    {
        cout << i << "\t" << s[i] << "\t" << f[i] << "\t" << w[i] << endl;
    }
    cout << endl;

    // Output the maximum weight
    cout << "The maximum weight of non-overlapping intervals is: " << opt[20] << endl;

    // Output the selected intervals
    cout << "Selected intervals:\n";
    cout << "Index\tStart\tFinish\tWeight\n";
    for (int i : selected)
    {
        cout << i << "\t" << s[i] << "\t" << f[i] << "\t" << w[i] << endl;
    }

    return 0;
}
