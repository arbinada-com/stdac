#include "stdac/dataset.hpp"

namespace stdac
{

/*
 * dbcolumn
 */

dbcolumn::dbcolumn(const std::string& name)
    : m_name(name)
{}

const std::string& dbcolumn::name() const
{
    return m_name;
}

/*
 * dbfield
 */
dbfield::dbfield(dbcolumn_sptr_t col)
    : m_col(col)
{}

dbfield::dbfield(dbcolumn_sptr_t col, const dbvariant& val)
    : m_col(col),
      m_value(val)
{}

dbfield::dbfield(dbcolumn_sptr_t col, dbvariant&& val)
    : m_col(col),
      m_value(std::move(val))
{}

const dbcolumn& dbfield::column() const
{
    return *m_col;
}

const dbvariant& dbfield::value() const
{
    return m_value;
}

void dbfield::value(const dbvariant& new_value)
{
    m_value = new_value;
}

void dbfield::value(dbvariant&& new_value)
{
    m_value = std::move(new_value);
}


}
