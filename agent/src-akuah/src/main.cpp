// 程式碼來源：Akuah
#include "startup/application.hpp"

// 原函式 3395
U32 clientmain(U32 argc, U32 argv) {
    using namespace startup;
    const U32 frame = clientmem::pushframe(272);
    printline(426958);
    readargs(argc, argv);

    const U32 display = initvideo(frame) ? firstdisplay(frame) : 0;
    if (display) {
        createapp(frame, display);
        loadsettings(frame);
        initmobs();
        installcallbacks(frame);

        if (!browsercheck(4614710, frame + 48) && !browsercheck(4614936, frame + 32)) {
            initworld(frame);
            // 先畫第一幀，後續交給瀏覽器的 requestAnimationFrame。
            drawframe();
            scheduleframe(1369, 0, 0);
            browsercall318();
            unwindloop();
            __builtin_trap();
        }
    }
    clientmem::popframe(frame, 272);
    return 1;
}
