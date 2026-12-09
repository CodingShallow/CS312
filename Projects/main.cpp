
#include <iostream>
#include <string>
#include <fstream>
#include "PathFinder.h"

using namespace std;
using namespace aap;

// Displays and validates a path.
void DisplayPath(ostream& out, const Grid& g,
                 const string& label, const string& path)
{
    out << label << ": ";

    if(path.empty())
    {
        out << "No path";
    }
    else
    {
        out << path;
    }

    out << "\n";
    out << "Path length: " << path.length() << "\n";
    out << "Valid path: " << boolalpha << g.path(path);
    out << "\n\n";
}

// Runs an individual experiment.
void RunTest(int number, string name,
             size_t rows, size_t columns,
             string layout,
             size_t sr, size_t sc,
             size_t er, size_t ec,
             string expectedBFS, string expectedDFS)
{
    Point start(rows, columns);
    Point end(rows, columns);

    start.set(sr, sc);
    end.set(er, ec);

    Grid g(start);

    g.load(layout);
    g.set(start, end);

    // Run both search algorithms.
    string actualBFS = PathFinderBreadth(g);
    string actualDFS = PathFinderDepth(g);

    // Create an output file.
    string filename = "test" + to_string(number) + ".txt";
    ofstream fout(filename);

    if(!fout)
    {
        cout << "Unable to create " << filename << "\n";
        return;
    }

    // Display results in the output file.
    fout << "Test Case " << number << ": " << name << "\n";
    fout << "Dimensions: " << rows << " x " << columns << "\n";
    fout << "Layout: " << layout << "\n";
    fout << "Start: " << start << "\n";
    fout << "End: " << end << "\n\n";
    fout << "Grid:\n" << g << "\n";

    DisplayPath(fout, g, "Expected BFS", expectedBFS);
    DisplayPath(fout, g, "Actual BFS", actualBFS);
    DisplayPath(fout, g, "Expected DFS", expectedDFS);
    DisplayPath(fout, g, "Actual DFS", actualDFS);

    fout << "BFS matches expected: "
         << boolalpha << (expectedBFS == actualBFS) << "\n";

    fout << "DFS matches expected: "
         << boolalpha << (expectedDFS == actualDFS) << "\n";

    fout.close();

    // Display results in the terminal.
    cout << "Test Case " << number << ": " << name << "\n";
    cout << g << "\n";

    DisplayPath(cout, g, "Expected BFS", expectedBFS);
    DisplayPath(cout, g, "Actual BFS", actualBFS);
    DisplayPath(cout, g, "Expected DFS", expectedDFS);
    DisplayPath(cout, g, "Actual DFS", actualDFS);

    cout << "BFS matches expected: "
         << boolalpha << (expectedBFS == actualBFS) << "\n";

    cout << "DFS matches expected: "
         << boolalpha << (expectedDFS == actualDFS) << "\n";

    cout << "Results saved to " << filename << "\n";
    cout << "----------------------------------------\n\n";
}

int main()
{
    // Test Case 1: Straight Path
    RunTest(1, "Straight Path",
            2, 5,
            "0000011110",
            0, 0,
            1, 4,
            "rrrrd",
            "rrrrd");

    // Test Case 2: Verification
    RunTest(2, "Verification",
            5, 5,
            "0001110100101000001011000",
            0, 0,
            1, 3,
            "rdddrdrruuul",
            "rdddrdrruuul");

    // Test Case 3: No Path
    RunTest(3, "No Path",
            3, 3,
            "011010111",
            0, 0,
            1, 2,
            "",
            "");

    // Test Case 4: Multiple Paths
    RunTest(4, "Multiple Paths",
            4, 4,
            "0000010000001000",
            0, 0,
            3, 3,
            "ddrdrr",
            "ddrdruuurddd");

    // Test Case 5: Single Path
    RunTest(5, "Single Path",
            5, 5,
            "0000011110100101010010001",
            0, 0,
            2, 2,
            "rrrrdddldlluur",
            "rrrrdddldlluur");

    cout << "All five experiments completed.\n";

    return 0;
}