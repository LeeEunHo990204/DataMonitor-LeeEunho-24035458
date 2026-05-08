#pragma once
#include <string>
#include "JsonValue.h"   // DataPersistence/DataPersistence 가 include path 에 있어야 함

// ============================================================
//  IDataView  --  교체 가능한 뷰 인터페이스
// ============================================================
//  다른 프로젝트에서 데이터 표시 방식을 바꾸려면 이 인터페이스만
//  구현하면 됩니다.  Controller 나 Model 은 손댈 필요 없습니다.
//
//  사용 방법:
//    class MyCustomView : public IDataView { ... };
//    MyCustomView myView;
//    DataMonitorController controller(model, { &myView });
// ============================================================
class IDataView
{
public:
    virtual ~IDataView() = default;

    // 상단 상태바 출력 (파일 경로, 레코드 수, 자동갱신 여부)
    virtual void RenderHeader(const std::string& filePath,
                              int                recordCount,
                              bool               autoRefresh,
                              int                intervalSec) = 0;

    // 실제 데이터 렌더링 — 이 메서드만 구현하면 화면이 바뀜
    virtual void RenderData(const JsonValue& data) = 0;

    // 일회성 상태·오류 메시지 출력
    virtual void RenderMessage(const std::string& msg) = 0;

    // 하단 커맨드 도움말 출력
    virtual void RenderMenu() = 0;
};
