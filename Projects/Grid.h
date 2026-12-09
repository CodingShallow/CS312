
#ifndef GRID_H
#define GRID_H

#include <iostream>
#include <string>
#include <cctype>
#include <sstream>
#include "Point.h"

namespace aap
{
    class Grid : public Object
    {
        private:
        std::string bds[2];
        Point eds[2];

        std::string toString() const override
        {
            std::stringstream out;
            size_t s = eds[0].hash();
            size_t e = eds[1].hash();
            size_t c = eds[0].columns();
            size_t n = bds[0].size();

            for(size_t i = 0;i < n;i += 1)
            {
                //if(i % c == 0) {out << "|";}
                if(s == i) {out << "|S|";}
                else if(e == i) {out << "|E|";}
                else if(bds[0][i] == '0') {out << "| |";}
                else {out << "|X|";}

                if((i + 1) % c == 0) {out << "\n";}
            }
            return out.str();
        }

        bool validate(const std::string& str)
        {
            if(str.size() == bds[0].size())
            {
                for(auto i : str)
                {
                    if(i != '0' && i != '1')
                    {
                        return false;
                    }
                }
                bds[0] = str;
                bds[1] = std::string(bds[0].size(),'0');
                return true;
            }
            return false;
        }

        public:
        Grid()
        {
            for(size_t i = 0;i < 2;i += 1)
            {
                bds[i] = std::string(16,'0');
                eds[i] = Point(4,4).set(3*i,3*i);
            }
        }

        Grid(const Point& p)
        {
            size_t r = p.rows();
            size_t c = p.columns();

            for(size_t i = 0;i < 2;i += 1)
            {
                bds[i] = std::string(r*c,'0');
                eds[i] = Point(r,c).set((r-1)*i,(c-1)*i);
            }
        }

        Grid(const Grid& obj)
        {
            for(size_t i = 0;i < 2;i += 1)
            {
                bds[i] = obj.bds[i];
                eds[i] = obj.eds[i];
            }
        }

        Grid& operator=(const Grid& rhs)
        {
            if(this != &rhs)
            {
                for(size_t i = 0;i < 2;i += 1)
                {
                    bds[i] = rhs.bds[i];
                    eds[i] = rhs.eds[i];
                }
            }
            return *this;
        }

        virtual ~Grid() {}

        size_t rows() const {return eds[0].rows();}

        size_t columns() const {return eds[0].columns();}

        Grid& start(const Point& p)
        {
            if(same(p,eds[0]) && p != eds[1])
            {
                eds[0] = p;
                bds[1] = std::string(bds[0].size(),'0');
            }
            return *this;
        }

        Grid& end(const Point& p)
        {
            if(same(p,eds[0]) && p != eds[0])
            {
                eds[1] = p;
                bds[1] = std::string(bds[0].size(),'0');
            }
            return *this;
        }

        const Point& start() const {return eds[0];}

        const Point& end() const {return eds[1];}

        Grid& set(const Point& s,const Point& e)
        {
            if(same(s,e) && same(e,eds[0]) && s != e)
            {
                eds[0] = s;
                eds[1] = e;
                bds[1] = std::string(bds[0].size(),'0');
            }
            return *this;
        }

        void visit(const Point& p)
        {
            if(same(eds[0],p))
            {
                size_t s = eds[0].hash();
                size_t e = eds[1].hash();
                size_t i = p.hash();
                char a = bds[0][i];

                if(i == s || i == e || a == '0')
                {
                    bds[1][i] = '1';
                }
            }
        }

        bool visited(const Point& p) const
        {
            if(same(eds[0],p))
            {
                size_t s = eds[0].hash();
                size_t i = p.hash();
                char a = bds[1][i];
                char b = bds[0][i];

                return (i == s) || (b == '1') || (a == '1');
            }
            return false;
        }

        bool load(const std::string& str)
        {
            return validate(str);
        }

        void reset()
        {
            bds[1] = std::string(bds[0].size(),'0');
        }

        bool path(const std::string& str) const
        {
            Point p = eds[0], q;
            char s;
            size_t n = str.size();

            for(size_t i = 0;i < n;i += 1)
            {
                s = tolower(str[i]);
                q = p;

                if(s == 'l') {p = left(p);}
                else if(s == 'r') {p = right(p);}
                else if(s == 'u') {p = up(p);}
                else if(s == 'd') {p = down(p);}
                else {return false;}

                s = bds[0][p.hash()];

                if(q == p || (i < n - 1 && s == '1'))
                {
                    return false;
                }
            }
            return p == eds[1];
        }
    };
}

#endif