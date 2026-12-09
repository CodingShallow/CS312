
#include <iostream>
#include <string>
#include "Point.h"
#include "Node.h"
#include "Grid.h"

int main()
{
    //Point Object
    aap::Point p(6,6), q;

    //Traverse Through All Possible Values of p
    for(size_t i = 0;i < p.rows();i += 1)
    {
        for(size_t j = 0;j < p.columns();j += 1)
        {
            p.row(i);
            p.column(j);

            std::cout << p << " ";
        }
        std::cout << "\n";
    }

    //Pointer Function Array of Adjacent Functions
    aap::Point (*move[4])(const aap::Point&) = {
        &aap::up,
        &aap::down,
        &aap::left,
        &aap::right
    };

    p.set(3,3);

    std::cout << "[" << p << "]\n";

    //Find Adjacent Points of p
    for(size_t i = 0;i < 4;i += 1)
    {
        q = move[i](p);
        std::cout << q << "\n";
    }

    p = aap::Point(5,5).set(0,0);
    q = aap::Point(5,5).set(1,3);

    //Construct a 5x5 Grid
    aap::Grid g(p);

    //Makes p and q the start and end position of g
    g.set(p,q);

    //Load sample layout
    g.load("0001110100101000001011000");

    std::cout << std::boolalpha;
    std::cout << "Grid:\n" << g;
    std::cout << "Start Position: " << p << "\n";
    std::cout << "End Position: " << q << "\n";

    std::cout << "The path (R,D,D,D,R,D,R,R,U,U,U,L)";
    std::cout << ((g.path("rdddrdrruuul"))?(" is "):(" is not "));
    std::cout << "a valid path\n";

    std::cout << "The path (R,R,D,R)";
    std::cout << ((g.path("rrdr"))?(" is "):(" is not "));
    std::cout << "a valid path\n";

    q.set(2,0);
    g.end(q);

    std::cout << "\nNew End Position: " << q
              << "\nGrid:\n" << g;

    std::cout << "The path (R,D,D,L)";
    std::cout << ((g.path("rddl"))?(" is "):(" is not "));
    std::cout << "a valid path\n";

    return 0;
}