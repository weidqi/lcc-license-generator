/*
 * command_line-parser.cpp
 *
 *  Created on: Oct 20, 2019
 *      Author: Gabriele Contini
 */

#include <stddef.h>
#include <stdlib.h>

#include <build_properties.h>

#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include <boost/filesystem.hpp>

#include "command_line-parser.hpp"

#include "../base_lib/base.h"
#include "../base_lib/crypto_helper.hpp"
#include "license.hpp"
#include "project.hpp"

namespace license {
namespace fs = boost::filesystem;
using namespace std;

struct OptionDef {
	string long_name;
	char short_name;
	bool has_value;
	bool required;
	bool has_default;
	string default_value;
	string help;
};

static string executable_name(const char *prog_name) {
	return fs::path(prog_name).filename().string();
}

static void printHelpHeader(const char *prog_name) {
	cout << endl;
	cout << executable_name(prog_name) << " Version " << PROJECT_VERSION << ". Usage:" << endl;
}

static void printBasicHelp(const char *prog_name) {
	printHelpHeader(prog_name);
	cout << executable_name(prog_name) << " [command] [options]" << endl;
	cout << " available commands: \"project initialize\", \"project list\", \"license issue\", \"license list\""
		 << endl;
	cout << " to see specific command options type: " << prog_name << " [command] --help" << endl << endl;
}

static void printGlobalOptions() {
	cout << "Global options:" << endl;
	cout << "  -v [ --verbose ]         Turn on verbose output" << endl;
}

static void printOptionLine(const OptionDef &opt) {
	cout << "  ";
	if (opt.short_name != '\0') {
		cout << "-" << opt.short_name << ", ";
	} else {
		cout << "    ";
	}
	cout << "--" << opt.long_name;
	if (opt.has_value) {
		cout << " arg";
	}
	if (opt.required) {
		cout << " (required)";
	}
	cout << "\n      " << opt.help << endl;
}

static void printCommandHelp(const char *argv0, const string &command_for_logging, const vector<OptionDef> &options,
							 bool include_global = true) {
	printHelpHeader(argv0);
	cout << argv0 << command_for_logging << " [options]" << endl;
	if (include_global) {
		printGlobalOptions();
	}
	cout << "Options:" << endl;
	for (const auto &opt : options) {
		printOptionLine(opt);
	}
}

struct ParsedOptions {
	map<string, string> values;
	bool help_requested = false;
};

static const OptionDef *findLongOption(const vector<OptionDef> &defs, const string &name) {
	for (const auto &def : defs) {
		if (def.long_name == name) {
			return &def;
		}
	}
	return nullptr;
}

static const OptionDef *findShortOption(const vector<OptionDef> &defs, char short_name) {
	for (const auto &def : defs) {
		if (def.short_name == short_name) {
			return &def;
		}
	}
	return nullptr;
}

static ParsedOptions parseOptions(const vector<string> &args, const vector<OptionDef> &defs) {
	ParsedOptions out;
	for (const auto &def : defs) {
		if (def.has_default) {
			out.values[def.long_name] = def.default_value;
		}
	}

	for (size_t i = 0; i < args.size(); ++i) {
		const string &arg = args[i];
		if (arg == "--help" || arg == "-h") {
			out.help_requested = true;
			continue;
		}

		const OptionDef *def = nullptr;
		string value;
		if (arg.rfind("--", 0) == 0) {
			const size_t eq = arg.find('=');
			const string name = arg.substr(2, eq == string::npos ? string::npos : eq - 2);
			def = findLongOption(defs, name);
			if (def == nullptr) {
				throw invalid_argument("Unknown option [" + arg + "]");
			}
			if (def->has_value) {
				if (eq != string::npos) {
					value = arg.substr(eq + 1);
				} else {
					if (i + 1 >= args.size() || args[i + 1].rfind("-", 0) == 0) {
						throw invalid_argument("Missing value for option [--" + def->long_name + "]");
					}
					value = args[++i];
				}
			} else {
				value = "1";
			}
		} else if (arg.size() >= 2 && arg[0] == '-') {
			if (arg.size() != 2) {
				throw invalid_argument("Unsupported compact option syntax [" + arg + "]");
			}
			def = findShortOption(defs, arg[1]);
			if (def == nullptr) {
				throw invalid_argument("Unknown option [" + arg + "]");
			}
			if (def->has_value) {
				if (i + 1 >= args.size() || args[i + 1].rfind("-", 0) == 0) {
					throw invalid_argument("Missing value for option [-" + string(1, def->short_name) + "]");
				}
				value = args[++i];
			} else {
				value = "1";
			}
		} else {
			throw invalid_argument("Parameter [" + arg + "] not recognized");
		}

		if (def != nullptr) {
			out.values[def->long_name] = value;
		}
	}

	for (const auto &def : defs) {
		if (def.required && out.values.find(def.long_name) == out.values.end()) {
			throw invalid_argument("Option [--" + def.long_name + "] is required");
		}
	}

	return out;
}

static int initializeProject(const vector<string> &subargs, const char **argv) {
	const vector<OptionDef> options = {
		{"project-name", 'n', true, true, false, "", "New project name (required)."},
		{PARAM_PRIMARY_KEY, '\0', true, false, false, "",
		 "Use externally generated primary key, public key must also be specified."},
		{"public-key", '\0', true, false, false, "",
		 "Use externally generated public key, private key must also be specified."},
		{"projects-folder", 'p', true, false, true, ".", "Path where all project configurations are stored."},
		{"templates", 't', true, false, true, ".", "Path to the templates folder."},
		{"help", '\0', false, false, false, "", "Print this help."},
	};

	ParsedOptions parsed = parseOptions(subargs, options);
	if (parsed.help_requested) {
		printCommandHelp(argv[0], " project init", options);
		return 0;
	}

	Project project(parsed.values["project-name"], parsed.values["projects-folder"], parsed.values["templates"]);
	project.initialize();
	return 0;
}

static int issueLicense(const vector<string> &subargs, const char **argv) {
	const vector<OptionDef> options = {
		{PARAM_BASE64, 'b', false, false, false, "", "Encode license as base64 for environment variables."},
		{PARAM_BEGIN_DATE, '\0', true, false, false, "",
		 "Specify validity start date. Format YYYYMMDD. Defaults to today."},
		{PARAM_EXPIRY_DATE, 'e', true, false, false, "",
		 "Specify expiry date. Format YYYYMMDD. If omitted the license does not expire."},
		{PARAM_CLIENT_SIGNATURE, 's', true, false, false, "",
		 "Hardware signature in format XXXX-XXXX-XXXX-XXXX."},
		{PARAM_LICENSE_OUTPUT, 'o', true, false, false, "", "License output file name."},
		{PARAM_FEATURE_NAMES, 'f', true, false, false, "", "Comma-separated list of features to enable."},
		{PARAM_PRIMARY_KEY, '\0', true, false, false, "", "Primary key location."},
		{PARAM_PROJECT_FOLDER, 'p', true, false, true, ".", "Project folder path."},
		{PARAM_VERSION_FROM, '\0', true, false, true, "0", "First software version this license applies to."},
		{PARAM_VERSION_TO, '\0', true, false, true, "0", "Last software version this license applies to."},
		{PARAM_EXTRA_DATA, 'x', true, false, false, "", "Extra payload to include in the license."},
		{"help", 'h', false, false, false, "", "Print this help."},
	};

	ParsedOptions parsed = parseOptions(subargs, options);
	if (parsed.help_requested) {
		printCommandHelp(argv[0], " license issue", options);
		return 0;
	}

	const bool base64 = parsed.values.find(PARAM_BASE64) != parsed.values.end();
	string license_name;
	const string *license_name_ptr = nullptr;
	const auto out_it = parsed.values.find(PARAM_LICENSE_OUTPUT);
	if (out_it != parsed.values.end() && !out_it->second.empty()) {
		license_name = out_it->second;
		license_name_ptr = &license_name;
	}

	License license(license_name_ptr, parsed.values[PARAM_PROJECT_FOLDER], base64);
	for (const auto &it : parsed.values) {
		if (it.first == "help" || it.first == PARAM_BASE64) {
			continue;
		}
		license.add_parameter(it.first, it.second);
	}

	try {
		license.write_license();
		cout << "License written " << endl;
	} catch (exception &ex) {
		cerr << "License writing error: " << ex.what() << endl;
	}
	return 0;
}

static int testSign(const vector<string> &subargs, const char **argv) {
	const vector<OptionDef> options = {
		{"data", 'd', true, true, false, "", "Data to be signed."},
		{PARAM_PRIMARY_KEY, 'p', true, true, false, "", "Primary key location."},
		{"output", 'o', true, true, false, "", "File where to write output. Use 'cout' for stdout."},
		{"help", 'h', false, false, false, "", "Print this help."},
	};
	ParsedOptions parsed = parseOptions(subargs, options);
	if (parsed.help_requested) {
		printCommandHelp(argv[0], " test sign", options);
		return 0;
	}

	unique_ptr<CryptoHelper> crypto(CryptoHelper::getInstance());
	crypto->loadPrivateKey_file(parsed.values[PARAM_PRIMARY_KEY]);
	string signedData(crypto->signString(parsed.values["data"]));
	const string &outputFile = parsed.values["output"];
	if (outputFile != "cout") {
		ofstream ofile(outputFile, ios::trunc);
		if (!ofile.is_open()) {
			throw logic_error("can't create [" + outputFile + "]");
		}
		ofile << signedData;
	} else {
		cout << signedData << endl;
	}
	return 0;
}

int CommandLineParser::parseCommandLine(int argc, const char **argv) {
	if (argc <= 1) {
		printBasicHelp(argv[0]);
		return 1;
	}

	vector<string> args;
	args.reserve(static_cast<size_t>(argc > 1 ? argc - 1 : 0));
	for (int i = 1; i < argc; ++i) {
		const string current(argv[i]);
		if (current == "-v" || current == "--verbose") {
			continue;
		}
		args.push_back(current);
	}

	if (args.size() < 2) {
		printBasicHelp(argv[0]);
		return 1;
	}

	const string &command = args[0];
	const string &subcommand = args[1];
	const vector<string> subargs(args.begin() + 2, args.end());

	try {
		if (command == "project") {
			if (subcommand.rfind("init", 0) == 0) {
				return initializeProject(subargs, argv);
			}
			if (subcommand == "list") {
				const vector<OptionDef> options = {
					{"projects-folder", 'p', true, false, false, "", "Path where project configurations are stored."},
					{"help", '\0', false, false, false, "", "Print this help."},
				};
				ParsedOptions parsed = parseOptions(subargs, options);
				if (parsed.help_requested) {
					printCommandHelp(argv[0], " project list", options);
				}
				return 0;
			}
			cerr << endl << "command " << command << " " << subcommand << " not recognized.";
			printBasicHelp(argv[0]);
			return 1;
		}
		if (command == "license") {
			if (subcommand == "issue") {
				return issueLicense(subargs, argv);
			}
			printBasicHelp(argv[0]);
			return 1;
		}
		if (command == "test") {
			if (subcommand == "sign") {
				return testSign(subargs, argv);
			}
			return 1;
		}
		printBasicHelp(argv[0]);
		return 1;
	} catch (const invalid_argument &e) {
		printBasicHelp(argv[0]);
		cout << endl << "Parameter error: " << e.what() << endl;
		return 1;
	}
}

} /* namespace license */
