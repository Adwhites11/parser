#include <stdint.h>
#include <iostream>
#include "Parser.h"


int main()
{
	MathParser::Parser p;
	std::string input;
	while (true)
	{
		std::cout << "expr: ";
		std::getline(std::cin, input);
		if (input == "stop")
			break;
		p.construct_tree(input);
		if (p.en_variables() == true)
			p.enter_variables();
		std::cout << p.get_solution() << std::endl;
		std::cin.clear(); 
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	}
	return 0;



	
	/*p.construct_tree(const_cast<char*>("((4 + 5) * -4) + (3+5)"));
	std::cout << "\n" << p.get_solution() << std::endl;*/

	//p.construct_tree("-(a + -b) ^ 2 + 1");
	//p.set_variables(std::vector<long double>() = { 10, 5 });
	//std::cout << p.get_solution();

	//p.construct_tree(const_cast<char*>("sqrt 9 + 2"));
	//std::cout << "\n" << p.get_solution() << std::endl;

	//std::cout << (int)pow((5 * -3), 2) % -4 << std::endl;


	// со скобками разобрались
	//p.construct_tree(const_cast<char*>("(5 * (((2) + (3))))"));
	//std::cout << "\nresolution = " << p.get_solution() << "\n\n\n";

	//p.construct_tree(const_cast<char*>("(5 * a)^2 % -4"));
	//p.set_variables(std::vector<long double>() = { 3 });
	//std::cout << "\nresolution = " << p.get_solution() << "\n\n\n";

	/*p.construct_tree(const_cast<char*>("2 + (sqrt (q) * 2)"));
	p.set_variables(std::vector<long double>() = {64.0});
	std::cout << "\nresolution = " << p.get_solution() << "\n\n\n";*/


	//p.construct_tree(const_cast<char*>("(45 + (log2 (8 / 2) * 3) + ((45 / 5) - 3))"));
	//std::cout << "\nresolution = " << p.get_solution() << "\n\n\n";

	//p.construct_tree(const_cast<char*>("((15 + ctgd a) + 5) * -5"));
	//p.set_variables(std::vector<long double>() = { 45 });
	//std::cout << "\n" << p.get_solution() << std::endl;
	// 
	//p.clear_variables();
	////p.set_variables(std::vector<long double>() = { 1000 });
	//try
	//{
	//	std::cout << "\n" << p.get_solution() << std::endl;
	//}
	//catch (NotInitVariable niv)
	//{
	//	std::cout << "You don't init variables <<" << niv.get_var() << ">>\n";
	//}
	//p.construct_tree(const_cast<char*>("5 + 7 - 8 + (6 - -2) * 3"));
	//std::cout << "\n" << p.get_solution() << std::endl;
	//p.construct_tree(const_cast<char*>("(6 + -2) ^ 2"));
	//std::cout << "\n" << p.get_solution() << std::endl;

	//p.construct_tree(const_cast<char*>("-6 ^ 2 + 2"));
	//std::cout << "\n" << p.get_solution() << std::endl;

	//p.construct_tree(const_cast<char*>("6 ^ 2 * 2"));
	//std::cout << "\n" << p.get_solution() << std::endl;

	//p.construct_tree(const_cast<char*>("6 ^ (-2 * -2)"));
	//std::cout << "\n" << p.get_solution() << std::endl;

	//p.construct_tree(const_cast<char*>("(2 + 2) ^ -(2 * 2)"));
	//std::cout << "\n" << p.get_solution() << std::endl;
	

}