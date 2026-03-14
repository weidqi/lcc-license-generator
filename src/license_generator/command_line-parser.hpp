/*
 * command_line-parser.hpp
 *
 *  Created on: Oct 20, 2019
 *      Author: Gabriele Contini
 */

#ifndef SRC_TOOLS_LICENSE_GENERATOR_COMMAND_LINE_PARSER_HPP_
#define SRC_TOOLS_LICENSE_GENERATOR_COMMAND_LINE_PARSER_HPP_

namespace license {

class CommandLineParser {
public:
	/**
	 * Parse the `lcc` command line.
	 * Available commands:
	 * - project initialize
	 * - project list
	 * - license issue
	 * - test sign
	 */
	static int parseCommandLine(int argc, const char **argv);
};

} /* namespace license */

#endif /* SRC_TOOLS_LICENSE_GENERATOR_COMMAND_LINE_PARSER_HPP_ */
