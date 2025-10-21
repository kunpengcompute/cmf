// SPDX-License-Identifier: GPL-2.0

/**
 * Copyright (C) 2025 Huawei Technologies Co., Ltd.
 * 
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 * 
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 * 
 * You should have received a copy of the GNU General Public License along
 * with this program; if not, see <https://www.gnu.org/licenses/>.
 */

#include <iostream>
#include <unordered_map>
#include "cmanuapi.h"

#include <boost/program_options.hpp>

namespace po = boost::program_options;

static hw_info_ioctl_args_t hw_info;

struct Configuration
{
    struct Common
    {
        int cpu = -1;
        enum class Mode
        {
            unspecified,
            l2_restrict
        } mode = Mode::unspecified;

    } common;

    struct l2Restrict
    {
        unsigned long dmask = 0;
        unsigned long imask = 0;
    } l2_restrict;

};

std::ostream& operator<<(std::ostream& stream, Configuration::Common::Mode m)
{
    switch (m) {
    case Configuration::Common::Mode::unspecified:
        stream << "SoC configuration features";
        break;
    case Configuration::Common::Mode::l2_restrict:
        stream << "L2 restrict";
        break;
    default:
        assert(0);
    }

    return stream;
}

void validate(boost::any& v,
    std::vector<std::string> const& values,
    Configuration::Common::Mode*,
    int)
{
    using namespace boost::program_options;

    validators::check_first_occurrence(v);

    const std::string& s = validators::get_single_string(values);

    Configuration::Common::Mode result = Configuration::Common::Mode::unspecified;
    if (s == "l2-restrict") {
        result = Configuration::Common::Mode::l2_restrict;
    } else {
        throw validation_error(validation_error::invalid_option_value);
    }

    v = boost::any(Configuration::Common::Mode(result));
}

bool parse_hex_input(std::string str, unsigned long *val)
{
    size_t pos;
    *val = std::stoul(str, &pos, 16);
    if (pos != str.length()) return false;

    return true;
}

void print_generic_error_msg(Configuration::Common::Mode mode)
{
    std::cerr << "Mode " << mode << ": operation failed with error - \'" <<
                strerror(errno) << "\'"<< std::endl;
}

void validate_cpu(po::variables_map parsedOptions, Configuration conf)
{
    int min_cpu_id = -1;

    if (parsedOptions.count("cpu")) {
        min_cpu_id = 0;
    } else if (conf.common.mode == Configuration::Common::Mode::l2_restrict &&
        !parsedOptions.count("reset") && !parsedOptions.count("d-mask") && !parsedOptions.count("i-mask")) {
        std::cerr << "Error: the option \'--cpu,-c\' is required for \'" <<
            conf.common.mode << " get config\' mode, but missing" << std::endl;
        exit(1);
    }
    if (conf.common.cpu < min_cpu_id || conf.common.cpu >= sysconf(_SC_NPROCESSORS_CONF)) {
        std::cerr << "Error: cpu ID "<< conf.common.cpu << " is out of boundaries" << std::endl;
        exit(1);
    }
}

ssize_t handle_features_reset(Configuration conf)
{
    ssize_t ret = -1;

    switch (conf.common.mode) {
    case Configuration::Common::Mode::l2_restrict:
        ret = cman_uapi_reset_l2_partition(conf.common.cpu);
        break;
    default:
        ret = 1;
    }

    return ret;
}

std::tuple<ssize_t, unsigned long, unsigned long, std::string>
l2_restrict_mode_exec(po::variables_map parsedOptions, Configuration conf, std::string l2_dmask, std::string l2_imask)
{
    ssize_t ret = -1;
    std::string op;
    unsigned long dmask = 0, imask = 0;

    if (parsedOptions.count("d-mask") ^ parsedOptions.count("i-mask")) {
        std::cerr << "Error: Data mask (--d-mask) and Instruction mask (--i-mask) should either "
                     "be specified together or both be unspecified" << std::endl;
        exit(1);
    } else if (parsedOptions.count("d-mask") && parsedOptions.count("i-mask")) {
        if (!parse_hex_input(l2_dmask, &conf.l2_restrict.dmask)) {
            std::cerr << "Error: --d-mask contains non-hexadecimal characters" << std::endl;
            exit(1);
        }
        if (!parse_hex_input(l2_imask, &conf.l2_restrict.imask)) {
            std::cerr << "Error: --i-mask contains non-hexadecimal characters" << std::endl;
            exit(1);
        }
        ret = cman_uapi_l2_partition_set(conf.common.cpu, conf.l2_restrict.dmask, conf.l2_restrict.imask);
        op = "set";
    } else {
        ret = cman_uapi_l2_partition_get(conf.common.cpu, &dmask, &imask);
        op = "get";
    }

    return std::make_tuple(ret, dmask, imask, op);
}

