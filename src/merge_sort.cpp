#include <iostream>
#include <vector>

using namespace std;

vector<int> merge(const vector<int> &X, const vector<int> &Y);

// Sort(A):
vector<int> sort(const vector<int> &A)
{    
    size_t n = A.size();

    // base case
    // if |A| = 1, return A
    if (n == 1)
    {
        return A;
    }

    // divide the list into two sublists
    
    // L = A[1, n/2]
    vector<int> L(A.begin(), A.begin() + (n / 2));
    // R = A[n/2+1, n]
    vector<int> R(A.begin() + (n / 2), A.end());

    // recursively sort the sublists

    // LS = sort(L)
    vector<int> LS = sort(L);
    // RS = sort(R)
    vector<int> RS = sort(R);

    // merge the sorted sub-lists
    return merge(LS, RS);
}

// merge(X, Y)
vector<int> merge(const vector<int> &X, const vector<int> &Y)
{
    // M = { }, i = 0, j = 0;
    vector<int> M;
    size_t i = 0, j = 0;

    // while i < |X| and j < |Y|
    while (i < X.size() && j < Y.size())
    {
        // if X[i] < Y[j], append X[i] to M and i++ 
        if (X[i] < Y[j])
        {
            M.push_back(X[i]);
            i++;
        }
        // else append Y[j] and j++
        else
        {
            M.push_back(Y[j]);
            j++;
        }
    }

    // if i < |X|, append the rest of X to result, M
    if (i < X.size())
    {
        M.insert(M.end(), X.begin() + i, X.end());
    }
    // else append the rest of Y to the result, M
    else
    {
        M.insert(M.end(), Y.begin() + j, Y.end());
    }

    return M;
}

int main()
{
    // unordered list of n value
    vector<int> unsorted_list = {8, 2, 5, 7, 9, 1, 3, 4, 6};
    // sorted list 
    vector<int> sorted_list = sort(unsorted_list);

    cout << "Sorted list: ";
    for (const int &num : sorted_list)
    {
        cout << num << " ";
    }
    cout << endl;

    return 0;
}
