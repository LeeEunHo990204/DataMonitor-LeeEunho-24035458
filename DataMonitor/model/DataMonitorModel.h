#pragma once
#include <string>
#include <filesystem>
#include "DataPersistence.h"   // DataPersistence/DataPersistence 가 include path 에 있어야 함

// JSON 파일을 읽기 전용으로 감시하는 모델.
// JsonRepository 를 래핑해 파일 변경 감지를 추가합니다.
class DataMonitorModel
{
public:
    explicit DataMonitorModel(const std::string& filePath);

    // 파일을 다시 읽어 메모리 상태를 갱신합니다.
    bool Refresh();

    // 마지막 Refresh 이후 파일이 디스크에서 변경됐는지 확인합니다.
    bool HasChanged() const;

    const JsonValue& GetData()     const;
    int              GetCount()    const;
    std::string      GetFilePath() const;

private:
    void UpdateTimestamp();

    std::string     m_filePath;
    JsonRepository  m_repo;
    std::filesystem::file_time_type m_lastModified;
};
