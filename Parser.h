//#include "AVTTree.h"
#include "ASTTree.h"
#include <exception>


namespace MathParser
{
	class Except_NotInitVariable : std::exception
	{
	private:
		char v;
	public:
		Except_NotInitVariable(char var) { v = var; }
		char get_var() { return v; }
	};

	/*
	*  exression input rules:
	*  1: parser support *+-/%^ tokens
	*  2: parser support multiple bracers type ()
	*  3: parser support math functions:
	*		sqrt
	*		log2
	*		log10
	*		cosd (cos, arg - degrees)
	*		cosr (cos, arg - radians)
	* 		sind (sin, arg - degrees)
	*		sinr (sin, arg - radians)
	* 		tgd  (tg, arg - degrees)
	*		tgr  (tg, arg - radians)
	* 	    ctgd (ctg, arg - degrees)
	*		ctgr (ctg, arg - radians)
	*  4: argument of function write in bracers
	*  5: bracers with one operand - don't type '-' token per bracer
	* 
	*/
	class Parser
	{
	private:
		ASTTree tree;

		long double get_node_result(ParserNode* leaf);

	public:
		void construct_tree(std::string expr);
		bool en_variables() { return tree.variables.size() == 0 ? 0 : 1; }
		void enter_variables();
		void set_variables(std::vector<long double> var);
		void clear_variables();
		long double get_solution();

	};
}

