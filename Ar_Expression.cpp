#include "Ar_Expression.h"

void Ar_Expression::to_postfix() {
	TStack<std::string> st;
	std::vector<std::string> lex = tok.get_lexems();
	std::map<char, int> operations = tok.get_op_priority();

	for (int i = 0; i < lex.size(); i++) {
		if (lex[i] == "(") {
			st.push(lex[i]);
			continue;
		}
		if (lex[i] == ")") {
			while (st.top() != "(") {
				postfix.push_back(st.top());
				st.pop();
			}
			st.pop();
			continue;
		}
		if (operations.count(lex[i][0]) > 0) {
			std::string top_stack;
			while (!st.empty()) {
				top_stack = st.top();
				if (operations[lex[i][0]] <= operations[top_stack[0]]) {
					postfix.push_back(top_stack);
					st.pop();
				}
				else {
					st.push(lex[i]);
					break;
				}
			}
			if (st.empty() == true) {
				st.push(lex[i]);
				continue;
			}
		}
		if (std::isdigit(static_cast<unsigned char> (lex[i][0]))) {
			postfix.push_back(lex[i]);
			continue;
		}
	}
	while (!st.empty()) {
		postfix.push_back(st.top());
		st.pop();
	}
}

double Ar_Expression::calculate() {
	TStack<double> st;
	double left_op, right_op;

	to_postfix();
	for (int i = 0; i < postfix.size(); i++) {
		if (std::isdigit(static_cast<unsigned char>(postfix[i][0]))) {
			st.push(std::stod(postfix[i]));
		}
		if (postfix[i] == "+") {
			right_op = st.top();
			st.pop();
			left_op = st.top();
			st.pop();
			st.push(right_op + left_op);
			continue;
		}
		if (postfix[i] == "-") {
			right_op = st.top();
			st.pop();
			left_op = st.top();
			st.pop();
			st.push(left_op - right_op);
			continue;
		}
		if (postfix[i] == "*") {
			right_op = st.top();
			st.pop();
			left_op = st.top();
			st.pop();
			st.push(right_op * left_op);
			continue;
		}
		if (postfix[i] == "/") {
			right_op = st.top();
			st.pop();
			left_op = st.top();
			st.pop();
			if (right_op == 0)
				throw "Division by zero";
			st.push(left_op / right_op);
			continue;
		}
	}
	return st.top();
}