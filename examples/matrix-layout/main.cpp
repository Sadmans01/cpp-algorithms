// CS316 Project 2
// Name: Sadman Saquib
// Teammate: Arooj Manzar

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>

using namespace std;

// We are filling up a 2D array in row-major order which is simply sequential access in the memory.
void fill_row_major(int *row_maj, int num_rows, int num_cols, vector<int> &data)
{
  for (int i = 0; i < num_rows * num_cols; i++)
  {
    // Simple 1D assignment as row-major order maps directly to the 1D memory layout.
    row_maj[i] = data[i];
  }
}

void fill_col_major(int *col_maj, int num_rows, int num_cols, vector<int> &data)
{
  int index = 0;
  for (int col = 0; col < num_cols; col++)
  {
    for (int row = 0; row < num_rows; row++)
    {
      // row * num_cols + col is the formula to convert 2D indices to 1D index in a row-major ordered memory.
      col_maj[row * num_cols + col] = data[index++];
    }
  }
}

void display_array(int *arr, int num_rows, int num_cols)
{
  for (int row = 0; row < num_rows; row++)
  {
    for (int col = 0; col < num_cols; col++)
    {
      // row * num_cols + col is used to access elements as if they are in a 2D array while they are in 1D memory.
      cout << arr[row * num_cols + col] << '\t';
    }
    cout << endl;
  }
  cout << endl;
}

void save_to_file(ofstream &output_file, int *row_maj, int *col_maj, int num_rows, int num_cols, const string &input_line)
{
  output_file << "Row Major: ";
  for (int i = 0; i < num_rows * num_cols; i++)
  {
    // Row-major order maps directly to 1D memory layout, hence simple 1D assignment.
    output_file << row_maj[i] << ' ';
  }
  output_file << endl;

  output_file << "Column Major: ";
  for (int i = 0; i < num_rows * num_cols; i++)
  {
    // Even though column-major order was applied, in the memory, the layout is still 1D.
    output_file << col_maj[i] << ' ';
  }
  output_file << endl
              << endl;
}

int main()
{
  ifstream input_file("data.txt");
  ofstream output_file("ArrayOutput.txt");
  string line;

  while (getline(input_file, line))
  {
    stringstream ss(line);
    int num_rows, num_cols;
    ss >> num_rows >> num_cols;

    vector<int> data;
    int val;
    while (ss >> val)
    {
      data.push_back(val);
    }

    // Display the original input
    cout << "Input:" << endl
         << line << endl;
    cout << endl;

    // Check if the input size matches the defined size based on the number of rows and columns
    if (num_rows * num_cols != data.size())
    {
      cout << "Error: The size of the array and the number of elements do not match" << endl;
      cout << endl;

      // Skip the current iteration and move on to the next line
      continue;
    }

    int *row_maj = new int[num_rows * num_cols];
    int *col_maj = new int[num_rows * num_cols];

    fill_row_major(row_maj, num_rows, num_cols, data);
    fill_col_major(col_maj, num_rows, num_cols, data);

    output_file << "Input: " << line << endl;
    save_to_file(output_file, row_maj, col_maj, num_rows, num_cols, line);

    // Display the row-major and column-major arrays after saving the output to the file
    cout << "Row Major:" << endl;
    display_array(row_maj, num_rows, num_cols);

    cout << "Column Major:" << endl;
    display_array(col_maj, num_rows, num_cols);

    delete[] row_maj;
    delete[] col_maj;
  }

  input_file.close();
  output_file.close();

  return 0;
}
