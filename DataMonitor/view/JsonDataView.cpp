#include "JsonDataView.h"
#include "JsonParser.h"
#include <iostream>

void JsonDataView::RenderHeader(const std::string& filePath, int recordCount,
                                 bool autoRefresh, int intervalSec)
{
    std::cout << "=== DataMonitor [JSON View] =========================================\n";
    std::cout << " File   : " << filePath << "\n";
    std::cout << " Records: " << recordCount << "\n";
    std::string mode = autoRefresh
        ? "AUTO  (매 " + std::to_string(intervalSec) + "초 갱신)"
        : "MANUAL";
    std::cout << " Mode   : " << mode << "\n";
    std::cout << "=====================================================================\n";
}

void JsonDataView::RenderData(const JsonValue& data)
{
    std::cout << JsonParser::serialize(data, true) << "\n";
}

void JsonDataView::RenderMessage(const std::string& msg)
{
    if (!msg.empty())
        std::cout << " >> " << msg << "\n";
}

void JsonDataView::RenderMenu()
{
    std::cout << "---------------------------------------------------------------------\n";
    std::cout << " [r] 새로고침   [a] 자동갱신 ON/OFF   [+/-] 간격 조절\n";
    std::cout << " [1] 테이블뷰   [2] JSON뷰             [q] 종료\n";
}
