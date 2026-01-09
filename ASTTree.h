#pragma once
#include <cstdlib>
#include <cctype>
#include <string>
#include <vector>
#include <exception>

namespace MathParser
{

	enum class Tokens { NUL = 0, OPERATOR = 1, OPERAND = 2, VARIABLE = 4, UNAR_FUNC = 8, BINAR_FUNC = 16 };
	enum class Functions {
		NUL = 0, COSD = 1, SIND = 2, TGD = 4, CTGD = 8, LOG2 = 16, LOG10 = 32,
		SQRT = 64, COSR = 128, SINR = 256, TGR = 512, CTGR = 1024
	};

	class Except_UnnecessaryBrackets : std::exception
	{
	private:
		char* v;
	public:
		Except_UnnecessaryBrackets() { v = const_cast<char*>("get out unnecessary brackets\0"); }
		char* get_var() { return v; }
	};

	class Except_ExpressionError : std::exception
	{
	public:
		Except_ExpressionError() {  }
	};

	class ParserNode
	{
	public:
		Tokens type;
		Functions func_type;
		char operator_;
		long double operand;
		ParserNode* left_child;
		ParserNode* right_child;
		ParserNode* parent;
		bool negative;
		bool init;
		int_fast8_t lr; // -1 - left child, 1 - right child, 0 - NI

	public:
		ParserNode()
		{
			type = Tokens::NUL;
			func_type = Functions::NUL;
			operator_ = 0;
			operand = 0;
			left_child = nullptr;
			right_child = nullptr;
			parent = nullptr;
			negative = false;
			init = false;
			lr = 0;
		}
	};

	class ASTTree
	{
	private:
		std::string expr;
		std::string::iterator ptr;
		std::string digit;
		ParserNode* cur;
		char last_operator;
		bool is_last_operator;


		void destroy_tree(ParserNode* leaf);

		bool is_function(std::string f);
		bool operand_threatment();
		bool operator_threatment();
		bool left_bracket_threatment();
		bool right_bracket_threatment();
		
		void print_tree(ParserNode* n, int level);
		void walk_tree(ParserNode* n, int level);

		std::vector<std::vector<std::string>> tree_view;
	public:
		std::vector<ParserNode*> variables;

		ParserNode* root;
		ASTTree() : root(nullptr), expr(""), digit(""), cur(nullptr),
			last_operator(0), is_last_operator(false) {}
		void construct_tree(const std::string& e);
		void destroy_tree();

		void show_tree();

		
	};

}
