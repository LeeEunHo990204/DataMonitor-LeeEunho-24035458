#include "DataMonitorModel.h"

DataMonitorModel::DataMonitorModel(const std::string& filePath)
    : m_filePath(filePath), m_repo(filePath)
{
    UpdateTimestamp();
}

bool DataMonitorModel::Refresh()
{
    bool ok = m_repo.load();
    UpdateTimestamp();
    return ok;
}

bool DataMonitorModel::HasChanged() const
{
    namespace fs = std::filesystem;
    if (!fs::exists(m_filePath)) return false;
    return fs::last_write_time(m_filePath) != m_lastModified;
}

const JsonValue& DataMonitorModel::GetData() const
{
    return m_repo.readAll();
}

int DataMonitorModel::GetCount() const
{
    return static_cast<int>(m_repo.count());
}

std::string DataMonitorModel::GetFilePath() const
{
    return m_filePath;
}

void DataMonitorModel::UpdateTimestamp()
{
    namespace fs = std::filesystem;
    if (fs::exists(m_filePath))
        m_lastModified = fs::last_write_time(m_filePath);
}
