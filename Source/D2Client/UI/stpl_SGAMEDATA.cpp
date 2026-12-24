#include "Source/D2Client/Game/Game/SGAMEDATA.h"
#include "Source/D2Client/UI/ui.h"
#include "Source/D2Headers/d2_platform.h"

template<> void TSGrowableArray<TSExplicitList<SGAMEDATA, -572662307>>::DestructorUnwindThunk3() {
    D2Client::UI::ui::CloseCurrentDialog();
}
