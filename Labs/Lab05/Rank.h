#ifndef RANK_H
#define RANK_H

#include <iostream>
#include <string>
#include <sstream>
#include "Object.h"

namespace aal
{
	template <class T>
	class Rank : public Object
	{
		private:
		static size_t count;
		size_t create;
	      	T key;
		size_t value;	

		std::string toString() const override
		{
			std::stringstream out;
			out << "(" << key << "," << value << ")";
			return out.str();
		}

		public:
		Rank() 
		{
			create = count;
			count += 1;
			key = T();
			value = 0;
		}

		Rank(const T& key,size_t value)
		{
			create = count;
			count += 1;
			this->key = key;
			this->value = value;
		}

		Rank(const Rank<T>& obj)
		{
			create = count;
			count += 1;
			key = obj.key;
			value = obj.value;
		}

		Rank<T>& operator=(const Rank<T>& rhs)
		{
			if(this != &rhs)
			{
				create = rhs.create;
				key = rhs.key;
				value = rhs.value;
			}
			return *this;
		}

		~Rank() {}

		const T& data() const {return key;}

		T& data() {return key;}

		size_t order() const {return value;}

		size_t& order() {return value;}	

		friend bool operator==(const Rank<T>& lhs,const Rank<T>& rhs)
		{
			return (lhs.create == rhs.create);
		}
		
		friend bool operator!=(const Rank<T>& lhs,const Rank<T>& rhs)
		{
			return (lhs.create != rhs.create);
		}

		friend bool operator<(const Rank<T>& lhs,const Rank<T>& rhs)
		{
			return (lhs.value <= rhs.value) && (lhs.create < rhs.create);
		}
		
		friend bool operator<=(const Rank<T>& lhs,const Rank<T>& rhs)
		{
			return (lhs.create == rhs.create) || (lhs.value <= rhs.value);
		}
		
		friend bool operator>(const Rank<T>& lhs,const Rank<T>& rhs)
		{
			return (lhs.value >= rhs.value) && (lhs.create < rhs.create);
		}
		
		friend bool operator>=(const Rank<T>& lhs,const Rank<T>& rhs)
		{
			return (lhs.create == rhs.create) || (lhs.value >= rhs.value);
		}

	};

	template <class T> size_t Rank<T>::count = 0;
}

#endif
