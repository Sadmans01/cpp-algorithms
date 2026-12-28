#include <iostream>
#include <stack>
using namespace std;

// For BFS
struct Queue
{
  // q is an array that holds the elements of the queue
  int q[6];
  // integers that keep track of the front and rear positions of the queue
  int front;
  int rear;
  Queue()
  {
    // to show that the queue is empty
    front = -1;
    rear = -1;
  }

  bool isEmpty()
  {
    return (front == -1 && rear == -1);
  }

  bool isFull()
  {
    return (rear + 1) % 6 == front;
  }

  // The enqueue() function inserts an element into the queue. 
  // If the queue is full, it prints a message "queue is full" 
  // and returns. If the queue is empty, it sets both front and 
  // rear to 0 and inserts the element at the rear position. 
  // Otherwise, it increments rear by 1 (mod 6) and inserts the 
  // element at the new rear position.
  void enqueue(int x)
  {
    if (isFull())
    {
      cout << "queue is full";
    }
    if (isEmpty())
    {
      front = rear = 0;
    }
    else
    {
      rear = (rear + 1) % 6;
    }
    q[rear] = x;
  }

  // The dequeue() function removes and returns the front 
  // element of the queue. If the queue is empty, it prints 
  // a message "queue is empty" and returns -1. Otherwise, 
  // it retrieves the front element, updates the front position, 
  // and returns the retrieved element. If the front and rear 
  // positions become equal after the dequeue operation, it sets 
  // both to -1, indicating that the queue is empty.
  int dequeue()
  {
    if (isEmpty())
    {
      cout << "queue is empty" << endl;
      return -1;
    }
    int x = q[front];
    if (front == rear)
    {
      front = rear = -1;
    }
    else
    {
      front = (front + 1) % 6;
    }
    return x;
  }
  // debugging
  void printQueue()
  {
    if (isEmpty())
    {
      cout << "Queue is empty" << endl;
    }
    else
    {
      cout << "Queue: ";
      for (int i = front; i <= rear; i = (i + 1) % 6)
      {
        cout << q[i] << " ";
      }
      cout << endl;
    }
  }
};

struct Stack
{
  int stack[6];
  int top = -1;

  // adds a new element to the top of the stack
  void push(int x)
  {
    if (top >= 5)
    {
      cout << "Stack full" << endl;
    }
    else
    {
      top++;
      stack[top] = x;
    }
  }

  // removes and returns the top element from the stack
  int pop()
  {
    if (top <= -1)
    {
      cout << "Stack empty" << endl;
      return -1;
    }
    else
    {
      int popped = stack[top];
      top--;
      return popped;
    }
  }

  bool isEmpty()
  {
    return top <= -1;
  }
};

// The function returns a pointer to an integer array 
// containing the list of visited vertices in the order 
// they were visited.
int *BFS(int x[6][6], int y)
{

  Queue q;

  // counter to keep track of the number of visited vertices
  int element = 0;
  // visited holds the output
  int visited[6];

  // Then, it checks the adjacency matrix to find the vertices 
  // connected to the current vertex y. For each unvisited 
  // adjacent vertex, it adds it to the Queue, updates the 
  // visited array, and increments the element counter.
  while (element != 6)
  {

    if (element == 0)
    {
      visited[element] = y;
      element++;
    }
    else
    {
      // bool found checks whether the value was already visited
      bool found = false;
      for (int i = 0; i < element; i++)
      {
        if (visited[i] == y)
        {
          found = true;
        }
      }
      if (found == false)
      {
        visited[element] = y;
        element++;
      }
    }

    for (int i = 0; i < 6; i++)
    {
      if (x[y][i] == 1)
      {
        bool found = false;
        for (int j = 0; j < element; j++)
        {
          if (visited[j] == i)
          {
            found = true;
          }
        }
        if (found == false)
        {
          q.enqueue(i);
          visited[element] = i;
          element++;
        }
      }
    }

    // If the Queue becomes empty, the algorithm has 
    // finished traversing the graph, and it returns the 
    // visited array as the result. Otherwise, it dequeues 
    // the next vertex from the Queue and repeats the process.
    if (q.isEmpty())
    {
      // q.printQueue();
      // create a new array
      // add all the values into the list
      // then return the list
      int *list = new int[element];
      for (int i = 0; i < element; i++)
      {
        list[i] = visited[i];
      }
      return list;
    }

// first in first out, meaning for the first loop, 1 would be dequeued; y=1
    y = q.dequeue();
  }

  // q.printQueue();
  int *list = new int[element];
  for (int i = 0; i < element; i++)
  {
    list[i] = visited[i];
  }
  return list;
}

