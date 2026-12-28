#include <iostream>
#include <vector>
#include <algorithm>
#include <ctime>
#include <cstdlib>

using namespace std;

int knapsack(const vector<int> &value, const vector<int> &weight, int w)
{
  int n = value.size();
  vector<vector<int>> opt(n + 1, vector<int>(w + 1, 0));

  // Fill the first row of the matrix

  // for s = 1 to w
  for (int s = 1; s <= w; ++s)
  {
    // if s < w, opt(1, s) = 0
    if (s < weight[0])
    {
      opt[1][s] = 0;
    }
    // else, opt(1, s) = v1
    else
    {
      opt[1][s] = value[0];
    }
  }

  // Fill the remaining rows of the matrix

  // for j = 2 to n
  for (int j = 2; j <= n; ++j)
  {
    // for s = 1 to w
      // opt(j, s) = max(Vj + opt(j-1, s-Wj), opt(j-1, s))

    for (int s = 1; s <= w; ++s)
    {
      if (s < weight[j - 1])
      {
        opt[j][s] = opt[j - 1][s];
      }
      else
      {
        opt[j][s] = max(opt[j - 1][s - weight[j - 1]] + value[j - 1], opt[j - 1][s]);
      }
    }
  }

  return opt[n][w];
}

int main()
{
  srand(time(0));

  // Generate a random number n between 15 and 20
  int n = 15 + rand() % 6;

  // Generate n items each with value between 5 to 10 and weight between 1 to 5 generated randomly
  vector<int> value(n), weight(n);
  for (int i = 0; i < n; ++i)
  {
    value[i] = 5 + rand() % 6;
    weight[i] = 1 + rand() % 5;
  }

  // Set capacity of the knapsack w = random value between 20 to 25
  int w = 20 + rand() % 6;

  // Run the algorithm with these values and output the result
  int result = knapsack(value, weight, w);

  cout << "Number of items: " << n << endl;
  cout << "Knapsack capacity: " << w << endl;

  cout << "Items (value, weight):" << endl;
  for (int i = 0; i < n; i++)
  {
    cout << "(" << value[i] << ", " << weight[i] << ")" << endl;
  }

  cout << "Maximum value: " << result << endl;

  return 0;
}
