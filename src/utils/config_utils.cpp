/*
 ST DAC for C++
 (c) 2023 Serguei Tarassov <serge@arbinada.com>
 */
#include "config_utils.hpp"
#include <fstream>
#include <fmt/format.h>
#include "stdac/exceptions.hpp"
#include "string_utils.hpp"
#include "numeric_parser.hpp"

namespace stdac
{

config_reader::config_reader(config_store& store)
    : m_store(store),
      m_value_delimiter("="),
      m_line_comments{'#', ';'}
{}

void config_reader::read_stream(std::istream& src)
{
    std::string line;
    std::size_t line_num = 0;
    while (std::getline(src, line))
    {
        line_num++;
        line = strutils::trim(line);
        if (line.empty() || m_line_comments.find(line[0]) != m_line_comments.end())
            continue;
        std::size_t pos = line.find(m_value_delimiter);
        if (pos != std::string::npos)
        {
            std::string name = strutils::rtrim(line.substr(0, pos));
            if (name.empty())
                throw stdac::exception(fmt::format("Parameter name is empty. Line: {}", line_num));
            std::string s = strutils::ltrim(line.substr(pos + 1));
            if (s.size() > 0)
            {
                if (strutils::equal_ci(s, "true"))
                    m_store.set_value(name, true);
                else if (strutils::equal_ci(s, "false"))
                    m_store.set_value(name, false);
                else
                {
                    parsers::numeric_parser np;
                    np.sign_allowed(true);
                    np.read_string(s);
                    using nt = parsers::numeric_parser::numeric_type;
                    switch (np.type())
                    {
                    case nt::nt_decimal:
                    case nt::nt_float:
                        m_store.set_value(name, std::stod(np.value()));
                        break;
                    case nt::nt_integer:
                    {
                        int64_t val = std::stoll(np.value());
                        if (val < std::numeric_limits<int>::min() || val > std::numeric_limits<int>::max())
                            m_store.set_value(name, val);
                        else
                            m_store.set_value(name, static_cast<int>(val));
                        break;
                    }
                    default:
                        m_store.set_value(name, s);
                    }
                }
            }
            if (!m_store.value_exists(name))
                m_store.set_value(name, s);
        }
    }
}

void config_reader::read_file(const std::string& filename)
{
    std::ifstream src(filename);
    if (!src.is_open())
        throw stdac::exception(fmt::format("Unable to open file: {}", filename));
    read_stream(src);
}

}
