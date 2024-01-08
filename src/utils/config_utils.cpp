/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */
#include "config_utils.hpp"
#include <fstream>
#include "stdac/exceptions.hpp"
#include "string_utils.hpp"
#include "parsers/numeric_parser.hpp"

namespace stdac
{

/*
 * config_item_name
 */
config_item_name::config_item_name(const std::string& value_name)
    : config_item_name("", value_name)
{}

config_item_name::config_item_name(const std::string& section_name, const std::string& value_name)
    : m_section_name(section_name),
      m_value_name(value_name)
{}

std::string config_item_name::full_name() const
{
    return m_section_name +
            (m_section_name.empty() ? "" : ".") +
            m_value_name;
}

/*
 * config_store
 */
void config_store::clear()
{
    m_data.clear();
}

dbvariant config_store::internal_get_value(const config_item_name& name, const dbvariant& default_value, const bool throw_exception) const
{
    auto section_it = m_data.find(to_key(name.section_name()));
    if (section_it != m_data.end())
    {
        auto value_it = section_it->second.find(to_key(name.value_name()));
        if (value_it != section_it->second.end())
            return value_it->second;
    }
    if (throw_exception)
        throw config_store_exception("Value not found {}", name);
    return default_value;
}

dbvariant config_store::get_value(const config_item_name& name) const
{
    return internal_get_value(name, dbvariant::null(), true);
}

dbvariant config_store::get_value_default(const config_item_name& name, const dbvariant& default_value) const
{
    return internal_get_value(name, default_value, false);
}

dbvariant config_store::get_value(const std::string& value_name) const
{
    return internal_get_value(config_item_name(value_name), dbvariant::null(), true);
}

dbvariant config_store::get_value_default(const std::string& value_name, const dbvariant& default_value) const
{
    return internal_get_value(config_item_name(value_name), default_value, false);
}

dbvariant config_store::get_value(const std::string& section_name, const std::string& value_name) const
{
    return internal_get_value(config_item_name(section_name, value_name), dbvariant::null(), true);
}

dbvariant config_store::get_value_default(const std::string& section_name, const std::string& value_name, const dbvariant& default_value) const
{
    return internal_get_value(config_item_name(section_name, value_name), default_value, false);
}


void config_store::set_value(const config_item_name& name, const dbvariant& value)
{
    auto section_it = m_data.find(to_key(name.section_name()));
    if (section_it == m_data.end())
        section_it = m_data.insert(data_t::value_type(to_key(name.section_name()), section_data_t())).first;
    section_it->second[to_key(name.value_name())] = value;
}

bool config_store::value_exists(const config_item_name& name)
{
    auto section_it = m_data.find(to_key(name.section_name()));
    if (section_it == m_data.end())
        return false;
    auto value_it = section_it->second.find(to_key(name.value_name()));
    return value_it != section_it->second.end();
}

std::string config_store::to_key(const std::string& name)
{
    return strutils::to_lower(name);
}


/*
 * config_store_exception
 */
config_store_exception::config_store_exception(const std::string& msg_fmt, const config_item_name& name)
    : stdac::exception(strutils::format(msg_fmt, name.full_name()))
{}


/*
 * config_reader
 */
config_reader::config_reader(config_store& store)
    : m_store(store),
      m_value_delimiter("="),
      m_line_comments{'#', ';'}
{}

void config_reader::read_stream(std::istream& src)
{
    std::string line;
    std::size_t line_num = 0;
    std::string section_name;
    while (std::getline(src, line))
    {
        line_num++;
        line = strutils::trim(line);
        strutils::ltrim_inplace(line);
        if (line.empty() || m_line_comments.find(line[0]) != m_line_comments.end())
            continue;
        if (line[0] == '[')
        {
            section_name = line.substr(1);
            section_name.pop_back();
            continue;
        }
        std::size_t pos = line.find(m_value_delimiter);
        if (pos != std::string::npos)
        {
            std::string key = strutils::rtrim(line.substr(0, pos));
            if (key.empty())
                throw stdac::exception(strutils::format("Parameter name is empty. Line: {}", line_num));
            config_item_name name(section_name, key);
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
        throw stdac::exception(strutils::format("Unable to open file: {}", filename));
    read_stream(src);
}

}
