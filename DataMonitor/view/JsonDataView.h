#pragma once
#include "../core/IDataView.h"

// Raw JSON 뷰: JsonParser::serialize 로 Pretty-print 출력합니다.
class JsonDataView : public IDataView
{
public:
    void RenderHeader(const std::string& filePath, int recordCount,
                      bool autoRefresh, int intervalSec) override;
    void RenderData(const JsonValue& data)           override;
    void RenderMessage(const std::string& msg)       override;
    void RenderMenu()                                override;
};
