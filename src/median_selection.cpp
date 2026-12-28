#include <algorithm>
#include <iostream>
#include <vector>
#include <stdexcept>

using namespace std;

// Helper function to find the median of a sorted vector
int find_median(vector<int> &list, int start, int end)
{
    int size = end - start + 1;
    return list[start + (size / 2)];
}

// 4) Partition function for the median of medians algorithm 
// where values less than the median of medians come before it and 
// the values greater than the median of medians come after it
int partition(vector<int> &list, int left, int right, int pivot)
{
    iter_swap(find(list.begin() + left, list.begin() + right + 1, pivot), list.begin() + right);

    int i = left;
    for (int j = left; j < right; j++)
    {
        if (list[j] < pivot)
        {
            swap(list[i], list[j]);
            i++;
        }
    }
    swap(list[i], list[right]);
    return i;
}

int median_of_medians(vector<int> &list, int left, int right, int k);

// 5) let K be the target rank, i.e. we want to find the rank Kth element of the list and
// r (pivot_index) be the rank of median of medians, i.e. rank(Mm) = |S| = r
int select(vector<int> &list, int left, int right, int k)
{
    while (true)
    {
        if (left == right)
        {
            return list[left];
        }

        int pivot_index = median_of_medians(list, left, right, k);
        pivot_index = partition(list, left, right, list[pivot_index]);

        // 5b) if k = r
        if (k == pivot_index)
        {
            // return Mm
            // We found the kth smallest element
            return list[k];
        }
        // 5a) if k < r
        else if (k < pivot_index)
        {
            // recursively find rank Kth element in S
            // Search the left side of the list
            right = pivot_index - 1;
        }
        // 5c) if k > r, recursively find rank(k-r)th element in L
        else
        {
            // Search the right side of the list
            left = pivot_index + 1;
        }
    }
}

int median_of_medians(vector<int> &list, int left, int right, int k)
{
    // 1) Partition the list into groups of 5
    if (right - left + 1 <= 5)
    {
        sort(list.begin() + left, list.begin() + right + 1);
        return k;
    }

    for (int i = left; i <= right; i += 5)
    {
        int sub_right = i + 4;
        if (sub_right > right)
        {
            sub_right = right;
        }

        // 2a) Sort the value in each group
        sort(list.begin() + i, list.begin() + sub_right + 1);

        // 2b) and collect the medians of each group
        int median = find_median(list, i, sub_right);
        swap(list[left + (i - left) / 5], list[find(list.begin() + i, list.begin() + sub_right + 1, median) - list.begin()]);
    }

    // Find the pivot index to partition the list and find the target rank

    // 3) Find the median of the medians of each group
    int median_of_medians_index = select(list, left, left + (right - left + 4) / 5 - 1, left + (k - left + 4) / 5);
    return find(list.begin() + left, list.begin() + right + 1, median_of_medians_index) - list.begin();
}

int find_median(vector<int> &list)
{
    return select(list, 0, list.size() - 1, list.size() / 2);
}

// For testing purposes only

void test_case(vector<int> input, int expected_median)
{
    cout << "Input List: ";

    for (int i = 0; i < input.size(); i++)
    {
        cout << input[i] << " ";
    }
    cout << endl;

    int calculated_median = find_median(input);
    if (calculated_median == expected_median)
    {
        cout << "Test case passed!" << endl;
        cout << "Expected: " << expected_median << endl;
        cout << "Calculated: " << calculated_median << endl;
    }
    else
    {
        cout << "Test case failed!" << endl;
        cout << "Expected: " << expected_median << endl;
        cout << "Calculated: " << calculated_median << endl;
    }
    cout << endl;
}

int run_tests()
{
    // Input: A list of n unsorted values
    test_case({11, 2, 10, 17, 15, 22, 19, 5, 12, 3, 6, 16, 4, 7, 13, 20, 21, 1, 8, 14, 18, 23, 9}, 12);
    test_case({3, 2, 1, 5, 4, 8, 7, 6, 9, 0}, 5);
    test_case({1, 2, 3, 4, 5, 6, 7, 8, 9}, 5);
    test_case({9, 8, 7, 6, 5, 4, 3, 2, 1}, 5);
    test_case({1, 3, 5, 7, 9}, 5);
    test_case({1, 1, 1, 1, 1}, 1);
    test_case({5, 3, 2, 6, 7, 1, 4, 0, 8}, 4);
    test_case({10, 30, 50, 20, 60, 70, 80, 90, 100, 110, 40}, 60);

    return 0;
}

int main()
{
    // Tests
    run_tests();

    return 0;
}
