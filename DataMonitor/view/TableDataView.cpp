#include "TableDataView.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <algorithm>
#include <cmath>

// ── 값 → 문자열 변환 (중첩 구조 포함) ─────────────────────────────────────
std::string TableDataView::ValueToString(const JsonValue& v, int depth) const
{
    switch (v.getType())
    {
    case JsonValue::Type::Null:   return "null";
    case JsonValue::Type::Bool:   return v.getBool() ? "true" : "false";
    case JsonValue::Type::Number:
    {
        double d = v.getNumber();
        if (d == std::floor(d) && std::abs(d) < 1e15)
            return std::to_string(static_cast<long long>(d));
        std::ostringstream oss;
        oss << d;
        return oss.str();
    }
    case JsonValue::Type::String: return v.getString();
    case JsonValue::Type::Array:
    {
        if (depth > 0) return "[...]";
        std::string s = "[";
        const auto& arr = v.getArray();
        for (size_t i = 0; i < arr.size(); ++i)
        {
            if (i) s += ", ";
            s += ValueToString(arr[i], depth + 1);
        }
        return s + "]";
    }
    case JsonValue::Type::Object:
    {
        if (depth > 0) return "{...}";
        std::string s = "{";
        bool first = true;
        for (const auto& [k, val] : v.getObject())
        {
            if (!first) s += ", ";
            first = false;
            s += k + ":" + ValueToString(val, depth + 1);
        }
        return s + "}";
    }
    default: return "?";
    }
}

// ── 전체 레코드에서 고유 필드명 수집 ─────────────────────────────────────
std::vector<std::string> TableDataView::CollectColumns(const JsonValue& data) const
{
    std::vector<std::string> cols;
    if (!data.isObject()) return cols;

    for (const auto& [key, record] : data.getObject())
    {
        if (!record.isObject()) continue;
        for (const auto& [field, _] : record.getObject())
        {
            if (std::find(cols.begin(), cols.end(), field) == cols.end())
                cols.push_back(field);
        }
    }
    return cols;
}

// ── 테이블 구분선 출력 ───────────────────────────────────────────────────
void TableDataView::PrintSeparator(const std::vector<int>& widths) const
{
    std::cout << "+";
    for (int w : widths)
        std::cout << std::string(w + 2, '-') << "+";
    std::cout << "\n";
}

// ── 테이블 행 출력 (최대 폭 초과 시 말줄임 처리) ──────────────────────────
void TableDataView::PrintRow(const std::vector<std::string>& cells,
                              const std::vector<int>& widths) const
{
    std::cout << "|";
    for (size_t i = 0; i < cells.size(); ++i)
    {
        std::string cell = cells[i];
        int w = widths[i];
        if (static_cast<int>(cell.size()) > w)
            cell = cell.substr(0, w - 1) + "~";
        std::cout << " " << std::left << std::setw(w) << cell << " |";
    }
    std::cout << "\n";
}

// ── IDataView 구현 ────────────────────────────────────────────────────────

void TableDataView::RenderHeader(const std::string& filePath, int recordCount,
                                  bool autoRefresh, int intervalSec)
{
    std::cout << "=== DataMonitor [Table View] ========================================\n";
    std::cout << " File   : " << filePath << "\n";
    std::cout << " Records: " << recordCount << "\n";
    std::string mode = autoRefresh
        ? "AUTO  (매 " + std::to_string(intervalSec) + "초 갱신)"
        : "MANUAL";
    std::cout << " Mode   : " << mode << "\n";
    std::cout << "=====================================================================\n";
}

void TableDataView::RenderData(const JsonValue& data)
{
    if (!data.isObject() || data.size() == 0)
    {
        std::cout << " (데이터 없음)\n";
        return;
    }

    auto cols = CollectColumns(data);

    if (!cols.empty())
    {
        // ── 스마트 테이블 모드: KEY + 자동 감지된 컬럼 ──────────────────
        std::vector<std::string> headers;
        headers.push_back("KEY");
        for (const auto& c : cols) headers.push_back(c);

        // 각 컬럼의 최소 너비 = 헤더 길이
        std::vector<int> widths(headers.size());
        for (size_t i = 0; i < headers.size(); ++i)
            widths[i] = static_cast<int>(headers[i].size());

        // 레코드별 값 너비 반영
        for (const auto& [key, record] : data.getObject())
        {
            widths[0] = std::max(widths[0], static_cast<int>(key.size()));
            if (record.isObject())
            {
                for (size_t ci = 0; ci < cols.size(); ++ci)
                {
                    if (record.contains(cols[ci]))
                    {
                        std::string v = ValueToString(record[cols[ci]]);
                        widths[ci + 1] = std::max(widths[ci + 1],
                                                   static_cast<int>(v.size()));
                    }
                }
            }
        }

        // 컬럼 너비 최대 30자로 제한
        for (auto& w : widths) w = std::min(w, 30);

        PrintSeparator(widths);
        PrintRow(headers, widths);
        PrintSeparator(widths);

        for (const auto& [key, record] : data.getObject())
        {
            std::vector<std::string> row;
            row.push_back(key);
            if (record.isObject())
            {
                for (const auto& c : cols)
                    row.push_back(record.contains(c) ? ValueToString(record[c]) : "-");
            }
            else
            {
                row.push_back(ValueToString(record));
                for (size_t i = 1; i < cols.size(); ++i) row.push_back("");
            }
            PrintRow(row, widths);
        }
        PrintSeparator(widths);
    }
    else
    {
        // ── 키-값 폴백 모드 (레코드가 객체가 아닌 경우) ─────────────────
        for (const auto& [key, val] : data.getObject())
        {
            std::cout << " " << std::left << std::setw(20) << key
                      << " = " << ValueToString(val) << "\n";
        }
    }
}

void TableDataView::RenderMessage(const std::string& msg)
{
    if (!msg.empty())
        std::cout << " >> " << msg << "\n";
}

void TableDataView::RenderMenu()
{
    std::cout << "---------------------------------------------------------------------\n";
    std::cout << " [r] 새로고침   [a] 자동갱신 ON/OFF   [+/-] 간격 조절\n";
    std::cout << " [1] 테이블뷰   [2] JSON뷰             [q] 종료\n";
}
