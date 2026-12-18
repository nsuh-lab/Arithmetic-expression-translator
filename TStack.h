#pragma once
#include <vector>

template<class T>

class TStack {
	int st_top = -1;
	std::vector<T> data;

public:
	TStack() {};
	TStack(size_t sz) { data.resize(sz); };
	TStack(const TStack& st) { st_top = st.st_top; data = st.data; };
	void push(T elem) { data.push_back(elem); st_top++; };
	void pop() { data.pop_back(); st_top--; };
	const T& top() { return data[st_top]; };
	bool empty() { 
		if (st_top == -1)
			return true;
		else
			return false;
	};
	size_t size() { return data.size(); };
	void swap(TStack tmp) {
		int t;
		t = tmp.st_top;
		tmp.st_top = st_top;
		st_top = t;
		data.swap(tmp.data);
	}
	bool operator==(const TStack& st) const{
		if ((st_top == st.st_top) && (data == st.data))
			return true;
		else
			return false;
	}
	bool operator!=(const TStack& st) const{
		if ((st_top != st.st_top) || (data != st.data))
			return true;
		else
			return false;
	}
};