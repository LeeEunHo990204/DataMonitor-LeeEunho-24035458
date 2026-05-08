#pragma once
#include <vector>
#include <string>
#include <chrono>
#include "../model/DataMonitorModel.h"
#include "../core/IDataView.h"

// 논블로킹 입력(_kbhit)과 타이머 기반 자동 새로고침 루프를 관리합니다.
// 뷰 목록을 동적으로 추가할 수 있어 다른 프로젝트에서 확장이 쉽습니다.
class DataMonitorController
{
public:
    DataMonitorController(DataMonitorModel& model, std::vector<IDataView*> views);

    void Run();

    // 런타임에 뷰를 추가합니다.
    void AddView(IDataView* view);

private:
    void HandleInput(int ch);
    void Refresh();
    void Render();

    DataMonitorModel&       m_model;
    std::vector<IDataView*> m_views;
    int                     m_currentView = 0;
    bool                    m_autoRefresh = false;
    int                     m_intervalSec = 3;
    bool                    m_running     = true;
    std::string             m_message;

    using Clock     = std::chrono::steady_clock;
    using TimePoint = std::chrono::time_point<Clock>;
    TimePoint m_lastRefresh;
};
