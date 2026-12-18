#include "Tokens.h"

Tokens::Tokens(std::string str) {
	for (int i = 0; i < str.size(); i++) {
		if (str[i] != ' ')
			infix.push_back(str[i]);
	}
	op_priority = { {'+', 1}, {'-', 1}, {'*', 2}, {'/', 2} };
}

void Tokens::check_brackets() {
	TStack<char> st;
	for (int i = 0; i < infix.size(); i++) {
		if ((infix[i] == ')') && (st.empty()))
			throw "Incorrect brackets";
		if (infix[i] == '(')
			st.push(infix[i]);
		if ((infix[i] == ')') && (st.empty() == false))
			st.pop();
	}
	if (st.empty() == false)
		throw "Incorrect brackets";
	}

void Tokens::syntactic_check(){
	size_t sz = infix.size();

	Parse();
	for (int i = 0; i < sz; i++) {
		if ((infix[i] == '(') || (infix[i] == ')')) {
			if ((i == 0) && (infix[i] == ')'))
				throw "start with closed bracket";
			if ((i == sz - 1) && (infix[i] == '('))
				throw "end with opened bracket";
			if ((i != 0) && (i != sz - 1)) {
				if (((op_priority.count(infix[i - 1]) > 0) && (infix[i] == '(')) || ((infix[i - 1] == '(') && (infix[i] == '('))) {
					if (std::isdigit(static_cast<unsigned char>(infix[i + 1]))) 
						continue;
					if ((infix[i + 1] == '('))
						continue;
					if(op_priority.count(infix[i + 1]) > 0)
						throw "operation after opened brackets";
					if ((infix[i + 1] == ')'))
						throw "closed bracket directly after opened bracket";
				}
				if (((std::isdigit(static_cast<unsigned char>(infix[i - 1]))) && (infix[i] == ')')) || ((infix[i - 1] == ')') && (infix[i] == ')'))) {
					if (op_priority.count(infix[i + 1]) > 0)
						continue;
					if (infix[i + 1] == ')')
						continue;
					if(op_priority.count(infix[i + 1]) > 0)
						throw "operation after closed brackets";
					if (infix[i + 1] == '(')
						throw "opened_brackets_after_closed";
				}
				throw "Incorrect brackets";
			}
			if (i == 0) {
				if (std::isdigit(static_cast<unsigned char>(infix[i + 1])))
					continue;
				if ((infix[i + 1] == '('))
					continue;
				if ((op_priority.count(infix[i + 1]) > 0))
					throw "operation after opened brackets";
				if (infix[i + 1] == ')')
					throw "closed bracket directly after opened bracket";
			}
			if (i == sz - 1) {
				if (infix[i - 1] == ')')
					continue;
				if (std::isdigit(static_cast<unsigned char>(infix[i - 1])))
					continue;
				if (op_priority.count(infix[i - 1]) > 0)
					throw "closed brackets after operation";
			}
		}
	}
	check_brackets();
}

void Tokens::Parse() {
	State_of_number stat = State_of_number::EXPECT_NUMBER_WITHOUT_ZERO;
	for (char c : infix) {
		if (c != ' ') {
			if ((c == '(') || (c == ')'))
				lexems.push_back(std::string(1, c));
			if (((std::isdigit(static_cast<unsigned char>(c))) == 0) && (op_priority.count(c) == 0) && (c != '(') && (c != ')') && (c != '.'))
				throw "Incorrect value";
			switch (stat) {
			case State_of_number::EXPECT_NUMBER_WITHOUT_ZERO:
				if ((std::isdigit(static_cast<unsigned char>(c))) && (static_cast<int>(c - '0') != 0)) {
					stat = State_of_number::EXPECT_NUMBER_OR_DOT;
					lexems.push_back(std::string(1, c));
				}
				if (static_cast<int>(c - '0') == 0) {
					stat = State_of_number::EXPECT_DOT;
					lexems.push_back(std::string(1, c));
				}
				if ((c == '.') || (op_priority.count(c) > 0))
					stat = State_of_number::ERROR;
				break;
			case State_of_number::EXPECT_NUMBER_OR_DOT:
				if (std::isdigit(static_cast<unsigned char>(c))) {
					lexems[lexems.size() - 1].push_back(c);
				}
				if (c == '.') {
					stat = State_of_number::EXPECT_NUMBER_AFTER_DOT;
					lexems[lexems.size() - 1].push_back(c);
				}
				if (op_priority.count(c) > 0) {
					lexems.push_back(std::string(1, c));
					stat = State_of_number::EXPECT_NUMBER_WITHOUT_ZERO;
				}
				break;
			case State_of_number::EXPECT_DOT:
				if (c == '.') {
					stat = State_of_number::EXPECT_NUMBER_AFTER_DOT;
					lexems[lexems.size() - 1].push_back(c);
				}
				if (std::isdigit(static_cast<unsigned char>(c)))
					stat = State_of_number::ERROR;
				if (op_priority.count(c) > 0) {
					lexems.push_back(std::string(1, c));
					stat = State_of_number::EXPECT_NUMBER_WITHOUT_ZERO;
				}
				break;
			case State_of_number::EXPECT_NUMBER_AFTER_DOT:
				if (std::isdigit(static_cast<unsigned char>(c))) {
					stat = State_of_number::EXPECT_NUMBER_AFTER_DOT_AGAIN;
					lexems[lexems.size() - 1].push_back(c);
				}
				else
					stat = State_of_number::ERROR;
				break;
			case State_of_number::EXPECT_NUMBER_AFTER_DOT_AGAIN:
				if (std::isdigit(static_cast<unsigned char>(c)))
					lexems[lexems.size() - 1].push_back(c);
				if (c == '.')
					stat = State_of_number::ERROR;
				if (op_priority.count(c) > 0) {
					lexems.push_back(std::string(1, c));
					stat = State_of_number::EXPECT_NUMBER_WITHOUT_ZERO;
				}
				break;
			case State_of_number::ERROR:
				throw "Incorrect value";
			default: break;
			}
		}
	}
	if ((stat == State_of_number::EXPECT_NUMBER_AFTER_DOT) || (stat == State_of_number::ERROR))
		throw "Error";
	if (op_priority.count(lexems[lexems.size() - 1][0]) > 0)
		throw "Expression end with operation";
	for (int i = 0; i < lexems.size(); i++) {
		if (std::isdigit(static_cast<unsigned char>(lexems[i][0])))
			operands.push_back(lexems[i]);
	}
}

std::vector<std::string> Tokens::get_lexems() {
	return lexems;
}

std::vector<std::string> Tokens::get_operands() {
	return operands;
}

std::map<char, int> Tokens::get_op_priority() {
	return op_priority;
}