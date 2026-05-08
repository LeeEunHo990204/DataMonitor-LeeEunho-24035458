#pragma once
#include "../core/IDataView.h"
#include <vector>

// 기본 뷰: 레코드의 필드를 자동 감지해 테이블 형태로 출력합니다.
// 모든 레코드가 동일한 구조일 때 컬럼 헤더를 자동으로 구성합니다.
class TableDataView : public IDataView
{
public:
    void RenderHeader(const std::string& filePath, int recordCount,
                      bool autoRefresh, int intervalSec) override;
    void RenderData(const JsonValue& data)           override;
    void RenderMessage(const std::string& msg)       override;
    void RenderMenu()                                override;

private:
    std::string              ValueToString(const JsonValue& v, int depth = 0) const;
    std::vector<std::string> CollectColumns(const JsonValue& data)             const;
    void PrintSeparator(const std::vector<int>& widths)                        const;
    void PrintRow(const std::vector<std::string>& cells,
                  const std::vector<int>& widths)                              const;
};
