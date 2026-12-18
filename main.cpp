#include "Ar_Expression.h"

int main() {
	try {
		std::string str;
		double res;
		while (str != " ") {
			std::cout << "Enter string: ";
			std::getline(std::cin, str);
			if (str == " ")
				return 0;
			Ar_Expression expr(str);
			std::vector<std::string> postf;
			res = expr.calculate();
			postf = expr.return_postfix();
			std::cout << res << '\n';
			//for (int i = 0; i < postf.size(); i++)
				//std::cout << postf[i];
		}
	}
	catch (const char* e) { std::cout << "Error: " << e << '\n'; }

	return 0;
}