int main(int argc, char* argv[])
{
    Configuration conf;
    std::string l2_dmask, l2_imask;
    ssize_t ret = -1;
    char str[300];

    ret = cman_uapi_init();
    if (ret < 0) {
        std::cout << "cman_uapi_init() returned: " << ret <<
                    " errno: " << strerror(errno) << std::endl;
        exit(1);
    }
    hw_info = cman_uapi_hw_info();

    po::options_description commonOptions("Common options");

    commonOptions.add_options()
        ("help,h", "Print this help")
        ("cpu,c", po::value<int>(&conf.common.cpu), "CPU to configure. This is a required option,"
            " when \'--mode,-m\' is one of SoC configuration features and \'--reset\' is not specified.")
        ("mode,m", po::value<Configuration::Common::Mode>(&conf.common.mode), "benchmark (=feature) mode"
            "\nSoC configuration features:"
            "\n    l2-restrict \tL2 instruction-data partitioning feature. Limits effective L2 cache size for instructions and/or data accesses.")
        ("reset", "Resets SoC configuration feature specified by \'--mode,-m\' for CPU specified by \'--cpu,-c\' . "
            "\nIf \'--cpu,-c\' is not specified - resets SoC configuration feature for the entire server."
            "\nIf \'--mode,-m\' is not specified - resets all SoC configuration features for the specified CPU."
            "\nIf both \'--cpu,-c\' and \'--mode,-m\' are not specified - resets all SoC configuration features for the entire server.")
    ;

    po::options_description l2RestrictOptions("L2 restrict options");

    sprintf(str,
            "Data mask to be set for L2 cache restriction (in hex: e.g. 0xFF). "
            "Each bit setting means effective L2 data cache size reduction by %d kilobytes."
            "\n    \tLimits: 0x0 - 0x%X",
            hw_info.l2_segment_size / 1024,
            (1 << (hw_info.l2_capacity / hw_info.l2_segment_size)) - 1);
    l2RestrictOptions.add_options()
        ("d-mask", po::value<std::string>(&l2_dmask), str)
    ;
    sprintf(str,
            "Instruction mask to be set for L2 cache restriction (in hex: e.g. 0xFF). "
            "Each bit setting means effective L2 instruction cache size reduction by %d kilobytes."
            "\n    \tLimits: 0x0 - 0x%X",
            hw_info.l2_segment_size / 1024,
            (1 << (hw_info.l2_capacity / hw_info.l2_segment_size)) - 1);
    l2RestrictOptions.add_options()
        ("i-mask", po::value<std::string>(&l2_imask), str)
    ;

    po::options_description options;

    options.add(commonOptions).add(l2RestrictOptions);

    po::variables_map parsedOptions;
    po::store(po::parse_command_line(argc, argv, options), parsedOptions);
    if (parsedOptions.count("help")) {
        std::cerr << "Usage: ./devcman [-h] [-m <mode>] [-c <CPUs>] [--reset] [feature options]" << std::endl;
        std::cerr << commonOptions;
        std::cerr << "Note:\na)command-line options unrelated to the specified <feature> are ignored.\n" << std::endl;
        std::cerr << l2RestrictOptions;
        std::cerr << "Note:\na) \'--d-mask\' & \'--i-mask\' should be specified together. Specifying only one will result in error. "
            "If none of these options are specified, then the tool will operate in `get L2 restrict config` mode.\n"
            "b) If \'--cpu,-c\' is not specified, then L2 restrict configuration will be applied for the entire server.\n"
            "c) \'--cpu,-c\' should be specified in `get L2 restrict config` mode.\n"
            "d) It is not allowed to mask entire L2 cache, at least 2 bits in mask should be unset.\n" << std::endl;
        exit(0);
    }
    po::notify(parsedOptions);

    validate_cpu(parsedOptions, conf);

    if (parsedOptions.count("reset")) {
        ret = handle_features_reset(conf);
        if (ret < 0) {
            std::cerr << "Mode " << conf.common.mode << " reset: operation failed with error - \'" <<
                strerror(errno) << "\'"<< std::endl;
        } else if (ret > 0) {
            std::cerr << "Reset operation is not supported for the specified \'--mode,-m\'." << std::endl;
        } else {
            std::cout << "Mode " << conf.common.mode << " reset: success!" << std::endl;
        }

        return 0;
    }

    switch (conf.common.mode) {
    case Configuration::Common::Mode::l2_restrict:
        {
        auto tup = l2_restrict_mode_exec(parsedOptions, conf, l2_dmask, l2_imask);
        if (std::get<0>(tup) < 0) {
            print_generic_error_msg(conf.common.mode);
        } else {
            if (std::get<3>(tup) == "set") {
                std::cout << "Mode " << conf.common.mode << " " << std::get<3>(tup) <<
                             ": success!" << std::endl;
            } else {
                std::cout << "Mode " << conf.common.mode << " " << std::get<3>(tup) <<
                             ": success! CPU: " << conf.common.cpu << "; D-mask: 0x" << std::hex <<
                             std::get<1>(tup) << ", I-mask: 0x" << std::get<2>(tup) << std::dec <<
                             std::endl;
            }
        }
        }
        break;
    default:
        std::cerr << "Error: the option \'--mode,-m\' is required but missing" << std::endl;
    }

    return 0;
}
