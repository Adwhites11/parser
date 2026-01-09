#include "ASTTree.h"
#include <iostream>
#include <csetjmp>


bool MathParser::ASTTree::is_function(std::string f)
{
		for (size_t i = 0; i < f.size(); i++)
		f[i] = tolower(f[i]);
	if (f == "cosd")
	{
		cur->func_type = Functions::COSD;
		cur->type = Tokens::UNAR_FUNC;
	}
	else if (f == "cosr")
	{
		cur->func_type = Functions::COSR;
		cur->type = Tokens::UNAR_FUNC;
	}
	else if (f == "sind")
	{
		cur->func_type = Functions::SIND;
		cur->type = Tokens::UNAR_FUNC;
	}
	else if (f == "sinr")
	{
		cur->func_type = Functions::SINR;
		cur->type = Tokens::UNAR_FUNC;
	}
	else if (f == "tgd")
	{
		cur->func_type = Functions::TGD;
		cur->type = Tokens::UNAR_FUNC;
	}
	else if (f == "tgr")
	{
		cur->func_type = Functions::TGR;
		cur->type = Tokens::UNAR_FUNC;
	}
	else if (f == "ctgd")
	{
		cur->func_type = Functions::CTGD;
		cur->type = Tokens::UNAR_FUNC;
	}
	else if (f == "ctgr")
	{
		cur->func_type = Functions::CTGR;
		cur->type = Tokens::UNAR_FUNC;
	}
	else if (f == "log2")
	{
		cur->func_type = Functions::LOG2;
		cur->type = Tokens::UNAR_FUNC;
	}
	else if (f == "log10")
	{
		cur->func_type = Functions::LOG10;
		cur->type = Tokens::UNAR_FUNC;
	}
	else if (f == "sqrt")
	{
		cur->func_type = Functions::SQRT;
		cur->type = Tokens::UNAR_FUNC;
	}
	else
		return false;

	cur->left_child = new ParserNode();
	cur->left_child->parent = cur;
	cur = cur->left_child;
	cur->lr = -1;

	//std::cout << f << " inserted into a current leaf and go to left child" << std::endl;
	return true;
}

bool MathParser::ASTTree::operand_threatment()
{
	if (isalpha(*ptr))
	{
		std::string func;
		std::string::iterator it = ptr;
		while (isalnum(*it))
		{
			func += *it;
			it++;
		}
		bool res = is_function(func);

		if (res)
		{
			ptr = it;
			is_last_operator = false;
			if (ptr == expr.end()) return false;
			return true;
		}

		cur->type = Tokens::VARIABLE;
		cur->operator_ = *ptr;
		//std::cout << cur->operator_ << " inserted into a current leaf and returned to parent" << std::endl;
		cur->init = false;

		variables.push_back(new ParserNode());
		variables[variables.size() - 1] = cur;

		if (cur->parent != nullptr)
			cur = cur->parent;
		else
		{
			ParserNode* temp = new ParserNode();
			temp->left_child = cur;
			cur->lr = -1;
			cur->parent = temp;
			cur = temp;
			if (temp->parent == nullptr)
				root = temp;
		}
		is_last_operator = false;
		ptr++;
		if (ptr == expr.end()) return false;
	}
	else
	{
		while (isdigit(*ptr) || *ptr == '.')
		{
			digit.append(1, *ptr++);
			if (ptr == expr.end()) break;
		}

		cur->type = Tokens::OPERAND;
		cur->operand = static_cast<long double>(
			atof((digit).c_str()));
		cur->init = true;

		//std::cout << cur->operand << " inserted into a current leaf and returned to parent" << std::endl;

		std::string().swap(digit);

		if (cur->parent != nullptr)
			cur = cur->parent;
		else
		{
			ParserNode* temp = new ParserNode();
			temp->left_child = cur;
			cur->lr = -1;
			cur->parent = temp;
			cur = temp;
			if (temp->parent == nullptr)
				root = temp;
		}
		
		is_last_operator = false;
		if (ptr == expr.end()) return false;
	}

	return true;
}


