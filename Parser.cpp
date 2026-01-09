#include "Parser.h"
#include <iostream>
#include <corecrt_math_defines.h>
#include <cmath>
#include <map>

void MathParser::Parser::construct_tree(std::string expr)
{
	tree.construct_tree(expr);
}

long double MathParser::Parser::get_solution()
{
	for (size_t i = 0; i < tree.variables.size(); i++)
		if (!tree.variables[i]->init) throw Except_NotInitVariable(tree.variables[i]->operator_);

	while (tree.root->type == Tokens::NUL && tree.root->right_child == nullptr)
	{
		ParserNode* temp;
		temp = tree.root;
		tree.root = tree.root->left_child;
		if (temp->negative) tree.root->negative = true;
		delete temp;
	}
	if (tree.root->type == Tokens::NUL && !tree.root->negative)
	{
		tree.root->left_child->negative = true;
	}
	return get_node_result(tree.root);
}

long double MathParser::Parser::get_node_result(ParserNode* leaf)
{
	long double ret = 0;
	if (leaf->type == Tokens::OPERAND || leaf->type == Tokens::VARIABLE)
	{
		ret =  leaf->negative ? leaf->operand * (-1) : leaf->operand;
	}
	else if (leaf->type == Tokens::OPERATOR)
	{
		long double res1, res2;
		res1 = get_node_result(leaf->left_child);
		res2 = get_node_result(leaf->right_child);


		switch (leaf->operator_)
		{
		case '*':
			ret = res1 * res2;
			break;
		case '/':
			ret = res1 / res2;
			break;
		case '+':
			ret = res1 + res2;
			break;
		case '-':
			ret = res1 - res2;
			break;
		case '%':
			res2 = abs(res2);
			if (res1 >= 0)
			{
				long double temp = res1;
				while (true)
				{
					if (temp - res2 < 0) break;
					temp -= res2;
				}
				ret = temp;
			}
			else
			{
				long double temp = res1;
				while (true)
				{
					if (temp + res2 > 0) break;
					temp += res2;
				}
				ret = temp;
			}
			break;
		case '^':
			ret = pow(res1, res2);
			break;
		}
		if (leaf->negative) ret = ret * (-1);
	}
	else if (leaf->type == Tokens::UNAR_FUNC)
	{
		switch (leaf->func_type)
		{
		case Functions::COSD:
			ret = cos(get_node_result(leaf->left_child) * (M_PI / 180.0));
			break;
		case Functions::COSR:
			ret = cos(get_node_result(leaf->left_child));
			break;
		case Functions::SIND:
			ret = sin(get_node_result(leaf->left_child) * (M_PI / 180.0));
			break;
		case Functions::SINR:
			ret = sin(get_node_result(leaf->left_child));
			break;
		case Functions::TGD:
			ret = tan(get_node_result(leaf->left_child) * (M_PI / 180.0));
			break;
		case Functions::TGR:
			ret = tan(get_node_result(leaf->left_child));
			break;
		case Functions::CTGD:
		{
			long double temp = get_node_result(leaf->left_child) * (M_PI / 180.0);
			ret = cos(temp) / sin(temp);
			break;
		}
		case Functions::CTGR:
		{
			long double temp = get_node_result(leaf->left_child);
			ret = cos(temp) / sin(temp);
			break;
		}
		case Functions::LOG2:
			ret = log2(get_node_result(leaf->left_child));
			break;
		case Functions::LOG10:
			ret = log10(get_node_result(leaf->left_child));
			break;
		case Functions::SQRT:
			ret = sqrt(get_node_result(leaf->left_child));
			break;
		default:
			break;
		}
		if (leaf->negative) ret = ret * (-1);
	}
	
	return ret;

}

void MathParser::Parser::enter_variables()
{
	std::map<char, long double> variables_;
	long double op = 0;
	for (int i = 0; i < this->tree.variables.size(); i++)
		variables_.emplace(this->tree.variables[i]->operator_, 0);

	for (auto it = variables_.begin(); it != variables_.end(); ++it)
	{
		std::cout << it->first << " = ";
		while (!(std::cin >> op))
		{
			std::cout << "Invalid input. Please enter an integer: ";
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			std::cout << it->first << " = ";
		}
		it->second = op;
	}
	
	for (int i = 0; i < this->tree.variables.size(); i++)
	{
		
		tree.variables[i]->operand = variables_.at(tree.variables[i]->operator_);
		tree.variables[i]->init = true;
	}

}

void MathParser::Parser::set_variables(std::vector<long double> var)
{
	size_t end = tree.variables.size() <= var.size() ? tree.variables.size() : var.size();
	for (size_t i = 0; i < end; i++)
	{
		tree.variables[i]->operand = var[i];
		tree.variables[i]->init = true;
	}
}

void MathParser::Parser::clear_variables()
{
	for (size_t i = 0; i < tree.variables.size(); i++)
	{
		tree.variables[i]->operand = 0;
		tree.variables[i]->init = false;
	}
}