#include <windows.h>
#include <vector>
#include "model/DataMonitorModel.h"
#include "view/TableDataView.h"
#include "view/JsonDataView.h"
#include "controller/DataMonitorController.h"

// ── 기본 모니터링 파일 경로 ──────────────────────────────────────────────────
// VS 디버그 실행 기준(프로젝트 폴더): ../../DataPersistence/...
// 절대 경로를 인수로 넘기면 다른 JSON 파일도 감시할 수 있습니다.
//   > DataMonitor.exe "C:\myapp\save.json"
static const std::string DEFAULT_FILE =
    "../../DataPersistence/DataPersistence/data.json";

int main(int argc, char* argv[])
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    std::string dataFile = (argc > 1) ? argv[1] : DEFAULT_FILE;
    DataMonitorModel model(dataFile);

    // ── 뷰 등록 ─────────────────────────────────────────────────────────────
    // IDataView 를 구현한 클래스를 이 목록에 추가하면 [1]/[2]/... 로 전환 가능.
    TableDataView tableView;
    JsonDataView  jsonView;

    std::vector<IDataView*> views = { &tableView, &jsonView };

    DataMonitorController controller(model, views);
    controller.Run();

    return 0;
}