bool  MathParser::ASTTree::operator_threatment()
{
	//std::cout << "operator threatment\n";
	if (cur->type == Tokens::NUL)
	{
		//std::cout << *ptr << " inserted into a current leaf and go to right child" << std::endl;
		cur->type = Tokens::OPERATOR;
		cur->operator_ = *ptr;
		cur->right_child = new ParserNode();
		cur->right_child->parent = cur;
		cur = cur->right_child;
		cur->lr = 1;
	}
	else
	{
		
		if ((((last_operator == '+' || last_operator == '-' || last_operator == '*'
			|| last_operator == '/' || last_operator == '^' || last_operator == '%') &&
			(*ptr == '-' || *ptr == '+')) ||
			((last_operator == '*' || last_operator == '/' || last_operator == '%') &&
			(*ptr == '*' || *ptr == '/' || *ptr == '%')) ||
				((last_operator == '^') &&
			(*ptr == '*' || *ptr == '/' || *ptr == '%'))) || cur->type == Tokens::UNAR_FUNC)
		{

			if (cur->parent != nullptr && cur->parent->type == Tokens::NUL)
			{
				//std::cout << *ptr << " inserted into a top leaf and go to right child" << std::endl;
				cur = cur->parent;

				if (cur->parent == nullptr)
					root = cur;

				cur->right_child = new ParserNode();
				cur->right_child->parent = cur;

				cur->type = Tokens::OPERATOR;
				cur->operator_ = *ptr;

				cur = cur->right_child;
				cur->lr = 1;
			}
			else
			{
				//std::cout << *ptr << " pushed into a top leaf and go to right child of pushed" << std::endl;
				ParserNode* temp = new ParserNode();
				if (cur->parent != nullptr)
				{
					temp->parent = cur->parent;
					cur->parent->right_child = temp;
					temp->lr = 1;
				}
				temp->left_child = cur;
				cur->lr = -1;
				cur->parent = temp;
				temp->right_child = new ParserNode();
				temp->right_child->parent = temp;
				cur = temp->right_child;
				cur->lr = 1;

				temp->type = Tokens::OPERATOR;
				temp->operator_ = *ptr;

				//std::cout << "i insert new node to top\n";
				if (temp->parent == nullptr)
					root = temp;
			}
			
		}
		else
		{
			//std::cout << *ptr << " pushed into a down leaf and go to right child of pushed" << std::endl;
			ParserNode* temp = new ParserNode();
			temp->left_child = cur->right_child;
			//cur->right_child->lr = -1;
			temp->parent = cur;
			cur->right_child = temp;
			temp->lr = 1;
			temp->right_child = new ParserNode();
			temp->right_child->parent = temp;
			cur = temp->right_child;
			cur->lr = 1;

			//std::cout << "i insert new node to rigth down\n";

			temp->type = Tokens::OPERATOR;
			temp->operator_ = *ptr;
		}
	}
	last_operator = *ptr;
	is_last_operator = true;

	ptr++;
	if (ptr == expr.end()) return false;

	return true;
}

bool MathParser::ASTTree::left_bracket_threatment()
{
	cur->left_child = new ParserNode();
	cur->left_child->type = Tokens::NUL;
	cur->left_child->parent = cur;
	cur->left_child->lr = -1;
	cur->left_child->right_child = nullptr;
	cur->left_child->left_child = nullptr;
	cur = cur->left_child;

	last_operator = '(';
	is_last_operator = true;
//	std::cout << "( operator, goto left child\n";

	ptr++;
	if (ptr == expr.end()) return false;
	return true;
}
bool MathParser::ASTTree::right_bracket_threatment()
{
	if (cur->type != Tokens::NUL)
	{
		//std::cout << ") threatment\n";
		if (cur->parent == nullptr)
		{
			ParserNode* temp = new ParserNode();
			temp->left_child = cur;
			cur->parent = temp;
			cur->lr = -1;
			cur = temp;
			if (temp->parent == nullptr)
				root = temp;
		}
		else
			cur = cur->parent;
		//std::cout << ") operator, goto parent\n";
		last_operator = ')';
		is_last_operator = false;
	}
	else
	{
		if (cur->parent == nullptr)
		{
			//std::cout << ") operator, stand by\n";
			last_operator = ')';
			is_last_operator = false;
		}
		else
		{
			ParserNode* temp = cur;
			if (cur->lr == 1)
			{
				//std::cout << ") operator, null leaf deleted, and his left child chained with parent (to right child)\n";
				cur->parent->right_child = cur->left_child;
				cur->left_child->lr = 1;
				cur->left_child->parent = cur->parent;
			}
			else if (cur->lr == -1)
			{
				//std::cout << ") operator, null leaf deleted, and his left child chained with parent (to left child)\n";
				cur->parent->left_child = cur->left_child;
				cur->left_child->lr = -1;
				cur->left_child->parent = cur->parent;
			}
			cur = cur->parent;
			delete temp;
		}

	}

	ptr++;
	if (ptr == expr.end()) return false;
	return true;
}

