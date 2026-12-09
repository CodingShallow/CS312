#include <iostream>
#include <string>
#include <fstream>
#include "Grid.h"

int main()
{
	std::string str;
	std::fstream fin;
	size_t row, column;
	bool cont;
	aap::Point p, q;
	aap::Grid g;

	std::cout << "Enter the configuration file: ";
	std::cin >> str;

	fin.open(str.data(),std::fstream::in);

	if(fin.is_open())
	{
		fin >> row;
	        fin >> column;
		fin >> str;

		p = aap::Point(row,column);
		q = aap::Point(row,column);
		g = aap::Grid(p);
		cont = g.load(str);

		if(cont) 
		{
			fin >> row;
			fin >> column;
			p.set(row,column);

			fin >> row;
			fin >> column;
			q.set(row,column);

			g.set(p,q);
		}	
	}
	else
	{
		std::cout << "File did not open\n";
		cont = false;
	}
	fin.close();

	if(cont)
	{
		std::cout << "The grid:\n" << g << "\n";
		std::cout << "Enter the path: ";
		std::cin >> str;

		std::cout << "Your path is ";

		if(g.path(str)) {std::cout << "valid\n";}
		else {std::cout << "invalid\n";}
	}
	return 0;
}
