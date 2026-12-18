#include <gtest/gtest.h>
#include "Ar_Expression.h"

TEST(Ar_Expression, Simple){
	std::string str = { "1 + 2" };
	double res;
	double expected_res = 3.0;
	Ar_Expression expr(str);
	res = expr.calculate();
	EXPECT_EQ(res, expected_res);
}
TEST(Ar_Expression, Expression_with_double){
	std::string str = { "3.0111111 + 2.0111111" };
	double res;
	double expected_res = 5.0222222;
	Ar_Expression expr(str);
	res = expr.calculate();
	EXPECT_EQ(res, expected_res);
}
TEST(Ar_Expression, Expression_with_brackets) {
	std::string str = { "3 * (5+2)" };
	double res;
	double expected_res = 21;
	Ar_Expression expr(str);
	res = expr.calculate();
	EXPECT_EQ(res, expected_res);
}
TEST(Ar_Expression, Expression_with_different_priority) {
	std::string str = { "1 + 2 * 3 + 4 / 4" };
	double res;
	double expected_res = 8;
	Ar_Expression expr(str);
	res = expr.calculate();
	EXPECT_EQ(res, expected_res);
}
TEST(Ar_Expression, Expression_with_division_by_zero) {
	try {
		std::string str = { "2 * 4/0" };
		Ar_Expression expr(str);
		expr.calculate();
	}
	catch (const char* err) { EXPECT_STREQ(err, "Division by zero"); }
}
TEST(Ar_Expression, Expression_with_many_pluses_in_a_row) {
	std::string str = { "1+4+2+3+3+2+4+1+5" };
	double res;
	double expected_res = 25;
	Ar_Expression expr(str);
	res = expr.calculate();
	EXPECT_EQ(res, expected_res);
}
TEST(Ar_Expression, Expression_with_many_minuses_in_a_row) {
	std::string str = { "6-1-1-1-1-1-1" };
	double res;
	double expected_res = 0;
	Ar_Expression expr(str);
	res = expr.calculate();
	EXPECT_EQ(res, expected_res);
}
TEST(Ar_Expression, Expression_with_many_division_in_a_row) {
	std::string str = { "64/2/2/2/2/2/2" };
	double res;
	double expected_res = 1;
	Ar_Expression expr(str);
	res = expr.calculate();
	EXPECT_EQ(res, expected_res);
}
TEST(Ar_Expression, Expression_with_division_and_multiplication) {
	std::string str = { "3 * 10 / 2 / 5 * 10" };
	double res;
	double expected_res = 30;
	Ar_Expression expr(str);
	res = expr.calculate();
	EXPECT_EQ(res, expected_res);
}
TEST(Ar_Expression, Expression_with_many_operations_and_brackets) {
	std::string str = { "2 * (3 - 2 * 5 + 2 * (1 + 9 * (0.1 + 0.9))) / (3 - 2)" };
	double res;
	double expected_res = 26;
	Ar_Expression expr(str);
	res = expr.calculate();
	EXPECT_EQ(res, expected_res);
}
TEST(Ar_Expression, Number_start_with_zero_then_number) {
	try {
		std::string str = { "01.123 + 1" };
		double res;
		Ar_Expression expr(str);
	}
	catch (const char* err) { EXPECT_STREQ(err, "Incorrect value"); }
}
TEST(Ar_Expression, Expression_start_with_dot) {
	try {
		std::string str = { ".123 + 23" };
		double res;
		Ar_Expression expr(str);
	}
	catch (const char* err) { EXPECT_STREQ(err, "Incorrect value"); }
}
TEST(Ar_Expression, operation_after_dot) {
	try {
		std::string str = { "0.123 + 0.+2" };
		double res;
		Ar_Expression expr(str);
	}
	catch (const char* err) { EXPECT_STREQ(err, "Incorrect value"); }
}
TEST(Ar_Expression, Double_dot) {
	try {
		std::string str = { "1..123 + 1" };
		double res;
		Ar_Expression expr(str);
	}
	catch (const char* err) { EXPECT_STREQ(err, "Incorrect value"); }
}
TEST(Ar_Expression, Incorrect_brackets) {
	try {
		std::string str = { "(1.23 + 23 * (23+3)" };
		double res;
		Ar_Expression expr(str);
	}
	catch (const char* err) { EXPECT_STREQ(err, "Incorrect brackets"); }
}
TEST(Ar_Expression, Start_with_closed_brackets) {
	try {
		std::string str = { ")1+2" };
		double res;
		Ar_Expression expr(str);
	}
	catch (const char* err) { EXPECT_STREQ(err, "start with closed bracket"); }
}
TEST(Ar_Expression, end_with_opened_brackets) {
	try {
		std::string str = { "1+2 - (0+1(" };
		double res;
		Ar_Expression expr(str);
	}
	catch (const char* err) { EXPECT_STREQ(err, "end with opened bracket"); }
}
TEST(Ar_Expression, closed_brackets_after_operations) {
	try {
		std::string str = { "1* (2+)" };
		double res;
		Ar_Expression expr(str);
	}
	catch (const char* err) { EXPECT_STREQ(err, "closed brackets after operation"); }
}
TEST(Ar_Expression, opened_and_closed_brackets) {
	try {
		std::string str = { "1 + ()" };
		double res;
		Ar_Expression expr(str);
	}
	catch (const char* err) { EXPECT_STREQ(err, "closed bracket directly after opened bracket"); }
}
TEST(Ar_Expression, brackets_inside_brackets) {
	std::string str = { "1 + (2*3+(2-(1+2)))" };
	double res;
	EXPECT_NO_THROW(Ar_Expression expr(str));
}
TEST(Ar_Expression, unsupported_symbols) {
	try {
		std::string str = { "(2& + $)" };
		double res;
		Ar_Expression expr(str);
	}
	catch (const char* err) { EXPECT_STREQ(err, "Incorrect value"); }
}
TEST(Ar_Expression, check_parse_expression_with_spaces) {
	std::string str = { "(2 + 2) *              3" };
	std::vector<std::string> res;
	std::vector<std::string> expected_res = { "(", "2", "+", "2", ")", "*", "3"};
	Tokens expr(str);
	expr.Parse();
	res = expr.get_lexems();
	EXPECT_EQ(res, expected_res);
}
TEST(Ar_Expression, check_parse_expression_with_double_numbers) {
	std::string str = { "0.11 + 4.3*3" };
	std::vector<std::string> res;
	std::vector<std::string> expected_res = {"0.11", "+", "4.3", "*", "3"};
	Tokens expr(str);
	expr.Parse();
	res = expr.get_lexems();
	EXPECT_EQ(res, expected_res);
}
TEST(Ar_Expression, check_parse_expression_with_numbers) {
	std::string str = { "100100100 + 200200200 - 999099909990" };
	std::vector<std::string> res;
	std::vector<std::string> expected_res = { "100100100", "+", "200200200", "-", "999099909990" };
	Tokens expr(str);
	expr.Parse();
	res = expr.get_lexems();
	EXPECT_EQ(res, expected_res);
}
TEST(Ar_Expression, check_postfix) {
	std::string str = { "2+3*4" };
	std::vector<std::string> res;
	std::vector<std::string> expected_res = {"2", "3", "4", "*", "+"};
	Ar_Expression expr(str);
	expr.to_postfix();
	res = expr.return_postfix();

	EXPECT_EQ(res, expected_res);
}
TEST(Ar_Expression, check_postfix_expression_with_brackets) {
	std::string str = { "(2+3)*4" };
	std::vector<std::string> res;
	std::vector<std::string> expected_res = {"2", "3", "+", "4", "*"};
	Ar_Expression expr(str);
	expr.to_postfix();
	res = expr.return_postfix();

	EXPECT_EQ(res, expected_res);
}
TEST(Ar_Expression, check_postfix_expression_with_many_brackets) {
	std::string str = { "(1 + 2 * (3 - 2 / (5 + 6)))" };
	std::vector<std::string> res;
	std::vector<std::string> expected_res = { "1", "2", "3", "2", "5", "6", "+", "/", "-", "*", "+"};
	Ar_Expression expr(str);
	expr.to_postfix();
	res = expr.return_postfix();

	EXPECT_EQ(res, expected_res);
}