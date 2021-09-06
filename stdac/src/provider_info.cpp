#include "provider_info.h"
#include "utils/locale_utils.h"

namespace stdac
{

provider_info::provider_info(const std::wstring& name)
{
    m_name = utf16cvt().to_utf8(name);
}

provider_info::provider_info(const std::string& name)
    : m_name(name)
{
}

}