// The first vertex in the traversal is pushed onto 
// the stack and marked as visited. The algorithm then 
// iterates over the adjacent vertices of the current 
// vertex. If an adjacent vertex is not visited, it is 
// pushed onto the stack and marked as visited. This process 
// is repeated until there are no more adjacent vertices to visit.
int *DFS(int x[6][6], int y)
{
  Stack stack;

  int element = 0;
  int visited[6];

  stack.push(y);
  visited[element] = y;
  element++;

  for (int i = 0; i < 6; i++)
  {
    if (x[y][i] == 1)
    {
      bool found = false;
      // The code if (visited[j] == i) checks if the current node 
      // i has already been visited before. It does this by 
      // comparing the value of i with each previously visited 
      // node in the visited array using a loop (for loop) that 
      // iterates through each element in the array. If a match 
      // is found (the current node i has already been visited), 
      // the found variable is set to true. Otherwise, found remains 
      // false, indicating that the current node has not been visited 
      // before. This check is important to avoid visiting the same 
      //node multiple times during the traversal process.
      for (int j = 0; j < element; j++)
      {
        if (visited[j] == i)
        {
          found = true;
        }
      }
      if (found == false)
      {
        stack.push(i);
        visited[element] = i;
        element++;

        y = i;
        i = 0;
      }
    }

    // When there are no more adjacent vertices to visit, 
    // the algorithm pops the last vertex visited from the 
    // stack and repeats the process from that vertex until 
    // all vertices have been visited. If the stack becomes 
    // empty before all vertices are visited, it means that 
    // there are disconnected components in the graph and the 
    // algorithm has to start from another unvisited vertex. 
    // The traversal continues in this way until all vertices 
    // have been visited.
    if (i == 5 && element != 6)
    {
      if (stack.isEmpty())
      {
        int *list = new int[element];
        for (int i = 0; i < element; i++)
        {
          list[i] = visited[i];
        }
        return list;
      }
      y = stack.pop();
      i = 0;
    }
  }

  int *list = new int[element];
  for (int i = 0; i < element; i++)
  {
    list[i] = visited[i];
  }
  return list;
}

int main()
{
  // int N = 6;
  int G[6][6] = {
                    {0, 1, 0, 0, 0, 1}, 
                    {1, 0, 1, 0, 1, 0}, 
                    {0, 0, 0, 1, 1, 0}, 
                    {0, 0, 0, 0, 1, 0}, 
                    {0, 0, 1, 0, 0, 0}, 
                    {1, 0, 0, 0, 1, 0}
                    };
  int G_rev[6][6] = {
                    {0, 1, 0, 0, 0, 1}, 
                    {1, 0, 0, 0, 0, 0}, 
                    {0, 1, 0, 0, 1, 0}, 
                    {0, 0, 1, 0, 0, 0}, 
                    {0, 1, 1, 1, 0, 1}, 
                    {1, 0, 0, 0, 0, 0}
                    };

  int *BFS_List = BFS(G_rev, 0);

  int *DFS_List = DFS(G, 0);

  cout << "BFS: ";
  for (int i =0; i < 3; i++) {
    cout << BFS_List[i] << " ";
  }

  cout << endl << "DFS: ";
  for (int i =0; i < 6; i++) {
    cout << DFS_List[i] << " ";
  }
  cout << endl;
  int SCsize = 3;

  int strong_components[SCsize];
  int element = 0;
  for (int i = 0; i < 3; i++)
  {
    for (int j = 0; j < 6; j++)
    {
      if (BFS_List[i] == DFS_List[j])
      {
        strong_components[element++] = BFS_List[i];
      }
    }
  }

  for (int i = 0; i < 3; i++)
  {
    for (int j = 0; j < 6; j++)
    {
      G[strong_components[i]][j] = 0;
      G[j][strong_components[i]] = 0;

      G_rev[strong_components[i]][j] = 0;
      G_rev[j][strong_components[i]] = 0;
    }
  }

  int *newBFS_List = BFS(G_rev, 2);

  int *newDFS_List = DFS(G, 2);

  int newElement = 0;
  int newStrongComponents[3];
  for (int i = 0; i < 3; i++)
  {
    for (int j = 0; j < 3; j++)
    {
      if (newBFS_List[i] == newDFS_List[j])
      {
        newStrongComponents[newElement++] = newBFS_List[i];
      }
    }
  }

  cout << "First Strong Components: ";
  for (int i = 0; i < 3; i++)
  {
    cout << strong_components[i] << " ";
  }

  cout << endl << "2nd BFS: ";
  for (int i =0; i < 3; i++) {
    cout << newBFS_List[i] << " ";
  }

  cout << endl << "2nd DFS: ";
  for (int i =0; i < 3; i++) {
    cout << newDFS_List[i] << " ";
  }

  cout << endl
       << "Second Strong Components: ";
  for (int i = 0; i < 3; i++)
  {
    cout << newStrongComponents[i] << " ";
  }
}
