#pragma once
#include "Tokens.h"

class Ar_Expression{
	Tokens tok;
	std::vector<std::string> postfix;
public:
	Ar_Expression() {};
	Ar_Expression(std::string str) : tok(str) { tok.syntactic_check(); };
	void to_postfix();
	double calculate();
	std::vector<std::string> return_postfix() { return postfix; };
};