void MathParser::ASTTree::construct_tree(const std::string& e)
{
	expr = e;
	is_last_operator = true;

	std::vector<ParserNode*>().swap(variables);

	destroy_tree();
	// тут надо удалить старое дерево (обычное удаление бинарного)

	root = new ParserNode();
	root->type = Tokens::NUL;
	root->parent = nullptr;
	root->right_child = nullptr;
	root->left_child = nullptr;
	root->negative = false;

	cur = root;

	// считаем, равное ли количество скобок в уравнении
	uint16_t left_brackets_counter = 0, right_brackets_counter = 0;
	ptr = expr.begin();
	for (ptr; ptr != expr.end(); ++ptr)
		if (*ptr == '(') left_brackets_counter++;
	ptr = expr.begin();
	for (ptr; ptr != expr.end(); ++ptr)
		if (*ptr == ')') right_brackets_counter++;
	if (left_brackets_counter != right_brackets_counter) throw Except_UnnecessaryBrackets();


	ptr = expr.begin();


	ptr = expr.begin();

	while (true)
	{
		if (*ptr == ' ') { ptr++; continue; }
		if (*ptr == '-' && is_last_operator)
		{
			cur->negative = true;
			ptr++;
			if (ptr == expr.end()) break;
		}
		else if (*ptr == '(')
		{
			if (!left_bracket_threatment()) break;
			
		}
		else if (*ptr == ')')
		{
			if (!right_bracket_threatment()) break;
		}
		else if ((*ptr == '*' || *ptr == '+' || *ptr == '-' || *ptr == '/' || *ptr == '^' || *ptr == '%') && !is_last_operator)
		{
			if (!operator_threatment()) break;
		}
		else if ((*ptr == '*' || *ptr == '+' || *ptr == '-' || *ptr == '/' || *ptr == '^' || *ptr == '%') && is_last_operator)
		{
			throw Except_ExpressionError();
		}
		else
		{
			if (!is_last_operator) throw Except_ExpressionError();
			if (!operand_threatment()) break;
		}

		if (*ptr == '\0') break;

		//std::cin.get();
	}
	//show_tree();
}


void MathParser::ASTTree::destroy_tree()
{
	destroy_tree(root);
}

void MathParser::ASTTree::destroy_tree(ParserNode* leaf)
{
	/* если узел дерева существует, функция вызовет сама
	   себя, сначала для левого потомка, потом для
	   правого. Если потомков нет - она удалит узел,
	   полученный в качестве параментра функции	*/
	if (leaf != nullptr)
	{
		destroy_tree(leaf->left_child);
		destroy_tree(leaf->right_child);
		delete leaf;
	}
}


void MathParser::ASTTree::show_tree()
{
	walk_tree(root, 0);
	print_tree(root, 0);
}

void MathParser::ASTTree::walk_tree(ParserNode* n, int level)
{
	std::cout << level << ", size = " << tree_view.size() << std::endl;
	if (tree_view.size() < level + 1)
		tree_view.push_back(std::vector<std::string>());
	if (n != nullptr)
	{
		walk_tree(n->left_child, level + 1);
		walk_tree(n->right_child, level + 1);
	}
}

void MathParser::ASTTree::print_tree(ParserNode* n, int level)
{
	if (n != nullptr)
	{
		print_tree(n->left_child, level + 1);
		for (int i = 0; i < level; i++) std::cout << "   ";
		if (n->negative) std::cout << "-";
		if (n->type == Tokens::OPERATOR || n->type == Tokens::VARIABLE)
		{
			char buf[2];
			memset(buf, 0, 0);
			buf[0] = n->operator_;
			tree_view[level].push_back(buf);
			std::cout << n->operator_ << std::endl;
		}
		else if (n->type == Tokens::OPERAND)
		{
			char buf[100];
			memset(buf, 0, 100);
			_itoa_s(n->operand, buf, 10);
			tree_view[level].push_back(buf);
			std::cout << n->operand << std::endl;
		}
		else if (n->type == Tokens::UNAR_FUNC)
		{
			switch (n->func_type)
			{
			case Functions::COSD:
				std::cout << "cosd" << std::endl;
				break;
			case Functions::COSR:
				std::cout << "cosr" << std::endl;
				break;
			case Functions::CTGD:
				std::cout << "ctgd" << std::endl;
				break;
			case Functions::CTGR:
				std::cout << "ctgr" << std::endl;
				break;
			case Functions::LOG10:
				std::cout << "log10" << std::endl;
				break;
			case Functions::LOG2:
				std::cout << "log2" << std::endl;
				break;
			case Functions::SIND:
				std::cout << "sind" << std::endl;
				break;
			case Functions::SINR:
				std::cout << "sinr" << std::endl;
				break;
			case Functions::SQRT:
				std::cout << "sqrt" << std::endl;
				break;
			case Functions::TGD:
				std::cout << "tgd" << std::endl;
				break;
			case Functions::TGR:
				std::cout << "tgr" << std::endl;
				break;
			default:
				break;
			}
		}

		print_tree(n->right_child, level + 1);
	}
}