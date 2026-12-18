#pragma once
#include <string>
#include <map>
#include <vector>
#include <cctype>
#include "TStack.h"
#include <iostream>

enum class State_of_number {
	EXPECT_NUMBER_WITHOUT_ZERO,
	EXPECT_DOT,
	EXPECT_NUMBER_OR_DOT,
	EXPECT_NUMBER_AFTER_DOT,
	EXPECT_NUMBER_AFTER_DOT_AGAIN,
	ERROR
};


class Tokens {
	std::string infix;
	std::vector<std::string> lexems;
	std::vector<std::string> operands;
	std::map<char, int> op_priority;

public:
	Tokens() = default;
	Tokens(std::string str);
	void Parse();
	void check_brackets();
	void syntactic_check();
	std::vector<std::string> get_lexems();
	std::vector<std::string> get_operands();
	std::map<char, int> get_op_priority();
};