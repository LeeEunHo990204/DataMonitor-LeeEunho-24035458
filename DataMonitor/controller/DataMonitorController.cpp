#include "DataMonitorController.h"
#include <iostream>
#include <algorithm>
#include <conio.h>
#define NOMINMAX
#include <windows.h>

DataMonitorController::DataMonitorController(DataMonitorModel& model,
                                              std::vector<IDataView*> views)
    : m_model(model), m_views(std::move(views))
{
    m_lastRefresh = Clock::now();
}

void DataMonitorController::AddView(IDataView* view)
{
    m_views.push_back(view);
}

void DataMonitorController::Run()
{
    Refresh();
    Render();

    while (m_running)
    {
        // 논블로킹 키 입력 처리
        if (_kbhit())
        {
            int ch = _getch();
            HandleInput(ch);
            Render();
        }

        // 자동갱신: 타이머가 만료되면 파일 변경 여부 확인 후 갱신
        if (m_autoRefresh)
        {
            auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(
                Clock::now() - m_lastRefresh).count();

            if (elapsed >= m_intervalSec)
            {
                if (m_model.HasChanged())
                {
                    Refresh();
                    m_message = "파일 변경 감지 — 자동 새로고침";
                }
                else
                {
                    m_lastRefresh = Clock::now();
                }
                Render();
            }
        }

        Sleep(100); // 100ms 폴링 간격
    }
}

void DataMonitorController::HandleInput(int ch)
{
    switch (ch)
    {
    case 'r': case 'R':
        Refresh();
        m_message = "새로고침 완료";
        break;

    case 'a': case 'A':
        m_autoRefresh = !m_autoRefresh;
        m_lastRefresh = Clock::now();
        m_message = m_autoRefresh
            ? "자동갱신 ON  (간격: " + std::to_string(m_intervalSec) + "초)"
            : "자동갱신 OFF";
        break;

    case '+':
        m_intervalSec = std::min(m_intervalSec + 1, 60);
        m_message = "갱신 간격: " + std::to_string(m_intervalSec) + "초";
        break;

    case '-':
        m_intervalSec = std::max(m_intervalSec - 1, 1);
        m_message = "갱신 간격: " + std::to_string(m_intervalSec) + "초";
        break;

    case '1':
        if (!m_views.empty()) { m_currentView = 0; m_message = "테이블 뷰 전환"; }
        break;

    case '2':
        if (m_views.size() >= 2) { m_currentView = 1; m_message = "JSON 뷰 전환"; }
        break;

    case 'q': case 'Q':
    case 27:  // ESC
        m_running = false;
        break;

    default:
        break;
    }
}

void DataMonitorController::Refresh()
{
    m_model.Refresh();
    m_lastRefresh = Clock::now();
}

void DataMonitorController::Render()
{
    if (m_views.empty()) return;

    system("cls");

    IDataView* view = m_views[m_currentView];
    view->RenderHeader(m_model.GetFilePath(), m_model.GetCount(),
                       m_autoRefresh, m_intervalSec);
    view->RenderData(m_model.GetData());
    view->RenderMessage(m_message);
    view->RenderMenu();

    m_message.clear();
}
