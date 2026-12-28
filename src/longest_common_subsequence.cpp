#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <ctime>
#include <cstdlib>

using namespace std;

// Function to generate a random string of length n using the letters A, B, C, D, E only
string generate_random_string(int length)
{
  string result = "";
  for (int i = 0; i < length; i++)
  {
    result += 'A' + rand() % 5;
  }
  return result;
}

// Function to find the longest common subsequence of x and y
int lcs(const string &x, const string &y)
{
  int n = x.size();
  int m = y.size();

  // Initialize a matrix opt with n+1 rows and m+1 columns
  vector<vector<int>> opt(n + 1, vector<int>(m + 1, 0));

  // for i from 0 to n
  for (int i = 0; i <= n; ++i)
  {
    // for j from 0 to m
    for (int j = 0; j <= m; ++j)
    {
      // if i = 0 or j = 0, opt(i, j) = 0
      if (i == 0 || j == 0)
      {
        opt[i][j] = 0;
      }
      // else if Xi = Yj, opt(i,j) = 1 + opt(i-1, j-1)
      else if (x[i - 1] == y[j - 1])
      {
        opt[i][j] = opt[i - 1][j - 1] + 1;
      }
      // else opt(i,j) = max(opt(i-1, j), opt(i, j-1))
      else
      {
        opt[i][j] = max(opt[i - 1][j], opt[i][j - 1]);
      }
    }
  }

  // return opt[n][m] <- length of LCS(X, Y)
  return opt[n][m];
}

int main()
{
  srand(time(0));

  // Generate 2 random numbers n and m between 15 and 20
  int n = 15 + rand() % 6;
  int m = 15 + rand() % 6;

  // Generate 2 strings x and y with length n and m
  string x = generate_random_string(n);
  string y = generate_random_string(m);

  cout << "String x: " << x << endl;
  cout << "String y: " << y << endl;

  // Use x and y as input and calculate the longest common subsequence
  int length = lcs(x, y);
  cout << "Length of the Longest Common Subsequence: " << length << endl;

  return 0;
}
