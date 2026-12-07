#ifndef POINT_H
#define POINT_H

#include <iostream>
#include <string>
#include <sstream>
#include "Object.h"

namespace aap
{
	class Point : public Object 
	{
		private:
		size_t dimen[2];
		size_t point[2];

		std::string toString() const override 
		{
			std::stringstream out;
			out << "(" << point[0] << "," << point[1] << ")";
			return out.str();
		}

		public:
		Point() 
		{
			for(size_t i = 0;i < 2;i += 1)
			{
				dimen[i] = 3;
				point[i] = 0;
			}
		}

		Point(size_t r, size_t c) 
		{
			size_t dt[2] = {3,3};

			if(r < 25 && c < 25 && r*c != 0)
			{
				dt[0] = r;
				dt[1] = c;
			}

			for(size_t i = 0;i < 2;i += 1)
			{
				dimen[i] = dt[i];
				point[i] = 0;
			}
		}

		Point(const Point& obj)
		{
			for(size_t i = 0;i < 2;i += 1)
			{
				dimen[i] = obj.dimen[i];
				point[i] = obj.point[i];
			}
		}

		Point& operator=(const Point& rhs)
		{
			if(this != &rhs)
			{
				for(size_t i = 0;i < 2;i += 1)
				{
					dimen[i] = rhs.dimen[i];
					point[i] = rhs.point[i];
				}
			}
			return *this;
		}

		virtual ~Point() {}

		size_t rows() const {return dimen[0];}

		size_t columns() const {return dimen[1];}

		size_t row() const {return point[0];}

		size_t column() const {return point[1];}
		
		Point& row(size_t obj) 
		{
			if(obj < dimen[0]) {point[0] = obj;}
			return *this;
		}

		Point& column(size_t obj) 
		{
			if(obj < dimen[1]) {point[1] = obj;}
			return *this;
		}

		Point& set(size_t r, size_t c) 
		{
			if(r < dimen[0] && c < dimen[1]) 
			{
				point[0] = r;
				point[1] = c;
			}
			return *this;	
		}

		size_t hash() const 
		{
			return (point[0] * dimen[1] + point[1]);
		}

		friend bool same(const Point& lhs,const Point& rhs)
		{
			bool r = (lhs.dimen[0] == rhs.dimen[0]);
		        bool c = (lhs.dimen[1] == rhs.dimen[1]);
			return r && c;
		}

		friend bool operator==(const Point& lhs,const Point& rhs)
		{
			return same(lhs,rhs) && lhs.hash() == rhs.hash();
		}

		friend bool operator!=(const Point& lhs,const Point& rhs)
		{
			return !(lhs == rhs);
		}	
	};
		
	Point left(const Point& p) 
	{
		Point q = p;
		size_t v = q.column();
		
		if(v > 0) {q.column(v - 1);}
		return q;
	}

	Point right(const Point& p) 
	{
		Point q = p;
		size_t v = q.column();
		
		if(v < q.columns() - 1) {q.column(v + 1);}
		return q;
	}

	Point up(const Point& p) 
	{
		Point q = p;
		size_t v = q.row();
		
		if(v > 0) {q.row(v - 1);}
		return q;
	}

	Point down(const Point& p) 
	{
		Point q = p;
		size_t v  = q.row();

		if(v < q.rows() - 1) {q.row(v + 1);}
		return q;
	}
}

#endif
