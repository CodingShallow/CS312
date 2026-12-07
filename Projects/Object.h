#ifndef OBJECT_H
#define OBJECT_H

#include <iostream>
#include <string>
#include <sstream>

namespace aap
{
	class Object
	{
		private:
		virtual std::string toString() const = 0;

		public:
		virtual ~Object() {}

		friend std::ostream& operator<<(std::ostream& out,const Object& obj)
		{
			out << obj.toString();
			return out;
		}
	};
}

#endif
