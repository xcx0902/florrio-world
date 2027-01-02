#include "functions.hpp"
#include "renderer/healthbar.hpp"
#include "renderer/worldmob.hpp"
#include "renderer/worldparticles.hpp"

// 原函式 2956
U32 indirect2956(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 value6 = 0, value7 = 0, value8 = 0, word0, word1, word2;
    U32 word7, word8;
    U64 value9 = 0;
    arg4 = load<U32>(arg4, 28);
    arg1 = clientmem::pushframe(288);
    store<U32>(arg1, 272, arg3);
    store<U32>(arg1, 280, arg2);
    indirect1323((arg1 + 224u), arg4, (arg1 + 240u), (arg1 + 239u), (arg1 + 238u));
    arg2 = zerothreewords((arg1 + 208u));
    word0 = arg2;
    word1 = textview{arg2}.capacity();
    resizetext(word0, word1);
    arg4 = textview{arg2}.data();
    store<U32>(arg1, 204, arg4);
    store<U32>(arg1, 28, (arg1 + 32u));
    store<U32>(arg1, 24, 0u);
    store<U8>(arg1, 23, 1u);
    store<U8>(arg1, 22, 69u);
    value6 = U32(load<S8>(arg1, 238));
    value7 = U32(load<S8>(arg1, 239));
repeat3:;
    if (!(values602((arg1 + 280u), (arg1 + 272u)))) goto done4;
    word0 = load<U32>(arg1, 204);
    arg3 = textview{arg2}.size();
    word2 = arg3;
    if (word0 == (arg4 + word2)) {
        resizetext(arg2, (arg3 << 1));
        word0 = arg2;
        word1 = textview{arg2}.capacity();
        resizetext(word0, word1);
        arg4 = textview{arg2}.data();
        store<U32>(arg1, 204, (arg4 + arg3));
    }
    arg3 = load<U32>(arg1, 280);
    value8 = load<U32>(arg3, 12);
    word0 = value8;
    if (word0 == load<U32>(arg3, 16)) {
        word1 = load<U32>(arg3, 0);
        word1 = load<U32>(word1, 36);
        word0 = reinterpret_cast<U32(*)(U32)>(word1)(arg3);
        goto done7;
    }
    word0 = load<U8>(value8, 0);
done7:;
    word0 = S32((word0 << 24)) >> (24 & 31);
    word1 = arg1 + 23u;
    word7 = arg1 + 224u;
    word8 = arg1 + 32u;
    word0 = recordwriters1322(word0, word1, (arg1 + 22u), arg4, (arg1 + 204u), value7, value6, word7, word8, (arg1 + 28u), (arg1 + 24u), (arg1 + 240u));
    if (word0) goto done4;
    word0 = recordreaders571((arg1 + 280u));
    goto repeat3;
done4:;
    arg3 = load<U32>(arg1, 28);
    if (!textview{arg1, 224}.size()) goto done9;
    if (!load<U8>(arg1, 23)) goto done9;
    if (S32((arg3 - (arg1 + 32u))) > 159) goto done9;
    store<U32>(arg3, 0, load<U32>(arg1, 24));
    arg3 = arg3 + 4u;
done9:;
    recordwriters1707(arg1, arg4, load<U32>(arg1, 204), arg5);
    value9 = load<U64>(arg1, 0);
    store<U64>(arg6, 8, load<U64>(arg1, 8));
    store<U64>(arg6, 0, value9);
    recordwriters600((arg1 + 224u), (arg1 + 32u), arg3, arg5);
    if (values553((arg1 + 280u), (arg1 + 272u))) {
        store<U32>(arg5, 0, (load<U32>(arg5, 0) | 2u));
    }
    arg3 = load<U32>(arg1, 280);
    word0 = releasetextbuffer(arg2);
    word0 = releasetextbuffer((arg1 + 224u));
    clientmem::popframe(arg1, 288);
    return arg3;
}

// 原函式 2957
U32 indirect2957(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 value6 = 0, value7 = 0, value8 = 0, word0, word1, word2;
    U32 word7, word8;
    arg4 = load<U32>(arg4, 28);
    arg1 = clientmem::pushframe(272);
    store<U32>(arg1, 256, arg3);
    store<U32>(arg1, 264, arg2);
    indirect1323((arg1 + 208u), arg4, (arg1 + 224u), (arg1 + 223u), (arg1 + 222u));
    arg2 = zerothreewords((arg1 + 192u));
    word0 = arg2;
    word1 = textview{arg2}.capacity();
    resizetext(word0, word1);
    arg4 = textview{arg2}.data();
    store<U32>(arg1, 188, arg4);
    store<U32>(arg1, 12, (arg1 + 16u));
    store<U32>(arg1, 8, 0u);
    store<U8>(arg1, 7, 1u);
    store<U8>(arg1, 6, 69u);
    value6 = U32(load<S8>(arg1, 222));
    value7 = U32(load<S8>(arg1, 223));
repeat3:;
    if (!(values602((arg1 + 264u), (arg1 + 256u)))) goto done4;
    word0 = load<U32>(arg1, 188);
    arg3 = textview{arg2}.size();
    word2 = arg3;
    if (word0 == (arg4 + word2)) {
        resizetext(arg2, (arg3 << 1));
        word0 = arg2;
        word1 = textview{arg2}.capacity();
        resizetext(word0, word1);
        arg4 = textview{arg2}.data();
        store<U32>(arg1, 188, (arg4 + arg3));
    }
    arg3 = load<U32>(arg1, 264);
    value8 = load<U32>(arg3, 12);
    word0 = value8;
    if (word0 == load<U32>(arg3, 16)) {
        word1 = load<U32>(arg3, 0);
        word1 = load<U32>(word1, 36);
        word0 = reinterpret_cast<U32(*)(U32)>(word1)(arg3);
        goto done7;
    }
    word0 = load<U8>(value8, 0);
done7:;
    word0 = S32((word0 << 24)) >> (24 & 31);
    word1 = arg1 + 7u;
    word7 = arg1 + 208u;
    word8 = arg1 + 16u;
    word0 = recordwriters1322(word0, word1, (arg1 + 6u), arg4, (arg1 + 188u), value7, value6, word7, word8, (arg1 + 12u), (arg1 + 8u), (arg1 + 224u));
    if (word0) goto done4;
    word0 = recordreaders571((arg1 + 264u));
    goto repeat3;
done4:;
    arg3 = load<U32>(arg1, 12);
    if (!textview{arg1, 208}.size()) goto done9;
    if (!load<U8>(arg1, 7)) goto done9;
    if (S32((arg3 - (arg1 + 16u))) > 159) goto done9;
    store<U32>(arg3, 0, load<U32>(arg1, 8));
    arg3 = arg3 + 4u;
done9:;
    word2 = load<U32>(arg1, 188);
    store<F64>(arg6, 0, recordwriters1708(arg4, word2, arg5));
    recordwriters600((arg1 + 208u), (arg1 + 16u), arg3, arg5);
    if (values553((arg1 + 264u), (arg1 + 256u))) {
        store<U32>(arg5, 0, (load<U32>(arg5, 0) | 2u));
    }
    arg3 = load<U32>(arg1, 264);
    word0 = releasetextbuffer(arg2);
    word0 = releasetextbuffer((arg1 + 208u));
    clientmem::popframe(arg1, 272);
    return arg3;
}

// 原函式 2958
U32 indirect2958(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 value6 = 0, value7 = 0, value8 = 0, word0, word1, word2;
    U32 word7, word8;
    arg4 = load<U32>(arg4, 28);
    arg1 = clientmem::pushframe(272);
    store<U32>(arg1, 256, arg3);
    store<U32>(arg1, 264, arg2);
    indirect1323((arg1 + 208u), arg4, (arg1 + 224u), (arg1 + 223u), (arg1 + 222u));
    arg2 = zerothreewords((arg1 + 192u));
    word0 = arg2;
    word1 = textview{arg2}.capacity();
    resizetext(word0, word1);
    arg4 = textview{arg2}.data();
    store<U32>(arg1, 188, arg4);
    store<U32>(arg1, 12, (arg1 + 16u));
    store<U32>(arg1, 8, 0u);
    store<U8>(arg1, 7, 1u);
    store<U8>(arg1, 6, 69u);
    value6 = U32(load<S8>(arg1, 222));
    value7 = U32(load<S8>(arg1, 223));
repeat3:;
    if (!(values602((arg1 + 264u), (arg1 + 256u)))) goto done4;
    word0 = load<U32>(arg1, 188);
    arg3 = textview{arg2}.size();
    word2 = arg3;
    if (word0 == (arg4 + word2)) {
        resizetext(arg2, (arg3 << 1));
        word0 = arg2;
        word1 = textview{arg2}.capacity();
        resizetext(word0, word1);
        arg4 = textview{arg2}.data();
        store<U32>(arg1, 188, (arg4 + arg3));
    }
    arg3 = load<U32>(arg1, 264);
    value8 = load<U32>(arg3, 12);
    word0 = value8;
    if (word0 == load<U32>(arg3, 16)) {
        word1 = load<U32>(arg3, 0);
        word1 = load<U32>(word1, 36);
        word0 = reinterpret_cast<U32(*)(U32)>(word1)(arg3);
        goto done7;
    }
    word0 = load<U8>(value8, 0);
done7:;
    word0 = S32((word0 << 24)) >> (24 & 31);
    word1 = arg1 + 7u;
    word7 = arg1 + 208u;
    word8 = arg1 + 16u;
    word0 = recordwriters1322(word0, word1, (arg1 + 6u), arg4, (arg1 + 188u), value7, value6, word7, word8, (arg1 + 12u), (arg1 + 8u), (arg1 + 224u));
    if (word0) goto done4;
    word0 = recordreaders571((arg1 + 264u));
    goto repeat3;
done4:;
    arg3 = load<U32>(arg1, 12);
    if (!textview{arg1, 208}.size()) goto done9;
    if (!load<U8>(arg1, 7)) goto done9;
    if (S32((arg3 - (arg1 + 16u))) > 159) goto done9;
    store<U32>(arg3, 0, load<U32>(arg1, 8));
    arg3 = arg3 + 4u;
done9:;
    word2 = load<U32>(arg1, 188);
    store<F32>(arg6, 0, recordwriters1709(arg4, word2, arg5));
    recordwriters600((arg1 + 208u), (arg1 + 16u), arg3, arg5);
    if (values553((arg1 + 264u), (arg1 + 256u))) {
        store<U32>(arg5, 0, (load<U32>(arg5, 0) | 2u));
    }
    arg3 = load<U32>(arg1, 264);
    word0 = releasetextbuffer(arg2);
    word0 = releasetextbuffer((arg1 + 208u));
    clientmem::popframe(arg1, 272);
    return arg3;
}

// 原函式 2959
U32 indirect2959(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 value6 = 0, value7 = 0, value8 = 0, word0, word1, word2;
    U32 word6, word7;
    value6 = load<U32>(arg4, 4);
    arg4 = load<U32>(arg4, 28);
    arg1 = clientmem::pushframe(240);
    store<U32>(arg1, 224, arg3);
    store<U32>(arg1, 232, arg2);
    value6 = values748(value6);
    indirect1012((arg1 + 208u), arg4, (arg1 + 223u));
    arg2 = zerothreewords((arg1 + 192u));
    word0 = arg2;
    word1 = textview{arg2}.capacity();
    resizetext(word0, word1);
    arg4 = textview{arg2}.data();
    store<U32>(arg1, 188, arg4);
    store<U32>(arg1, 12, (arg1 + 16u));
    store<U32>(arg1, 8, 0u);
    value7 = U32(load<S8>(arg1, 223));
repeat3:;
    if (!(values602((arg1 + 232u), (arg1 + 224u)))) goto done4;
    word0 = load<U32>(arg1, 188);
    arg3 = textview{arg2}.size();
    word2 = arg3;
    if (word0 == (arg4 + word2)) {
        resizetext(arg2, (arg3 << 1));
        word0 = arg2;
        word1 = textview{arg2}.capacity();
        resizetext(word0, word1);
        arg4 = textview{arg2}.data();
        store<U32>(arg1, 188, (arg4 + arg3));
    }
    arg3 = load<U32>(arg1, 232);
    value8 = load<U32>(arg3, 12);
    word0 = value8;
    if (word0 == load<U32>(arg3, 16)) {
        word1 = load<U32>(arg3, 0);
        word1 = load<U32>(word1, 36);
        word0 = reinterpret_cast<U32(*)(U32)>(word1)(arg3);
        goto done7;
    }
    word0 = load<U8>(value8, 0);
done7:;
    word0 = S32((word0 << 24)) >> (24 & 31);
    word6 = load<U32>(arg1, 212);
    word7 = load<U8>(arg1, 219);
    word0 = recordwriters921(word0, value6, arg4, (arg1 + 188u), (arg1 + 8u), value7, word6, word7, (arg1 + 16u), (arg1 + 12u), 4601936u);
    if (word0) goto done4;
    word0 = recordreaders571((arg1 + 232u));
    goto repeat3;
done4:;
    arg3 = load<U32>(arg1, 12);
    if (!textview{arg1, 208}.size()) goto done9;
    if (S32((arg3 - (arg1 + 16u))) > 159) goto done9;
    store<U32>(arg3, 0, load<U32>(arg1, 8));
    arg3 = arg3 + 4u;
done9:;
    word2 = load<U32>(arg1, 188);
    store<U64>(arg6, 0, recordwriters1710(arg4, word2, arg5, value6));
    recordwriters600((arg1 + 208u), (arg1 + 16u), arg3, arg5);
    if (values553((arg1 + 232u), (arg1 + 224u))) {
        store<U32>(arg5, 0, (load<U32>(arg5, 0) | 2u));
    }
    arg3 = load<U32>(arg1, 232);
    word0 = releasetextbuffer(arg2);
    word0 = releasetextbuffer((arg1 + 208u));
    clientmem::popframe(arg1, 240);
    return arg3;
}

// 原函式 2961
U32 indirect2961(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 value6 = 0, value7 = 0, value8 = 0, word0, word1, word2;
    U32 word6, word7;
    value6 = load<U32>(arg4, 4);
    arg4 = load<U32>(arg4, 28);
    arg1 = clientmem::pushframe(240);
    store<U32>(arg1, 224, arg3);
    store<U32>(arg1, 232, arg2);
    value6 = values748(value6);
    indirect1012((arg1 + 208u), arg4, (arg1 + 223u));
    arg2 = zerothreewords((arg1 + 192u));
    word0 = arg2;
    word1 = textview{arg2}.capacity();
    resizetext(word0, word1);
    arg4 = textview{arg2}.data();
    store<U32>(arg1, 188, arg4);
    store<U32>(arg1, 12, (arg1 + 16u));
    store<U32>(arg1, 8, 0u);
    value7 = U32(load<S8>(arg1, 223));
repeat3:;
    if (!(values602((arg1 + 232u), (arg1 + 224u)))) goto done4;
    word0 = load<U32>(arg1, 188);
    arg3 = textview{arg2}.size();
    word2 = arg3;
    if (word0 == (arg4 + word2)) {
        resizetext(arg2, (arg3 << 1));
        word0 = arg2;
        word1 = textview{arg2}.capacity();
        resizetext(word0, word1);
        arg4 = textview{arg2}.data();
        store<U32>(arg1, 188, (arg4 + arg3));
    }
    arg3 = load<U32>(arg1, 232);
    value8 = load<U32>(arg3, 12);
    word0 = value8;
    if (word0 == load<U32>(arg3, 16)) {
        word1 = load<U32>(arg3, 0);
        word1 = load<U32>(word1, 36);
        word0 = reinterpret_cast<U32(*)(U32)>(word1)(arg3);
        goto done7;
    }
    word0 = load<U8>(value8, 0);
done7:;
    word0 = S32((word0 << 24)) >> (24 & 31);
    word6 = load<U32>(arg1, 212);
    word7 = load<U8>(arg1, 219);
    word0 = recordwriters921(word0, value6, arg4, (arg1 + 188u), (arg1 + 8u), value7, word6, word7, (arg1 + 16u), (arg1 + 12u), 4601936u);
    if (word0) goto done4;
    word0 = recordreaders571((arg1 + 232u));
    goto repeat3;
done4:;
    arg3 = load<U32>(arg1, 12);
    if (!textview{arg1, 208}.size()) goto done9;
    if (S32((arg3 - (arg1 + 16u))) > 159) goto done9;
    store<U32>(arg3, 0, load<U32>(arg1, 8));
    arg3 = arg3 + 4u;
done9:;
    word2 = load<U32>(arg1, 188);
    store<U16>(arg6, 0, recordwriters1713(arg4, word2, arg5, value6));
    recordwriters600((arg1 + 208u), (arg1 + 16u), arg3, arg5);
    if (values553((arg1 + 232u), (arg1 + 224u))) {
        store<U32>(arg5, 0, (load<U32>(arg5, 0) | 2u));
    }
    arg3 = load<U32>(arg1, 232);
    word0 = releasetextbuffer(arg2);
    word0 = releasetextbuffer((arg1 + 208u));
    clientmem::popframe(arg1, 240);
    return arg3;
}

// 原函式 2962
U32 indirect2962(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 value6 = 0, value7 = 0, value8 = 0, word0, word1, word2;
    U32 word6, word7;
    value6 = load<U32>(arg4, 4);
    arg4 = load<U32>(arg4, 28);
    arg1 = clientmem::pushframe(240);
    store<U32>(arg1, 224, arg3);
    store<U32>(arg1, 232, arg2);
    value6 = values748(value6);
    indirect1012((arg1 + 208u), arg4, (arg1 + 223u));
    arg2 = zerothreewords((arg1 + 192u));
    word0 = arg2;
    word1 = textview{arg2}.capacity();
    resizetext(word0, word1);
    arg4 = textview{arg2}.data();
    store<U32>(arg1, 188, arg4);
    store<U32>(arg1, 12, (arg1 + 16u));
    store<U32>(arg1, 8, 0u);
    value7 = U32(load<S8>(arg1, 223));
repeat3:;
    if (!(values602((arg1 + 232u), (arg1 + 224u)))) goto done4;
    word0 = load<U32>(arg1, 188);
    arg3 = textview{arg2}.size();
    word2 = arg3;
    if (word0 == (arg4 + word2)) {
        resizetext(arg2, (arg3 << 1));
        word0 = arg2;
        word1 = textview{arg2}.capacity();
        resizetext(word0, word1);
        arg4 = textview{arg2}.data();
        store<U32>(arg1, 188, (arg4 + arg3));
    }
    arg3 = load<U32>(arg1, 232);
    value8 = load<U32>(arg3, 12);
    word0 = value8;
    if (word0 == load<U32>(arg3, 16)) {
        word1 = load<U32>(arg3, 0);
        word1 = load<U32>(word1, 36);
        word0 = reinterpret_cast<U32(*)(U32)>(word1)(arg3);
        goto done7;
    }
    word0 = load<U8>(value8, 0);
done7:;
    word0 = S32((word0 << 24)) >> (24 & 31);
    word6 = load<U32>(arg1, 212);
    word7 = load<U8>(arg1, 219);
    word0 = recordwriters921(word0, value6, arg4, (arg1 + 188u), (arg1 + 8u), value7, word6, word7, (arg1 + 16u), (arg1 + 12u), 4601936u);
    if (word0) goto done4;
    word0 = recordreaders571((arg1 + 232u));
    goto repeat3;
done4:;
    arg3 = load<U32>(arg1, 12);
    if (!textview{arg1, 208}.size()) goto done9;
    if (S32((arg3 - (arg1 + 16u))) > 159) goto done9;
    store<U32>(arg3, 0, load<U32>(arg1, 8));
    arg3 = arg3 + 4u;
done9:;
    word2 = load<U32>(arg1, 188);
    store<U64>(arg6, 0, recordwriters1714(arg4, word2, arg5, value6));
    recordwriters600((arg1 + 208u), (arg1 + 16u), arg3, arg5);
    if (values553((arg1 + 232u), (arg1 + 224u))) {
        store<U32>(arg5, 0, (load<U32>(arg5, 0) | 2u));
    }
    arg3 = load<U32>(arg1, 232);
    word0 = releasetextbuffer(arg2);
    word0 = releasetextbuffer((arg1 + 208u));
    clientmem::popframe(arg1, 240);
    return arg3;
}

// 原函式 2965
U32 indirect2965(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 value6 = 0, value7 = 0, value8 = 0, word0, word1, word2;
    U32 word6, word7;
    value6 = load<U32>(arg4, 4);
    arg4 = load<U32>(arg4, 28);
    arg1 = clientmem::pushframe(240);
    store<U32>(arg1, 224, arg3);
    store<U32>(arg1, 232, arg2);
    value6 = values748(value6);
    indirect1012((arg1 + 208u), arg4, (arg1 + 223u));
    arg2 = zerothreewords((arg1 + 192u));
    word0 = arg2;
    word1 = textview{arg2}.capacity();
    resizetext(word0, word1);
    arg4 = textview{arg2}.data();
    store<U32>(arg1, 188, arg4);
    store<U32>(arg1, 12, (arg1 + 16u));
    store<U32>(arg1, 8, 0u);
    value7 = U32(load<S8>(arg1, 223));
repeat3:;
    if (!(values602((arg1 + 232u), (arg1 + 224u)))) goto done4;
    word0 = load<U32>(arg1, 188);
    arg3 = textview{arg2}.size();
    word2 = arg3;
    if (word0 == (arg4 + word2)) {
        resizetext(arg2, (arg3 << 1));
        word0 = arg2;
        word1 = textview{arg2}.capacity();
        resizetext(word0, word1);
        arg4 = textview{arg2}.data();
        store<U32>(arg1, 188, (arg4 + arg3));
    }
    arg3 = load<U32>(arg1, 232);
    value8 = load<U32>(arg3, 12);
    word0 = value8;
    if (word0 == load<U32>(arg3, 16)) {
        word1 = load<U32>(arg3, 0);
        word1 = load<U32>(word1, 36);
        word0 = reinterpret_cast<U32(*)(U32)>(word1)(arg3);
        goto done7;
    }
    word0 = load<U8>(value8, 0);
done7:;
    word0 = S32((word0 << 24)) >> (24 & 31);
    word6 = load<U32>(arg1, 212);
    word7 = load<U8>(arg1, 219);
    word0 = recordwriters921(word0, value6, arg4, (arg1 + 188u), (arg1 + 8u), value7, word6, word7, (arg1 + 16u), (arg1 + 12u), 4601936u);
    if (word0) goto done4;
    word0 = recordreaders571((arg1 + 232u));
    goto repeat3;
done4:;
    arg3 = load<U32>(arg1, 12);
    if (!textview{arg1, 208}.size()) goto done9;
    if (S32((arg3 - (arg1 + 16u))) > 159) goto done9;
    store<U32>(arg3, 0, load<U32>(arg1, 8));
    arg3 = arg3 + 4u;
done9:;
    word2 = load<U32>(arg1, 188);
    store<U32>(arg6, 0, recordwriters1716(arg4, word2, arg5, value6));
    recordwriters600((arg1 + 208u), (arg1 + 16u), arg3, arg5);
    if (values553((arg1 + 232u), (arg1 + 224u))) {
        store<U32>(arg5, 0, (load<U32>(arg5, 0) | 2u));
    }
    arg3 = load<U32>(arg1, 232);
    word0 = releasetextbuffer(arg2);
    word0 = releasetextbuffer((arg1 + 208u));
    clientmem::popframe(arg1, 240);
    return arg3;
}

// 原函式 2966
void indirect2966(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    word0 = load<U32>(input, 0);
    input = load<U32>(word0, 0);
    word0 = load<U32>(input, 0);
    value2 = load<U32>(input, 8);
    value1 = word0 + U32(S32(value2) >> (1 & 31));
    input = load<U32>(input, 4);
    word0 = value1;
    if (value2 & 1u) {
        word1 = load<U32>(value1, 0) + input;
        word1 = load<U32>(word1, 0);
        goto done2;
    }
    word1 = input;
done2:;
    reinterpret_cast<void(*)(U32)>(word1)(word0);
}

// 原函式 2969
U32 indirect2969(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 frame = 0, value7 = 0, word0, word1, word2, word7;
    frame = clientmem::pushframe(32);
    store<U32>(frame, 24, arg2);
    if (!(!(U32(load<U8>(arg4, 4)) & 1u))) goto branch3;
    store<U32>(frame, 0, 4294967295u);
    word7 = load<U32>(arg1, 0);
    word7 = load<U32>(word7, 16);
    arg2 = reinterpret_cast<U32(*)(U32, U32, U32, U32, U32, U32)>(word7)(arg1, arg2, arg3, arg4, arg5, frame);
    store<U32>(frame, 24, arg2);
    switch (load<U32>(frame, 0)) {
        case 0: goto done6;
        case 1: goto done5;
        default: goto done4;
    }
done6:;
    store<U8>(arg6, 0, 0u);
    goto done2;
done5:;
    store<U8>(arg6, 0, 1u);
    goto done2;
done4:;
    store<U8>(arg6, 0, 1u);
    store<U32>(arg5, 0, 4u);
    goto done2;
branch3:;
    arg1 = load<U32>(arg4, 28);
    store<U32>(frame, 0, arg1);
    store<U32>(arg1, 4, (load<U32>(arg1, 4) + 1u));
    word0 = load<U32>(frame, 0);
    value7 = values618(word0);
    arg1 = load<U32>(frame, 0);
    arg2 = load<U32>(arg1, 4) - 1u;
    store<U32>(arg1, 4, arg2);
    if (arg2 == 4294967295u) {
        word0 = arg1;
        word1 = load<U32>(arg1, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    arg1 = load<U32>(arg4, 28);
    store<U32>(frame, 0, arg1);
    store<U32>(arg1, 4, (load<U32>(arg1, 4) + 1u));
    word0 = load<U32>(frame, 0);
    arg1 = values922(word0);
    arg2 = load<U32>(frame, 0);
    arg4 = load<U32>(arg2, 4) - 1u;
    store<U32>(arg2, 4, arg4);
    if (arg4 == 4294967295u) {
        word0 = arg2;
        word1 = load<U32>(arg2, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    word0 = frame;
    word1 = arg1;
    word2 = load<U32>(arg1, 0);
    word2 = load<U32>(word2, 24);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    word0 = frame | 12u;
    word1 = arg1;
    word2 = load<U32>(arg1, 0);
    word2 = load<U32>(word2, 28);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    arg4 = frame + 24u;
    store<U8>(arg6, 0, U32(indirect1118(arg4, arg3, frame, arg4, value7, arg5, 1u) == frame));
    arg2 = load<U32>(frame, 24);
    do {
        arg4 = releasetextbuffer((arg4 - 12u));
        word0 = arg4;
    } while (word0 != frame);
done2:;
    clientmem::popframe(frame, 32);
    return arg2;
}

// 原函式 2982
void indirect2982(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 word0, word1, word3, word4, word5;
    U64 wide2;
    word0 = arg1;
    word1 = arg2;
    wide2 = load<U64>(arg3, 8);
    word3 = 0u;
    word4 = arg4;
    word5 = load<U32>(arg2, 0);
    word5 = load<U32>(word5, 16);
    reinterpret_cast<void(*)(U32, U32, U64, U32, U32)>(word5)(word0, word1, wide2, word3, word4);
}

// 原函式 2994
void indirect2994(U32 input) {
    U32 value1 = 0, word0, word1;
    input = load<U32>(6472608u, 0);
    if (!input) goto done2;
    value1 = load<U32>(input, 4);
    store<U32>(input, 4, (value1 - 1u));
    if (value1) goto done2;
    word0 = input;
    word1 = load<U32>(input, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(input);
done2:;
}

// 原函式 2995
U32 indirect2995(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, frame = 0, value6 = 0, word0, word1;
    U32 word2, word4;
    frame = clientmem::pushframe(16);
repeat2:;
    if (S32(arg3) <= S32(value4)) goto done3;
    value3 = load<U32>(arg1, 24);
    word0 = value3;
    value6 = load<U32>(arg1, 28);
    word1 = value6;
    if (word0 >= word1) {
        word1 = load<U8>(arg2, 0);
        word2 = load<U32>(arg1, 0);
        word2 = load<U32>(word2, 52);
        if (reinterpret_cast<U32(*)(U32, U32)>(word2)(arg1, word1) == 4294967295u) goto done3;
        ++value4;
        word0 = arg2 + 1u;
        goto done4;
    }
    store<U32>(frame, 12, (value6 - value3));
    store<U32>(frame, 8, (arg3 - value4));
    word0 = value3;
    value3 = frame + 8u;
    value6 = frame + 12u;
    word4 = load<U32>(value3, 0);
    word4 = S32(word4) < S32(load<U32>(value6, 0));
    value3 = load<U32>((word4 ? value3 : value6), 0u);
    word0 = copyifnonempty(word0, arg2, value3);
    store<U32>(arg1, 24, (value3 + load<U32>(arg1, 24)));
    value4 = value3 + value4;
    word0 = arg2 + value3;
done4:;
    arg2 = word0;
    goto repeat2;
done3:;
    clientmem::popframe(frame, 16);
    return value4;
}

// 原函式 2996
U32 indirect2996(U32 input) {
    U32 word0, word1;
    word1 = load<U32>(input, 0);
    word1 = load<U32>(word1, 36);
    if (reinterpret_cast<U32(*)(U32)>(word1)(input) != 4294967295u) {
        word0 = input;
        input = load<U32>(input, 12);
        store<U32>(word0, 12, (input + 1u));
        word0 = load<U8>(input, 0);
        goto done2;
    }
    word0 = 4294967295u;
done2:;
    return word0;
}

// 原函式 2998
U32 indirect2998(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, frame = 0, value5 = 0, value6 = 0, word0, word1;
    U32 word4;
    frame = clientmem::pushframe(16);
repeat2:;
    if (S32(arg3) <= S32(value5)) goto done3;
    value3 = load<U32>(arg1, 12);
    word0 = value3;
    value6 = load<U32>(arg1, 16);
    if (word0 < value6) {
        store<U32>(frame, 12, 2147483647u);
        store<U32>(frame, 8, (value6 - value3));
        store<U32>(frame, 4, (arg3 - value5));
        word0 = arg2;
        word1 = value3;
        arg2 = frame + 4u;
        value3 = frame + 8u;
        word4 = load<U32>(arg2, 0);
        word4 = S32(word4) < S32(load<U32>(value3, 0));
        arg2 = word4 ? arg2 : value3;
        value3 = frame + 12u;
        word4 = load<U32>(arg2, 0);
        word4 = S32(word4) < S32(load<U32>(value3, 0));
        value3 = load<U32>((word4 ? arg2 : value3), 0u);
        arg2 = copyifnonempty(word0, word1, value3);
        store<U32>(arg1, 12, (load<U32>(arg1, 12) + value3));
        word0 = arg2 + value3;
        goto done4;
    }
    word1 = load<U32>(arg1, 0);
    word1 = load<U32>(word1, 40);
    value3 = reinterpret_cast<U32(*)(U32)>(word1)(arg1);
    word0 = value3;
    if (word0 == 4294967295u) goto done3;
    store<U8>(arg2, 0, value3);
    value3 = 1u;
    word0 = arg2 + 1u;
done4:;
    arg2 = word0;
    value5 = value3 + value5;
    goto repeat2;
done3:;
    clientmem::popframe(frame, 16);
    return value5;
}

// 原函式 3003
void indirect3003(U32 input) {
    U32 value1 = 0, word0, word1;
    input = load<U32>(6472596u, 0);
    if (!input) goto done2;
    value1 = load<U32>(input, 4);
    store<U32>(input, 4, (value1 - 1u));
    if (value1) goto done2;
    word0 = input;
    word1 = load<U32>(input, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(input);
done2:;
}

// 原函式 3022
void indirect3022(U32 input) {
    U32 word0, word1;
    if (input) {
        word0 = input;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
    }
}

// 原函式 3032
U32 indirect3032(U32 input) {
    U32 word2;
    word2 = clientstate::callochook::get();
    input = reinterpret_cast<U32(*)(U32, U32)>(word2)(1u, 1088u);
    if (!input) {
        sdlerror(363739u, 0u);
        return input;
    }
    clientstate::allocations::set((clientstate::allocations::get() + 1u));
    strings1923(414962u);
    store<U32>(input, 280, 1495u);
    store<U32>(input, 32, 1496u);
    store<U32>(input, 24, 1497u);
    store<U32>(input, 20, 1498u);
    store<U32>(input, 8, 1499u);
    store<U32>(input, 4, 1500u);
    store<U32>(input, 152, 1501u);
    store<U32>(input, 56, 1502u);
    store<U32>(input, 44, 1503u);
    store<U32>(input, 36, 1504u);
    store<U32>(input, 228, 1505u);
    store<U32>(input, 224, 1506u);
    store<U32>(input, 220, 1507u);
    store<U32>(input, 216, 1508u);
    store<U32>(input, 208, 1509u);
    store<U32>(input, 204, 1510u);
    store<U32>(input, 200, 1511u);
    store<U32>(input, 196, 1512u);
    store<U32>(input, 192, 1513u);
    store<U32>(input, 164, 1514u);
    store<U32>(input, 160, 1515u);
    store<U32>(input, 156, 1516u);
    store<U32>(input, 120, 1517u);
    store<U32>(input, 1084, 1518u);
    store<U32>(input, 212, 1519u);
    return input;
}

// 原函式 3043
U32 indirect3043(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value6 = 0;
    F32 floored;
    F32 roundedup;
    F32 floored2;
    F32 roundedup2;
    U32 value7 = 0, value8 = 0, word0, word2;
    arg1 = stackptr + 4294967232u;
    stackptr = arg1;
    value4 = F32(load<F64>(arg2, 80));
    switch (load<U32>(arg2, 96)) {
        case 0: goto done5;
        case 1: goto done4;
        case 2: goto done3;
        default: goto done2;
    }
done5:;
    value4 = value4 / 100.0f;
    goto done2;
done4:;
    value4 = value4 / 3.0f;
    goto done2;
done3:;
    value4 = value4 * 80.0f;
done2:;
    value6 = F32(load<F64>(arg2, 72));
    arg2 = load<U32>(arg3, 4);
    if (!arg2) goto done6;
    arg3 = load<U32>(6567768u, 0);
    if (arg3 == arg2) goto done6;
    if (!arg3) goto done7;
    value7 = load<U32>(arg3, 48);
    if (!(value7 & 1024u)) goto done7;
    store<U32>(arg3, 48, (value7 & 4294966271u));
    value7 = load<U32>(6563512u, 0);
    if (value7) {
        if ((U32(load<U8>(value7, 0)) & 1u)) goto done7;
    }
    store<U64>(arg1, 24, 0ull);
    store<U8>(arg1, 20, 11u);
    store<U32>(arg1, 8, 512u);
    store<U32>(arg1, 16, load<U32>(arg3, 4));
    word0 = pushevent((arg1 + 8u));
done7:;
    store<U32>(6567768u, 0, arg2);
    store<U32>(6567804u, 0, 0u);
    arg3 = load<U32>(arg2, 48);
    if ((arg3 & 1024u)) goto done9;
    store<U32>(arg2, 48, (arg3 | 1024u));
    arg3 = load<U32>(6568176u, 0);
    value7 = load<U32>(arg3, 168);
    if (value7) {
        reinterpret_cast<void(*)(U32, U32)>(value7)(arg3, arg2);
    }
    arg3 = load<U32>(6563512u, 0);
    if (arg3) {
        if ((U32(load<U8>(arg3, 0)) & 1u)) goto done9;
    }
    store<U64>(arg1, 24, 0ull);
    store<U8>(arg1, 20, 10u);
    store<U32>(arg1, 8, 512u);
    store<U32>(arg1, 16, load<U32>(arg2, 4));
    word0 = pushevent((arg1 + 8u));
done9:;
    arg2 = load<U32>(6567732u, 0);
    word2 = load<U32>(6567768u, 0);
    arg3 = load<U32>((word2 ? 6567888u : 6567884u), 0u);
    if (!arg3) goto done12;
    if (!load<U32>(6567892u, 0)) goto done12;
    if (load<U32>(6567808u, 0)) goto done12;
    if (!arg2) goto done6;
    word0 = reinterpret_cast<U32(*)(U32)>(arg2)(arg3);
    goto done6;
done12:;
    if (!arg2) goto done6;
    word0 = reinterpret_cast<U32(*)(U32)>(arg2)(0u);
done6:;
    if (U32(value6 == 0.0f) & U32(value4 == 0.0f)) goto done13;
    if (value6 > 0.0f) {
        value3 = load<F32>(6567796u, 0);
        if (!U32(value3 < 0.0f)) goto done14;
        value3 = 0.0f;
        goto done14;
    }
    value3 = load<F32>(6567796u, 0);
    value3 = U32(value6 < 0.0f) ? (U32(value3 > 0.0f) ? 0.0f : value3) : value3;
done14:;
    value3 = value3 + value6;
    if (value3 > 0.0f) {
        floored = __builtin_floorf(value3);
        if (!U32(__builtin_fabsf(floored) < 2147483648.0f)) goto done17;
        word0 = __builtin_wasm_trunc_s_i32_f32(floored);
        goto done16;
    }
    word0 = 0u;
    if (!U32(value3 < 0.0f)) goto done16;
    roundedup = __builtin_ceilf(value3);
    if (!U32(__builtin_fabsf(roundedup) < 2147483648.0f)) goto done17;
    word0 = __builtin_wasm_trunc_s_i32_f32(roundedup);
    goto done16;
done17:;
    word0 = 2147483648u;
done16:;
    arg2 = word0;
    store<F32>(6567796u, 0, (value3 - F32(S32(arg2))));
    if (value4 < 0.0f) {
        value3 = load<F32>(6567800u, 0);
        if (!U32(value3 < 0.0f)) goto done19;
        value3 = 0.0f;
        goto done19;
    }
    value3 = load<F32>(6567800u, 0);
    value3 = U32(value4 > 0.0f) ? (U32(value3 > 0.0f) ? 0.0f : value3) : value3;
done19:;
    value3 = value3 - value4;
    if (value3 > 0.0f) {
        floored2 = __builtin_floorf(value3);
        if (!U32(__builtin_fabsf(floored2) < 2147483648.0f)) goto done22;
        word0 = __builtin_wasm_trunc_s_i32_f32(floored2);
        goto done21;
    }
    word0 = 0u;
    if (!U32(value3 < 0.0f)) goto done21;
    roundedup2 = __builtin_ceilf(value3);
    if (!U32(__builtin_fabsf(roundedup2) < 2147483648.0f)) goto done22;
    word0 = __builtin_wasm_trunc_s_i32_f32(roundedup2);
    goto done21;
done22:;
    word0 = 2147483648u;
done21:;
    arg3 = word0;
    value7 = 0u;
    store<F32>(6567800u, 0, (value3 - F32(S32(arg3))));
    value8 = load<U32>(6563520u, 0);
    if (value8) {
        if ((U32(load<U8>(value8, 0)) & 8u)) goto done13;
    }
    store<U32>(arg1, 8, 1027u);
    value8 = load<U32>(6567768u, 0);
    if (value8) {
        value7 = load<U32>(value8, 4);
    }
    store<F32>(arg1, 40, (-value4));
    store<F32>(arg1, 36, value6);
    store<U32>(arg1, 28, arg3);
    store<U32>(arg1, 24, arg2);
    store<U32>(arg1, 20, 0u);
    store<U32>(arg1, 16, value7);
    store<U32>(arg1, 32, 0u);
    word0 = pushevent((arg1 + 8u));
done13:;
    arg2 = 0u;
    arg3 = load<U32>(6563520u, 0);
    if (arg3) {
        if ((U32(load<U8>(arg3, 0)) & 8u)) goto done26;
    }
    arg2 = 1u;
done26:;
    clientmem::popframe(arg1, 64);
    return arg2;
}

// 原函式 3049
U32 indirect3049(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1, word2;
    if (input <= 11u) {
        word2 = clientstate::callochook::get();
        value1 = reinterpret_cast<U32(*)(U32, U32)>(word2)(1u, 8u);
        if (value1) {
            clientstate::allocations::set((clientstate::allocations::get() + 1u));
            word2 = clientstate::callochook::get();
            value2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(1u, 8u);
            if (!value2) {
                sdlerror(363739u, 0u);
                word0 = value1;
                word1 = clientstate::freehook::get();
                reinterpret_cast<void(*)(U32)>(word1)(word0);
                clientstate::allocations::set((clientstate::allocations::get() - 1u));
                return 0u;
            }
            clientstate::allocations::set((clientstate::allocations::get() + 1u));
            store<U32>(value2, 4, 0u);
            store<U32>(value2, 0, (load<U32>(((input << 2) + 4575808u), 0u)));
            store<U32>(value1, 4, value2);
            return value1;
        }
        sdlerror(363739u, 0u);
    }
    return 0u;
}

// 原函式 3051
void indirect3051(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    if (input) {
        value1 = load<U32>(input, 4);
        if (!value1) goto done3;
        if (!load<U32>(value1, 4)) goto done4;
        value2 = load<U32>(value1, 0);
        if (!value2) goto done4;
        word0 = value2;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
        value1 = load<U32>(input, 4);
        if (!value1) goto done3;
    done4:;
        word0 = value1;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
    done3:;
        word0 = input;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
    }
}

// 原函式 3061
U32 indirect3061(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, word0, word1, word2;
    value3 = stackptr + 4294967232u;
    stackptr = value3;
    value4 = load<U32>(arg1, 1076);
    if (!value4) {
        sdlerror(399542u, 0u);
        goto done3;
    }
    value2 = 4294967295u;
    if (S32(arg2) < 0) {
        sdlerror(399702u, 0u);
        goto done2;
    }
    word0 = load<U32>(value4, 8);
    word2 = load<U32>(value4, 100);
    value2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(word0, arg2);
    arg1 = load<U32>(arg1, 1076);
    if (value2 == 1u) {
        store<U32>(arg1, 16, arg2);
        value2 = 0u;
        goto done2;
    }
    value2 = 4601969u;
    word0 = load<U32>(arg1, 128);
    arg1 = reinterpret_cast<U32(*)()>(word0)();
    arg2 = arg1 - 12288u;
    if (arg2 <= 14u) {
        value2 = load<U32>(((arg2 << 2) + 4575748u), 0u);
    }
    word0 = value3;
    if (load<U8>(value2, 0)) {
        word1 = value2;
        goto done8;
    }
    store<U32>(value3, 16, arg1);
    arg1 = value3 + 32u;
    recordwriters473(arg1, 32u, 365050u, (value3 + 16u));
    word1 = arg1;
done8:;
    store<U32>(word0, 8, word1);
    store<U32>(value3, 4, 385700u);
    store<U32>(value3, 0, 385664u);
    sdlerror(425899u, value3);
done3:;
    value2 = 4294967295u;
done2:;
    clientmem::popframe(value3, 64);
    return value2;
}

// 原函式 3062
void indirect3062(U32 arg1, U32 arg2) {
    U32 word0, word2;
    if (!arg2) goto done2;
    arg1 = load<U32>(arg1, 1076);
    if (!arg1) goto done2;
    word0 = load<U32>(arg1, 8);
    word2 = load<U32>(arg1, 76);
    word0 = reinterpret_cast<U32(*)(U32, U32)>(word2)(word0, arg2);
done2:;
}

// 原函式 3063
void indirect3063(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    value1 = load<U32>(input, 1076);
    if (value1) {
        value2 = load<U32>(value1, 8);
        if (value2) {
            word1 = load<U32>(value1, 60);
            word0 = reinterpret_cast<U32(*)(U32)>(word1)(value2);
            value1 = load<U32>(input, 1076);
            store<U32>(value1, 8, 0u);
        }
        value2 = load<U32>(value1, 4);
        if (value2) {
            recordwriters1757(value2);
            value1 = load<U32>(input, 1076);
            store<U32>(value1, 4, 0u);
        }
        value2 = load<U32>(value1, 0);
        if (value2) {
            recordwriters1757(value2);
            value1 = load<U32>(input, 1076);
            store<U32>(value1, 0, 0u);
        }
        word0 = value1;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
        store<U32>(input, 1076, 0u);
    }
}

// 原函式 3064
U32 indirect3064(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0;
    value2 = load<U32>(arg1, 1076);
    arg1 = load<U32>(value2, 64);
    word0 = load<U32>(value2, 28);
    if ((word0 | (load<U32>(value2, 24) << 16)) >= 65541u) {
        if (!arg1) {
            value2 = 0u;
            goto done3;
        }
        value2 = reinterpret_cast<U32(*)(U32)>(arg1)(arg2);
        goto done3;
    }
    value2 = 0u;
    if (!arg1) goto done3;
    arg1 = reinterpret_cast<U32(*)(U32)>(arg1)(arg2);
    if (!arg1) {
    done3:;
        arg1 = value2;
    }
    return arg1;
}

// 原函式 3069
U32 indirect3069(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, word0, word1;
    F32 value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    value4 = stackptr + 4294967232u;
    stackptr = value4;
    arg1 = 0u;
    arg3 = load<U32>(6567940u, 0);
    if (!arg3) goto done2;
    arg2 = load<U32>(arg2, 1300);
    word0 = arg2;
    if (word0 != load<U32>(arg3, 0)) {
        do {
            arg1 = arg3;
            arg3 = load<U32>(arg1, 1320);
            if (!arg3) goto done2;
        } while (load<U32>(arg3, 0) != arg2);
    }
    arg2 = load<U32>(arg3, 16);
    if (arg2) {
        store<U32>(arg2, 132, 0u);
    }
    arg2 = load<U32>(arg3, 1320);
    if (arg1) {
        store<U32>(arg1, 1320, arg2);
        goto done6;
    }
    store<U32>(6567940u, 0, arg2);
done6:;
    if (load<U32>(6567936u, 0) == arg3) {
        store<U32>(6567936u, 0, arg1);
    }
    store<U32>(6567928u, 0, (load<U32>(6567928u, 0) - 1u));
    value9 = load<U32>(arg3, 12);
    arg2 = load<U32>(6564620u, 0);
    word0 = arg2;
    if (!word0) goto done9;
    do {
        if (value9 == load<U32>(arg2, 0)) {
            value3 = load<U32>(arg2, 36);
            if (S32(value3) > 0) {
                arg1 = 0u;
                do {
                    value5 = load<U32>(arg2, 40) + (arg1 * 24u);
                    word0 = value5;
                    if (load<U32>(word0, 8)) {
                        recordwriters1791(arg2, (arg1 & 255u), U32(load<S16>(value5, 4)));
                        value3 = load<U32>(arg2, 36);
                    }
                    ++arg1;
                    word0 = arg1;
                } while (S32(word0) < S32(value3));
            }
            value3 = load<U32>(arg2, 60);
            if (S32(value3) > 0) {
                arg1 = 0u;
                do {
                    store<U32>(value4, 8, 1540u);
                    value5 = arg1 & 255u;
                    word1 = value5;
                    if (S32(value3) <= S32(word1)) goto done17;
                    value3 = load<U32>(arg2, 64) + value5;
                    if (!load<U8>(value3, 0)) goto done17;
                    store<U8>(value3, 0, 0u);
                    value3 = load<U32>(value4, 8);
                    value5 = load<U32>((((value3 >> 6) & 1020u) + 6563504u), 0u);
                    if (value5) {
                        if ((((load<U32>((value5 + ((value3 >> 3) & 28u)), 0u)) >> (value3 & 31)) & 1u)) goto done17;
                    }
                    value3 = load<U32>(arg2, 0);
                    store<U8>(value4, 21, 0u);
                    store<U8>(value4, 20, arg1);
                    store<U32>(value4, 16, value3);
                    word0 = pushevent((value4 + 8u));
                done17:;
                    ++arg1;
                    word0 = arg1;
                    value3 = load<U32>(arg2, 60);
                    word1 = value3;
                } while (S32(word0) < S32(word1));
            }
            value3 = load<U32>(arg2, 44);
            if (S32(value3) > 0) {
                arg1 = 0u;
                do {
                    value5 = arg1 & 255u;
                    word1 = value5;
                    if (S32(value3) <= S32(word1)) goto done21;
                    value3 = load<U32>(arg2, 48) + value5;
                    if (!load<U8>(value3, 0)) goto done21;
                    store<U8>(value3, 0, 0u);
                    value3 = load<U32>(6563528u, 0);
                    if (value3) {
                        if ((U32(load<U8>(value3, 0)) & 4u)) goto done21;
                    }
                    store<U32>(value4, 8, 1538u);
                    value3 = load<U32>(arg2, 0);
                    store<U8>(value4, 21, 0u);
                    store<U8>(value4, 20, arg1);
                    store<U32>(value4, 16, value3);
                    word0 = pushevent((value4 + 8u));
                done21:;
                    ++arg1;
                    word0 = arg1;
                    value3 = load<U32>(arg2, 44);
                    word1 = value3;
                } while (S32(word0) < S32(word1));
            }
            value3 = load<U32>(arg2, 68);
            if (S32(value3) > 0) {
                value5 = 0u;
                do {
                    arg1 = 0u;
                    value8 = value5 << 3;
                    value10 = value8 + load<U32>(arg2, 72);
                    value6 = load<U32>(value10, 0);
                    if (S32(value6) > 0) {
                        do {
                            if (S32(load<U32>(arg2, 68)) <= S32(value5)) goto done27;
                            value3 = load<U32>(arg2, 72) + value8;
                            if (S32(load<U32>(value3, 0)) <= S32(arg1)) goto done27;
                            value11 = 0.0f;
                            value3 = load<U32>(value3, 4) + (arg1 << 4);
                            value13 = load<F32>(value3, 8);
                            value12 = 0.0f;
                            value14 = load<F32>(value3, 4);
                            if (value14 < 0.0f) goto done28;
                            value12 = value14;
                            if (!U32(value12 > 1.0f)) goto done28;
                            value12 = 1.0f;
                        done28:;
                            if (value13 < 0.0f) goto done29;
                            value11 = value13;
                            if (!U32(value11 > 1.0f)) goto done29;
                            value11 = 1.0f;
                        done29:;
                            if (!load<U8>(value3, 0)) goto done27;
                            store<U8>(value3, 0, 0u);
                            store<F32>(value3, 4, value12);
                            store<F32>(value3, 8, value11);
                            store<U32>(value3, 12, 0u);
                            value3 = load<U32>(6563528u, 0);
                            if (!value3) goto branch30;
                            if ((U32(load<U8>(value3, 11)) & 1u)) goto done27;
                        branch30:;
                            store<U32>(value4, 8, 1624u);
                            value3 = load<U32>(arg2, 0);
                            store<U32>(value4, 36, 0u);
                            store<F32>(value4, 32, value11);
                            store<F32>(value4, 28, value12);
                            store<U32>(value4, 24, arg1);
                            store<U32>(value4, 20, value5);
                            store<U32>(value4, 16, value3);
                            word0 = pushevent((value4 + 8u));
                            value6 = load<U32>(value10, 0);
                        done27:;
                            ++arg1;
                            word0 = arg1;
                        } while (S32(word0) < S32(value6));
                        value3 = load<U32>(arg2, 68);
                    }
                    ++value5;
                    word0 = value5;
                } while (S32(word0) < S32(value3));
            }
            store<U32>(arg2, 112, 0u);
            goto done9;
        }
        ++value7;
        arg2 = load<U32>(arg2, 140);
    } while (arg2);
done9:;
    store<U64>(value4, 56, 0ull);
    store<U64>(value4, 48, 0ull);
    store<U64>(value4, 40, 0ull);
    store<U64>(value4, 32, 0ull);
    store<U64>(value4, 24, 0ull);
    store<U64>(value4, 16, 0ull);
    store<U64>(value4, 8, 0ull);
    store<U32>(value4, 8, 1542u);
    arg1 = load<U32>(6563528u, 0);
    if (arg1) {
        if ((U32(load<U8>(arg1, 0)) & 64u)) goto done31;
    }
    store<U32>(value4, 16, value9);
    word0 = pushevent((value4 + 8u));
done31:;
    arg1 = 0u;
    value3 = stackptr;
    value10 = value3;
    word0 = value10;
    if (!load<U32>(4611612u, 0)) goto done33;
    arg2 = load<U32>(4611624u, 0);
    word0 = arg2;
    if (!word0) goto done33;
    do {
        arg1 = U32(arg1 + U32(load<U32>(arg2, 0) == 1541u));
        arg2 = load<U32>(arg2, 72);
    } while (arg2);
    if (S32(arg1) <= 0) goto done33;
    value5 = arg1 * 56u;
    word0 = value5;
    if (word0 <= 127u) {
        value3 = value3 - ((value5 + 15u) & 4294967280u);
        stackptr = value3;
        goto done35;
    }
    word1 = clientstate::allocatehook::get();
    value3 = reinterpret_cast<U32(*)(U32)>(word1)(value5);
    if (!value3) goto done33;
    clientstate::allocations::set((clientstate::allocations::get() + 1u));
done35:;
    arg2 = 0u;
    arg1 = indirect815(value3, arg1, 2u, 1541u, 1541u, 0u);
    word0 = arg1;
    if (S32(word0) > 0) {
        do {
            value6 = value3 + (arg2 * 56u);
            value8 = load<U32>(value6, 8);
            if (S32(value8) < S32(value7)) goto done39;
            if (value7 == value8) {
                word0 = value6;
                value6 = arg2 + 1u;
                word0 = buffers447(word0, (value3 + (value6 * 56u)), ((arg1 - value6) * 56u));
                --arg2;
                --arg1;
                goto done39;
            }
            store<U32>(value6, 8, (value8 - 1u));
        done39:;
            ++arg2;
            word0 = arg2;
        } while (S32(word0) < S32(arg1));
    }
    word0 = indirect815(value3, arg1, 0u, 0u, 0u, 0u);
    if (value5 < 128u) goto done33;
    word0 = value3;
    word1 = clientstate::freehook::get();
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    clientstate::allocations::set((clientstate::allocations::get() - 1u));
done33:;
    stackptr = value10;
    arg1 = 0u;
    arg2 = load<U32>(6564632u, 0);
    word0 = arg2;
    if (S32(word0) <= 0) goto done42;
    value7 = load<U32>(6564628u, 0);
    do {
        if ((load<U32>((value7 + (arg1 << 2)), 0u)) == value9) goto done42;
        ++arg1;
        word0 = arg1;
    } while (word0 != arg2);
    goto done41;
done42:;
    arg1 = U32(arg1 == arg2) ? 4294967295u : arg1;
    word0 = arg1;
    if (S32(word0) < 0) goto done41;
    store<U32>((load<U32>(6564628u, 0) + (arg1 << 2)), 0u, 4294967295u);
done41:;
    arg1 = load<U32>(arg3, 4);
    if (arg1) {
        word0 = arg1;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
    }
    arg1 = load<U32>(arg3, 8);
    if (arg1) {
        word0 = arg1;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
    }
    word0 = arg3;
    word1 = clientstate::freehook::get();
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    clientstate::allocations::set((clientstate::allocations::get() - 1u));
done2:;
    clientmem::popframe(value4, 64);
    return 1u;
}

// 原函式 3072
U32 indirect3072(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 value10 = 0, value11 = 0, value12 = 0, word0, word1, word2;
    value7 = load<U32>(arg3, 0) & 2u;
    if (value7) {
        word0 = arg3;
        value4 = load<U32>(arg3, 28);
        if (value4) {
            word1 = value4;
            goto done3;
        }
        indirect814(arg3);
        store<U32>(arg3, 0, (load<U32>(arg3, 0) | 2u));
        word1 = load<U32>(arg3, 28);
    done3:;
        store<U32>(word0, 28, (word1 + 1u));
    }
    value8 = load<U32>(arg1, 0) & 2u;
    if (value8) {
        word0 = arg1;
        value4 = load<U32>(arg1, 28);
        if (value4) {
            word1 = value4;
            goto done5;
        }
        indirect814(arg1);
        store<U32>(arg1, 0, (load<U32>(arg1, 0) | 2u));
        word1 = load<U32>(arg1, 28);
    done5:;
        store<U32>(word0, 28, (word1 + 1u));
    }
    if (!arg2) goto done6;
    value5 = load<U32>(arg2, 8);
    if (S32(value5) <= 0) goto done6;
    value9 = load<U32>(arg2, 12);
    if (S32(value9) <= 0) goto done6;
    value4 = load<U32>(arg1, 52);
    word0 = load<U32>(value4, 56);
    value6 = U32(load<U8>(word0, 9));
    value10 = U32(load<U16>(arg2, 0));
    value11 = load<U32>(arg1, 20);
    value12 = U32(load<U16>(arg2, 4));
    arg2 = load<U32>(arg1, 16);
    store<U32>(value4, 28, arg2);
    store<U32>(value4, 24, value9);
    store<U32>(value4, 20, value5);
    store<U32>(value4, 32, (arg2 - (value5 * value6)));
    store<U32>(value4, 16, ((value11 + (arg2 * value12)) + (value6 * value10)));
    word1 = load<U32>(arg3, 20);
    arg2 = load<U32>(arg3, 16);
    word1 = word1 + (arg2 * U32(load<U16>(arg4, 4)));
    word2 = load<U32>(value4, 60);
    value5 = load<U8>(word2, 9);
    store<U32>(value4, 36, (word1 + (value5 * U32(load<U16>(arg4, 0)))));
    value6 = load<U32>(arg4, 8);
    store<U32>(value4, 40, value6);
    store<U32>(value4, 44, load<U32>(arg4, 12));
    store<U32>(value4, 52, (arg2 - (value5 * value6)));
    store<U32>(value4, 48, arg2);
    word0 = value4 + 16u;
    word1 = load<U32>(value4, 12);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
done6:;
    if (!value7) goto done7;
    arg2 = load<U32>(arg3, 28);
    if (!arg2) goto done7;
    store<U32>(arg3, 28, (arg2 - 1u));
    if (S32(arg2) > 1) goto done7;
    arg2 = load<U32>(arg3, 0);
    if (!(arg2 & 2u)) goto done7;
    store<U32>(arg3, 0, (arg2 & 4294967293u));
    word0 = indirect866(arg3);
done7:;
    if (!value8) goto done8;
    arg2 = load<U32>(arg1, 28);
    if (!arg2) goto done8;
    store<U32>(arg1, 28, (arg2 - 1u));
    if (S32(arg2) > 1) goto done8;
    arg2 = load<U32>(arg1, 0);
    if (!(arg2 & 2u)) goto done8;
    store<U32>(arg1, 0, (arg2 & 4294967293u));
    word0 = indirect866(arg1);
done8:;
    return 0u;
}

// 原函式 3239
void indirect3239(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, frame = 0, value5 = 0, value6 = 0;
    U32 word0, word1, word2;
    U64 value7 = 0;
    frame = clientmem::pushframe(32);
    value1 = load<U8>(input, 252);
    if (value1 != 255u) {
        word0 = frame + 8u;
        word1 = input + 208u;
        word2 = load<U32>(((value1 << 2) + 4554128u), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    }
    store<U8>(input, 252, 255u);
    store<U32>(input, 196, 0u);
    freeblock(load<U32>(input, 204));
    owners1013(load<U32>(input, 156), (input + 148u));
    store<U32>(input, 184, 0u);
    freeblock(load<U32>(input, 192));
    value3 = load<U32>(input, 180);
    value5 = load<U32>(input, 172);
    if (value5) {
        value1 = value3;
        value6 = value5 & 3u;
        if (value6) {
            do {
                store<U32>(value1, 0, 0u);
                freeblock(load<U32>(value1, 8));
                value1 = value1 + 12u;
                ++value2;
                word0 = value2;
            } while (word0 != value6);
        }
        if (((value5 - 1u) & 1073741823u) >= 3u) {
            value2 = value3 + (value5 * 12u);
            do {
                store<U32>(value1, 0, 0u);
                freeblock(load<U32>(value1, 8));
                store<U32>(value1, 12, 0u);
                freeblock(load<U32>(value1, 20));
                store<U32>(value1, 24, 0u);
                freeblock(load<U32>(value1, 32));
                store<U32>(value1, 36, 0u);
                freeblock(load<U32>(value1, 44));
                value1 = value1 + 48u;
                word0 = value1;
            } while (word0 != value2);
        }
        value3 = load<U32>(input, 180);
    }
    store<U32>(input, 172, 0u);
    freeblock(value3);
    store<U32>(input, 160, 0u);
    freeblock(load<U32>(input, 168));
    store<U32>(input, 148, 0u);
    freeblock(load<U32>(input, 156));
    store<U32>(input, 132, 0u);
    freeblock(load<U32>(input, 140));
    word0 = browserhooks398((input + 80u));
    store<U32>(input, 48, 0u);
    freeblock(load<U32>(input, 56));
    if (load<U32>(input, 36)) {
        freeblock(load<U32>(input, 24));
        store<U32>(input, 44, 0u);
        store<U32>(input, 36, 0u);
        store<U64>(input, 28, 0ull);
        store<U32>(input, 24, 4554112u);
    }
    value2 = load<U32>(input, 20);
    value3 = load<U32>(input, 12);
    if (value3) {
        value7 = load<U64>(4554192u, 0);
        value1 = value2;
        if (value3 & 1u) {
            value1 = load<U8>(value2, 920);
            if (value1 != 255u) {
                store<U64>(frame, 24, value7);
                word0 = frame + 16u;
                word1 = value2;
                word2 = load<U32>(((frame + 24u) + (value1 << 2)), 0u);
                reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
            }
            store<U8>(value2, 920, 255u);
            value1 = value2 + 924u;
        }
        if ((value3 - 1u) & 1073741823u) {
            value2 = value2 + (value3 * 924u);
            do {
                value3 = load<U8>(value1, 920);
                if (value3 != 255u) {
                    store<U64>(frame, 24, value7);
                    word0 = frame + 16u;
                    word1 = value1;
                    word2 = load<U32>(((frame + 24u) + (value3 << 2)), 0u);
                    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                }
                store<U8>(value1, 920, 255u);
                value3 = load<U8>((value1 + 1844u), 0u);
                if (value3 != 255u) {
                    store<U64>(frame, 24, value7);
                    word0 = frame + 16u;
                    word1 = value1 + 924u;
                    word2 = load<U32>(((frame + 24u) + (value3 << 2)), 0u);
                    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                }
                store<U8>(value1, 1844, 255u);
                value1 = value1 + 1848u;
                word0 = value1;
            } while (word0 != value2);
        }
        value2 = load<U32>(input, 20);
    }
    store<U32>(input, 12, 0u);
    freeblock(value2);
    clientmem::popframe(frame, 32);
}

// 原函式 3254
U64 indirect3254(U32 input) {
    U64 value1 = 0, value2 = 0, wide0;
    U32 word3;
    word3 = load<U32>(input, 4);
    value1 = reinterpret_cast<U64(*)(U32, U64, U32)>(word3)(input, 0ull, 1u);
    if (S64(value1) < S64(0ull)) {
        return 18446744073709551615ull;
    }
    word3 = load<U32>(input, 4);
    value2 = reinterpret_cast<U64(*)(U32, U64, U32)>(word3)(input, 0ull, 2u);
    word3 = load<U32>(input, 4);
    wide0 = reinterpret_cast<U64(*)(U32, U64, U32)>(word3)(input, value1, 0u);
    return value2;
}

// 原函式 3257
U32 indirect3257(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, word0, word1;
    U32 word3;
    value5 = arg2;
    value4 = load<U32>(arg1, 28);
    word0 = load<U32>(value4, 76);
    value6 = arg3 * arg4;
    arg2 = load<U32>(value4, 72);
    store<U32>(value4, 72, ((arg2 - 1u) | arg2));
    arg2 = load<U32>(value4, 4);
    word0 = arg2;
    value7 = load<U32>(value4, 8);
    if (word0 == value7) {
        word0 = value6;
        goto done4;
    }
    word1 = arg2;
    arg2 = value7 - arg2;
    arg2 = U32(arg2 < value6) ? arg2 : value6;
    word0 = copymemory(value5, word1, arg2);
    store<U32>(value4, 4, (load<U32>(value4, 4) + arg2));
    value5 = arg2 + value5;
    word0 = value6 - arg2;
done4:;
    arg2 = word0;
    if (!(!word0)) {
        do {
            if (!indirect1334(value4)) {
                word3 = load<U32>(value4, 32);
                value7 = reinterpret_cast<U32(*)(U32, U32, U32)>(word3)(value4, value5, arg2);
                if (value7) goto done7;
            }
            word0 = udiv((value6 - arg2), arg3);
            goto done3;
        done7:;
            value5 = value5 + value7;
            arg2 = arg2 - value7;
        } while (arg2);
    }
    word0 = arg3 ? arg4 : 0u;
done3:;
    arg2 = word0;
    if (word0) goto done2;
    arg1 = load<U32>(arg1, 28);
    if (S32(load<U32>(arg1, 76)) < 0) {
        word0 = load<U32>(arg1, 0);
        goto done9;
    }
    word0 = load<U32>(arg1, 0);
done9:;
    if (!((word0 >> 5) & 1u)) goto done2;
    sdlerror(384932u, 0u);
done2:;
    return arg2;
}

// 原函式 3259
U32 indirect3259(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U32 word1;
    if (!input) {
        return 0u;
    }
    word0 = 0u;
    if (!load<U32>(input, 24)) goto done3;
    value1 = load<U32>(input, 28);
    word0 = load<U32>(value1, 76);
    value4 = indirect1126(value1);
    word1 = load<U32>(value1, 12);
    value5 = reinterpret_cast<U32(*)(U32)>(word1)(value1);
    if (!(U32(load<U8>(value1, 0)) & 1u)) {
        value2 = load<U32>(value1, 52);
        if (value2) {
            store<U32>(value2, 56, load<U32>(value1, 56));
        }
        value3 = load<U32>(value1, 56);
        if (value3) {
            store<U32>(value3, 52, value2);
        }
        if (value1 == load<U32>(6568832u, 0)) {
            store<U32>(6568832u, 0, value3);
        }
        freeblock(load<U32>(value1, 96));
        freeblock(value1);
    }
    word0 = 0u;
    if (!(value4 | value5)) goto done3;
    sdlerror(384876u, 0u);
    word0 = 4294967295u;
done3:;
    value1 = word0;
    word0 = input;
    word1 = clientstate::freehook::get();
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    clientstate::allocations::set((clientstate::allocations::get() - 1u));
    return value1;
}

// 原函式 3267
void indirect3267(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(16);
    value2 = load<U8>(arg2, 36);
    if (value2 != 255u) {
        word0 = arg1 + 8u;
        word1 = arg2 + 16u;
        word2 = load<U32>(((value2 << 2) + 4554180u), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    }
    store<U8>(arg2, 36, 255u);
    clientmem::popframe(arg1, 16);
}

// 原函式 3272
U32 indirect3272(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, frame = 0, word0, word1;
    U32 word2;
    frame = clientmem::pushframe(16);
    value2 = load<U32>(arg1, 68);
    if (arg2) {
        if (!load<U32>(arg1, 100)) goto done2;
    }
    arg2 = value2 ? 416095u : 416846u;
    if (load<U8>(arg2, 0)) {
        word0 = readenv(arg2);
        goto done4;
    }
    word0 = 0u;
done4:;
    arg2 = word0;
    arg2 = arg2 ? word0 : (value2 ? 365514u : 365501u);
done2:;
    value3 = readenv(413979u);
    word1 = clientstate::allocatehook::get();
    value4 = reinterpret_cast<U32(*)(U32)>(word1)(12u);
    if (!value4) {
        store<U32>(arg1, 96, 0u);
        sdlerror(363739u, 0u);
        value4 = 4294967295u;
        goto done5;
    }
    clientstate::allocations::set((clientstate::allocations::get() + 1u));
    store<U32>(arg1, 96, value4);
    store<U32>(value4, 8, 0u);
    store<U64>(value4, 0, 0ull);
    if (value3) {
        word0 = recordreaders695(value3);
        goto done7;
    }
    word0 = U32(load<U16>(arg1, 12)) * 1000u;
    word1 = load<U32>(arg1, 4);
    word0 = sdiv<S32>(word0, word1);
done7:;
    store<U32>(load<U32>(arg1, 96), 4u, word0);
    value3 = browserhooks1346(arg2, (value2 ? 401654u : 401650u));
    store<U32>(load<U32>(arg1, 96), 0u, value3);
    value4 = 4294967295u;
    if (!value3) goto done5;
    value3 = 384549u;
    if (!value2) {
        value2 = load<U32>(arg1, 16);
        word1 = clientstate::allocatehook::get();
        value2 = reinterpret_cast<U32(*)(U32)>(word1)((value2 ? value2 : 1u));
        if (!value2) {
            store<U32>(load<U32>(arg1, 96), 8u, 0u);
            sdlerror(363739u, 0u);
            goto done5;
        }
        clientstate::allocations::set((clientstate::allocations::get() + 1u));
        store<U32>(load<U32>(arg1, 96), 8u, value2);
        word1 = load<U8>(arg1, 11);
        word2 = load<U32>(arg1, 16);
        word0 = fillmemory(value2, word1, word2);
        value3 = 381486u;
    }
    value4 = 0u;
    recordwriters1799(428099u, 0u);
    store<U32>(frame, 4, arg2);
    store<U32>(frame, 0, value3);
    recordwriters1799(427872u, frame);
done5:;
    clientmem::popframe(frame, 16);
    return value4;
}

// 原函式 3274
void indirect3274(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, word0, word1, word3;
    U32 word4;
    value1 = stackptr + 4294967232u;
    stackptr = value1;
    value2 = load<U32>(input, 96);
    value3 = load<U32>(value2, 0);
    word1 = load<U32>(value2, 8);
    word3 = load<U32>(input, 16);
    word4 = load<U32>(value3, 12);
    word0 = reinterpret_cast<U32(*)(U32, U32, U32, U32)>(word4)(value3, word1, 1u, word3);
    if (word0 == load<U32>(input, 16)) goto done2;
    if (!load<U32>(input, 60)) goto done2;
    if (load<U32>(input, 56)) goto done2;
    word0 = input;
    word1 = load<U32>(6563348u, 0);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    store<U32>(input, 60, 0u);
    word0 = input;
    word1 = load<U32>(6563352u, 0);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    value2 = load<U32>(6563572u, 0);
    if (value2) {
        if ((U32(load<U8>(value2, 0)) & 2u)) goto done2;
    }
    store<U64>(value1, 56, 0ull);
    store<U64>(value1, 48, 0ull);
    store<U64>(value1, 40, 0ull);
    store<U64>(value1, 32, 0ull);
    store<U64>(value1, 24, 0ull);
    store<U64>(value1, 16, 0ull);
    store<U64>(value1, 8, 0ull);
    store<U32>(value1, 8, 4353u);
    store<U32>(value1, 16, load<U32>(input, 0));
    store<U8>(value1, 20, U32(load<U32>(input, 68) != 0u));
    word0 = pushevent((value1 + 8u));
done2:;
    clientmem::popframe(value1, 64);
}

// 原函式 3276
U32 indirect3276(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, word0, word1, word5;
    value4 = load<U32>(arg1, 96);
    strings931(load<U32>(value4, 4));
    value3 = load<U32>(value4, 0);
    if (!value3) {
        value3 = arg3;
        goto done2;
    }
    word5 = load<U32>(value3, 8);
    value3 = reinterpret_cast<U32(*)(U32, U32, U32, U32)>(word5)(value3, arg2, 1u, arg3);
    arg2 = arg2 + value3;
    value3 = arg3 - value3;
    if (S32(value3) <= 0) goto done2;
    value5 = load<U32>(value4, 0);
    word1 = load<U32>(value5, 16);
    word0 = reinterpret_cast<U32(*)(U32)>(word1)(value5);
    store<U32>(value4, 0, 0u);
done2:;
    word1 = load<U8>(arg1, 11);
    word0 = fillmemory(arg2, word1, value3);
    return arg3;
}

// 原函式 3277
void indirect3277(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    value1 = load<U32>(input, 96);
    value2 = load<U32>(value1, 0);
    if (value2) {
        word1 = load<U32>(value2, 16);
        word0 = reinterpret_cast<U32(*)(U32)>(word1)(value2);
        value1 = load<U32>(input, 96);
    }
    value2 = load<U32>(value1, 8);
    if (value2) {
        word0 = value2;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
        value1 = load<U32>(input, 96);
        if (!value1) goto done2;
    }
    word0 = value1;
    word1 = clientstate::freehook::get();
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    clientstate::allocations::set((clientstate::allocations::get() - 1u));
done2:;
}

// 原函式 3279
void indirect3279(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, frame = 0, word0, word1, word2;
    frame = clientmem::pushframe(16);
    arg1 = load<U32>(arg1, 0);
    value3 = load<U8>(arg1, 20);
    if (value3 != 255u) {
        if (value3 == 2u) {
            store<U64>(arg2, 0, load<U64>(arg3, 0));
            store<U64>(arg2, 5, load<U64>(arg3, 5));
            value3 = load<U32>(arg3, 16);
            store<U32>(arg3, 16, 0u);
            arg1 = load<U32>(arg2, 16);
            store<U32>(arg2, 16, value3);
            if (!arg1) goto done2;
            arg2 = load<U8>(arg1, 20);
            if (arg2 != 255u) {
                word0 = frame;
                word1 = arg1;
                word2 = load<U32>(((arg2 << 2) + 4554180u), 0u);
                reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
            }
            freeblock(arg1);
            goto done2;
        }
        word0 = frame + 8u;
        word1 = arg1;
        word2 = load<U32>(((value3 << 2) + 4554180u), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    }
    store<U8>(arg1, 20, 255u);
    store<U64>(arg1, 0, load<U64>(arg3, 0));
    store<U64>(arg1, 5, load<U64>(arg3, 5));
    arg2 = load<U32>(arg3, 16);
    store<U32>(arg3, 16, 0u);
    store<U8>(arg1, 20, 2u);
    store<U32>(arg1, 16, arg2);
done2:;
    clientmem::popframe(frame, 16);
}

// 原函式 3282
void indirect3282(U32 arg1, U32 arg2, U32 arg3) {
    U32 word0, word1, word2;
    arg2 = clientmem::pushframe(16);
    arg1 = load<U32>(arg1, 0);
    arg3 = load<U8>(arg1, 20);
    if (arg3 != 1u) {
        if (arg3 != 255u) {
            word0 = arg2 + 8u;
            word1 = arg1;
            word2 = load<U32>(((arg3 << 2) + 4554180u), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(arg1, 20, 1u);
    }
    clientmem::popframe(arg2, 16);
}

// 原函式 3283
U32 indirect3283(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, word0, word1;
    F32 value11 = 0;
    arg1 = clientmem::pushframe(96);
    switch ((load<U32>(arg2, 0) - 1536u)) {
        case 0: goto done4;
        case 1: goto done2;
        case 2: goto done3;
        case 3: goto done5;
        case 4: goto done5;
        case 5: goto done6;
        case 6: goto done7;
        default: goto done2;
    }
done7:;
    value3 = load<U32>(6564596u, 0);
    word0 = value3;
    if (!word0) goto done2;
    value2 = load<U32>(arg2, 8);
repeat8:;
    word1 = load<U32>(value3, 0);
    if (!(value2 == load<U32>(word1, 0))) goto branch9;
repeat10:;
    value2 = 0u;
    if (S32(load<U32>(value3, 12)) <= 0) goto done11;
repeat12:;
    value4 = load<U32>(value3, 16) + (value2 << 5);
    if (load<U32>(value4, 16) != 1u) goto done13;
    if (load<U32>(value4, 20) != value8) goto done13;
    switch ((load<U32>(value4, 0) - 1u)) {
        case 0: goto done16;
        case 1: goto done17;
        case 2: goto done15;
        default: goto done13;
    }
done17:;
    value6 = load<U32>(value3, 0);
    if (!value6) {
        sdlerror(370888u, 0u);
        word0 = 0u;
        goto done18;
    }
    value7 = load<U32>(value6, 36);
    word0 = value7;
    value9 = load<U32>(value4, 4);
    if (S32(word0) > S32(value9)) {
        word0 = load<U32>(value6, 40) + (value9 * 24u);
        word0 = load<U16>(word0, 2);
        goto done18;
    }
    store<U32>(arg1, 0, value7);
    sdlerror(375266u, arg1);
    word0 = 0u;
done18:;
    value6 = U32(S32((word0 << 16)) >> (16 & 31));
    value7 = load<U32>(value4, 12);
    word0 = value7;
    value4 = load<U32>(value4, 8);
    if (S32(word0) > S32(value4)) {
        if (S32(value4) > S32(value6)) goto done13;
        if (S32(value6) > S32(value7)) goto done13;
        word0 = S32(((sdiv<S32>((value7 - value4), 2u)) + value4)) <= S32(value6);
        goto done14;
    }
    if (S32(value6) < S32(value7)) goto done13;
    if (S32(value4) < S32(value6)) goto done13;
    word0 = S32(((sdiv<S32>((value7 - value4), 2u)) + value4)) >= S32(value6);
    goto done14;
done16:;
    value2 = load<U32>(value3, 0);
    word0 = value2;
    if (!word0) {
        sdlerror(370888u, 0u);
        goto done11;
    }
    value6 = load<U32>(value2, 60);
    word0 = value6;
    value4 = load<U32>(value4, 4);
    if (S32(word0) > S32(value4)) {
        word0 = load<U32>(value2, 64) + value4;
        word0 = load<U8>(word0, 0);
        goto done14;
    }
    store<U32>(arg1, 16, value6);
    sdlerror(373711u, (arg1 + 16u));
    goto done11;
done15:;
    value2 = load<U32>(value3, 0);
    word0 = value2;
    if (!word0) {
        sdlerror(370888u, 0u);
        word0 = 0u;
        goto done24;
    }
    value6 = load<U32>(value2, 44);
    word0 = value6;
    value7 = load<U32>(value4, 4);
    if (S32(word0) > S32(value7)) {
        word0 = load<U32>(value2, 48) + value7;
        word0 = load<U8>(word0, 0);
        goto done24;
    }
    store<U32>(arg1, 32, value6);
    sdlerror(372964u, (arg1 + 32u));
    word0 = 0u;
done24:;
    value2 = word0;
    word0 = (value2 & U32(load<U8>(value4, 8))) != 0u;
done14:;
    if (!(word0 & 255u)) goto done11;
    store<U32>(arg1, 40, 1618u);
    if (value8 == 5u) {
        value4 = recordwriters772();
        value2 = load<U32>(value3, 0);
        if (S32(((load<U32>(value3, 28) - value4) + 250u)) > 0) {
            store<U32>(value2, 120, 1u);
            goto done11;
        }
        store<U32>(value2, 120, 0u);
    }
    value2 = load<U32>(6563528u, 0);
    if (value2) {
        if ((U32(load<U8>(value2, 10)) & 4u)) goto done11;
    }
    word0 = load<U32>(value3, 0);
    value2 = load<U32>(word0, 0);
    store<U8>(arg1, 53, 0u);
    store<U8>(arg1, 52, value8);
    store<U32>(arg1, 48, value2);
    word0 = pushevent((arg1 + 40u));
    goto done11;
done13:;
    ++value2;
    word0 = value2;
    if (S32(word0) < S32(load<U32>(value3, 12))) goto repeat12;
done11:;
    ++value8;
    word0 = value8;
    if (word0 != 21u) goto repeat10;
    if (!recordwriters930(value3, 0u)) goto done30;
    value2 = load<U32>(6563528u, 0);
    if (value2) {
        if ((U32(load<U8>(value2, 10)) & 1u)) goto done30;
    }
    store<U32>(arg1, 40, 1616u);
    word0 = load<U32>(value3, 0);
    value2 = load<U32>(word0, 0);
    store<U16>(arg1, 56, 0u);
    store<U8>(arg1, 52, 0u);
    store<U32>(arg1, 48, value2);
    word0 = pushevent((arg1 + 40u));
done30:;
    if (!recordwriters930(value3, 1u)) goto done32;
    value2 = load<U32>(6563528u, 0);
    if (value2) {
        if ((U32(load<U8>(value2, 10)) & 1u)) goto done32;
    }
    store<U32>(arg1, 40, 1616u);
    word0 = load<U32>(value3, 0);
    value2 = load<U32>(word0, 0);
    store<U16>(arg1, 56, 0u);
    store<U8>(arg1, 52, 1u);
    store<U32>(arg1, 48, value2);
    word0 = pushevent((arg1 + 40u));
done32:;
    if (!recordwriters930(value3, 2u)) goto done34;
    value2 = load<U32>(6563528u, 0);
    if (value2) {
        if ((U32(load<U8>(value2, 10)) & 1u)) goto done34;
    }
    store<U32>(arg1, 40, 1616u);
    word0 = load<U32>(value3, 0);
    value2 = load<U32>(word0, 0);
    store<U16>(arg1, 56, 0u);
    store<U8>(arg1, 52, 2u);
    store<U32>(arg1, 48, value2);
    word0 = pushevent((arg1 + 40u));
done34:;
    if (!recordwriters930(value3, 3u)) goto done36;
    value2 = load<U32>(6563528u, 0);
    if (value2) {
        if ((U32(load<U8>(value2, 10)) & 1u)) goto done36;
    }
    store<U32>(arg1, 40, 1616u);
    word0 = load<U32>(value3, 0);
    value2 = load<U32>(word0, 0);
    store<U16>(arg1, 56, 0u);
    store<U8>(arg1, 52, 3u);
    store<U32>(arg1, 48, value2);
    word0 = pushevent((arg1 + 40u));
done36:;
    if (!recordwriters930(value3, 4u)) goto done38;
    value2 = load<U32>(6563528u, 0);
    if (value2) {
        if ((U32(load<U8>(value2, 10)) & 1u)) goto done38;
    }
    store<U32>(arg1, 40, 1616u);
    word0 = load<U32>(value3, 0);
    value2 = load<U32>(word0, 0);
    store<U16>(arg1, 56, 0u);
    store<U8>(arg1, 52, 4u);
    store<U32>(arg1, 48, value2);
    word0 = pushevent((arg1 + 40u));
done38:;
    if (!recordwriters930(value3, 5u)) goto done40;
    value2 = load<U32>(6563528u, 0);
    if (value2) {
        if ((U32(load<U8>(value2, 10)) & 1u)) goto done40;
    }
    store<U32>(arg1, 40, 1616u);
    word0 = load<U32>(value3, 0);
    value3 = load<U32>(word0, 0);
    store<U16>(arg1, 56, 0u);
    store<U8>(arg1, 52, 5u);
    store<U32>(arg1, 48, value3);
    word0 = pushevent((arg1 + 40u));
done40:;
    store<U32>(arg1, 40, 1620u);
    store<U32>(arg1, 48, load<U32>(arg2, 8));
    word0 = pushevent((arg1 + 40u));
    arg2 = 0u;
    value2 = stackptr;
    value7 = value2;
    word0 = value7;
    if (!load<U32>(4611612u, 0)) goto done42;
    value3 = load<U32>(4611624u, 0);
    word0 = value3;
    if (!word0) goto done42;
    do {
        arg2 = U32(arg2 + U32(load<U32>(value3, 0) == 1619u));
        value3 = load<U32>(value3, 72);
    } while (value3);
    if (S32(arg2) <= 0) goto done42;
    value4 = arg2 * 56u;
    if (value4 <= 127u) {
        value2 = value2 - ((value4 + 15u) & 4294967280u);
        stackptr = value2;
        goto done44;
    }
    word1 = clientstate::allocatehook::get();
    value2 = reinterpret_cast<U32(*)(U32)>(word1)(value4);
    word0 = value2;
    if (!word0) goto done42;
    clientstate::allocations::set((clientstate::allocations::get() + 1u));
done44:;
    value3 = 0u;
    arg2 = indirect815(value2, arg2, 2u, 1619u, 1619u, 0u);
    word0 = arg2;
    if (S32(word0) > 0) {
        do {
            value6 = value2 + (value3 * 56u);
            value8 = load<U32>(value6, 8);
            word0 = value8;
            if (S32(word0) < S32(value5)) goto done48;
            if (value5 == value8) {
                word0 = value6;
                value6 = value3 + 1u;
                word0 = buffers447(word0, (value2 + (value6 * 56u)), ((arg2 - value6) * 56u));
                --arg2;
                --value3;
                goto done48;
            }
            store<U32>(value6, 8, (value8 - 1u));
        done48:;
            ++value3;
            word0 = value3;
        } while (S32(word0) < S32(arg2));
    }
    word0 = indirect815(value2, arg2, 0u, 0u, 0u, 0u);
    if (value4 < 128u) goto done42;
    word0 = value2;
    word1 = clientstate::freehook::get();
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    clientstate::allocations::set((clientstate::allocations::get() - 1u));
done42:;
    stackptr = value7;
    goto done2;
branch9:;
    ++value5;
    value3 = load<U32>(value3, 32);
    if (value3) goto repeat8;
    goto done2;
done6:;
    word0 = load<U32>(arg2, 8);
    if (!strings1349(word0)) goto done2;
    store<U32>(arg1, 40, 1619u);
    store<U32>(arg1, 48, load<U32>(arg2, 8));
    word0 = pushevent((arg1 + 40u));
    goto done2;
done5:;
    value2 = load<U32>(6564596u, 0);
    word0 = value2;
    if (!word0) goto done2;
    value5 = load<U32>(arg2, 8);
    do {
        word1 = load<U32>(value2, 0);
        if (value5 == load<U32>(word1, 0)) {
            value4 = load<U32>(value2, 12);
            if (S32(value4) <= 0) goto done2;
            value5 = U32(load<U8>(arg2, 13));
            value6 = U32(load<U8>(arg2, 12));
            arg2 = load<U32>(value2, 16);
            do {
                value8 = arg2 + (value3 << 5);
                word0 = value8;
                if (load<U32>(word0, 0) != 1u) goto done53;
                if (load<U32>(value8, 4) != value6) goto done53;
                arg2 = arg2 + (value3 << 5);
                word0 = arg2;
                if (load<U32>(word0, 16) == 2u) {
                    value5 = load<U32>(((arg2 + 20u) + (value5 ? 8u : 4u)), 0u);
                    arg2 = load<U32>(arg2, 20);
                    value3 = load<U32>(6563528u, 0);
                    if (value3) {
                        if ((U32(load<U8>(value3, 10)) & 1u)) goto done2;
                    }
                    store<U32>(arg1, 40, 1616u);
                    word0 = load<U32>(value2, 0);
                    value3 = load<U32>(word0, 0);
                    store<U16>(arg1, 56, value5);
                    store<U8>(arg1, 52, arg2);
                    store<U32>(arg1, 48, value3);
                    word0 = pushevent((arg1 + 40u));
                    goto done2;
                }
                recordwriters1793(value2, load<U32>(arg2, 20), value5);
                goto done2;
            done53:;
                ++value3;
                word0 = value3;
            } while (word0 != value4);
            goto done2;
        }
        value2 = load<U32>(value2, 32);
    } while (value2);
    goto done2;
done4:;
    value2 = load<U32>(6564596u, 0);
    word0 = value2;
    if (!word0) goto done2;
    value5 = load<U32>(arg2, 8);
    do {
        word1 = load<U32>(value2, 0);
        if (value5 == load<U32>(word1, 0)) {
            word0 = load<U32>(value2, 20);
            value6 = load<U8>(arg2, 12);
            value4 = load<U32>((word0 + (value6 << 2)), 0u);
            value5 = U32(load<S16>(arg2, 16));
            value10 = load<U32>(value2, 12);
            if (S32(value10) > 0) {
                value8 = load<U32>(value2, 16);
                do {
                    value7 = value3 << 5;
                    arg2 = value8 + value7;
                    word0 = arg2;
                    if (load<U32>(word0, 0) != 2u) goto done61;
                    value7 = value7 + value8;
                    if (load<U32>(value7, 4) != value6) goto done61;
                    value9 = load<U32>(value7, 8);
                    word0 = value9;
                    value7 = load<U32>(value7, 12);
                    if (S32(word0) < S32(value7)) {
                        if (S32(value5) < S32(value9)) goto done61;
                        if (S32(value5) > S32(value7)) goto done61;
                        goto done58;
                    }
                    if (S32(value5) < S32(value7)) goto done61;
                    if (S32(value5) <= S32(value9)) goto done58;
                done61:;
                    ++value3;
                    word0 = value3;
                } while (word0 != value10);
            }
            arg2 = 0u;
        done58:;
            if (value4) {
                if (!arg2) {
                    value3 = load<U32>(value4, 16);
                    goto done66;
                }
                value3 = load<U32>(value4, 16);
                word0 = value3;
                if (word0 != load<U32>(arg2, 16)) goto done66;
                word0 = load<U32>(value4, 20);
                if (word0 == load<U32>(arg2, 20)) goto done64;
            done66:;
                recordwriters1792(value2, value3, load<U32>(value4, 20));
            }
            if (!arg2) goto done63;
            value3 = load<U32>(arg2, 16);
        done64:;
            value4 = load<U32>(arg2, 8);
            if (value3 == 2u) {
                value3 = load<U32>(arg2, 24);
                word0 = value3;
                value8 = load<U32>(arg2, 28);
                word1 = value8;
                value7 = load<U32>(arg2, 12);
                if (!U32(U32(word0 == value4) & U32(word1 == value7))) {
                    value11 = ((F32(S32((value5 - value4)))) / (F32(S32((value7 - value4))))) * (F32(S32((value8 - value3))));
                    if (__builtin_fabsf(value11) < 2147483648.0f) {
                        word0 = __builtin_wasm_trunc_s_i32_f32(value11);
                        goto done70;
                    }
                    word0 = 2147483648u;
                done70:;
                    value5 = word0 + value3;
                }
                value3 = load<U32>(arg2, 20);
                value4 = load<U32>(6563528u, 0);
                if (value4) {
                    if ((U32(load<U8>(value4, 10)) & 1u)) goto done63;
                }
                store<U32>(arg1, 40, 1616u);
                word0 = load<U32>(value2, 0);
                value4 = load<U32>(word0, 0);
                store<U16>(arg1, 56, value5);
                store<U8>(arg1, 52, value3);
                store<U32>(arg1, 48, value4);
                word0 = pushevent((arg1 + 40u));
                goto done63;
            }
            word1 = load<U32>(arg2, 20);
            value3 = load<U32>(arg2, 12);
            value8 = (sdiv<S32>((value3 - value4), 2u)) + value4;
            recordwriters1793(value2, word1, U32(U32(S32(value3) < S32(value4)) ? U32(S32(value8) >= S32(value5)) : U32(S32(value5) >= S32(value8))));
        done63:;
            store<U32>((load<U32>(value2, 20) + (value6 << 2)), 0u, arg2);
            goto done2;
        }
        value2 = load<U32>(value2, 32);
    } while (value2);
    goto done2;
done3:;
    value2 = load<U32>(6564596u, 0);
    word0 = value2;
    if (!word0) goto done2;
    value5 = load<U32>(arg2, 8);
    do {
        word1 = load<U32>(value2, 0);
        if (!(value5 != load<U32>(word1, 0))) goto branch74;
        value2 = load<U32>(value2, 32);
    } while (value2);
    goto done2;
branch74:;
    value4 = U32(load<U8>(arg2, 13));
    value6 = U32(load<U8>(arg2, 12));
    if (S32(load<U32>(value2, 12)) > 0) {
        word0 = load<U32>(value2, 24) + value6;
        value8 = U32(load<U8>(word0, 0)) ^ value4;
        do {
            arg2 = load<U32>(value2, 16) + (value3 << 5);
            word0 = arg2;
            if (load<U32>(word0, 0) != 3u) goto done77;
            if (load<U32>(arg2, 4) != value6) goto done77;
            value5 = load<U32>(arg2, 8);
            word0 = value5;
            if (!(word0 & value8)) goto done77;
            if (value4 & value5) {
                value5 = load<U32>(arg2, 20);
                if (load<U32>(arg2, 16) == 2u) {
                    arg2 = load<U32>(arg2, 28);
                    value7 = load<U32>(6563528u, 0);
                    if (value7) {
                        if ((U32(load<U8>(value7, 10)) & 1u)) goto done77;
                    }
                    store<U32>(arg1, 40, 1616u);
                    word0 = load<U32>(value2, 0);
                    value7 = load<U32>(word0, 0);
                    store<U16>(arg1, 56, arg2);
                    store<U8>(arg1, 52, value5);
                    store<U32>(arg1, 48, value7);
                    word0 = pushevent((arg1 + 40u));
                    goto done77;
                }
                if (value5 == 4294967295u) goto done77;
                store<U32>(arg1, 40, 1617u);
                if (value5 == 5u) {
                    store<U32>(value2, 28, recordwriters772());
                    word0 = load<U32>(value2, 0);
                    if (load<U32>(word0, 120)) goto done77;
                }
                arg2 = load<U32>(6563528u, 0);
                if (arg2) {
                    if ((U32(load<U8>(arg2, 10)) & 2u)) goto done77;
                }
                word0 = load<U32>(value2, 0);
                arg2 = load<U32>(word0, 0);
                store<U8>(arg1, 53, 1u);
                store<U8>(arg1, 52, value5);
                store<U32>(arg1, 48, arg2);
                word0 = pushevent((arg1 + 40u));
                goto done77;
            }
            word1 = load<U32>(arg2, 16);
            recordwriters1792(value2, word1, load<U32>(arg2, 20));
        done77:;
            ++value3;
            word0 = value3;
        } while (S32(word0) < S32(load<U32>(value2, 12)));
    }
    store<U8>((load<U32>(value2, 24) + value6), 0u, value4);
done2:;
    clientmem::popframe(arg1, 96);
    return 1u;
}

// 原函式 3289
void indirect3289(U32 arg1, U32 arg2, U32 arg3) {
    U32 word0, word1, word2;
    arg2 = clientmem::pushframe(16);
    arg1 = load<U32>(arg1, 0);
    arg3 = load<U8>(arg1, 20);
    if (arg3) {
        if (arg3 != 255u) {
            word0 = arg2 + 8u;
            word1 = arg1;
            word2 = load<U32>(((arg3 << 2) + 4554180u), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(arg1, 20, 0u);
    }
    clientmem::popframe(arg2, 16);
}

// 原函式 3298
void indirect3298(U32 arg1, U32 arg2, U32 arg3) {
    U32 word0, word1, word2;
    arg2 = clientmem::pushframe(16);
    arg1 = load<U32>(arg1, 0);
    arg3 = load<U8>(arg1, 44);
    if (arg3 != 12u) {
        if (arg3 != 255u) {
            word0 = arg2 + 8u;
            word1 = arg1;
            word2 = load<U32>(((arg3 << 2) + 4554128u), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(arg1, 44, 12u);
    }
    clientmem::popframe(arg2, 16);
}

// 原函式 3303
void indirect3303(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, word0, word1, word2;
    U32 word3;
    frame = clientmem::pushframe(32);
    arg1 = load<U32>(arg1, 0);
    value4 = load<U8>(arg1, 44);
    if (value4 != 255u) {
        if (value4 == 11u) {
            store<U32>(arg2, 0, load<U32>(arg3, 0));
            arg1 = arg2 + 4u;
            value4 = U32(load<U8>(arg3, 24));
            value5 = load<U8>(arg2, 24);
            if (value5 == 255u) {
                if (value4 == 255u) goto done2;
                goto done3;
            }
            if (value4 != 255u) goto done3;
            word0 = frame + 8u;
            word1 = arg1;
            word2 = load<U32>(((value5 << 2) + 4554180u), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
            store<U8>(arg2, 24, 255u);
            goto done2;
        }
        word0 = frame + 16u;
        word1 = arg1;
        word2 = load<U32>(((value4 << 2) + 4554128u), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    }
    store<U8>(arg1, 44, 255u);
    arg2 = load<U32>(arg3, 0);
    store<U8>(arg1, 24, 255u);
    store<U8>(arg1, 4, 0u);
    store<U32>(arg1, 0, arg2);
    arg2 = load<U8>(arg3, 24);
    if (arg2 != 255u) {
        word0 = frame + 24u;
        word1 = arg1 + 4u;
        word2 = arg3 + 4u;
        word3 = load<U32>(((arg2 << 2) + 4554316u), 0u);
        reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
        store<U8>(arg1, 24, U32(load<U8>(arg3, 24)));
    }
    store<U8>(arg1, 44, 11u);
    goto done2;
done3:;
    store<U32>(frame, 0, arg1);
    word0 = frame;
    word1 = arg1;
    word2 = arg3 + 4u;
    word3 = load<U32>(((value4 << 2) + 4554304u), 0u);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
done2:;
    clientmem::popframe(frame, 32);
}

// 原函式 3314
void indirect3314(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, word0, word1, word2;
    U32 word3;
    frame = clientmem::pushframe(32);
    arg1 = load<U32>(arg1, 0);
    value4 = load<U8>(arg1, 44);
    if (value4 != 255u) {
        if (value4 == 10u) {
            store<U32>(arg2, 0, load<U32>(arg3, 0));
            arg1 = arg2 + 4u;
            value4 = U32(load<U8>(arg3, 24));
            value5 = load<U8>(arg2, 24);
            if (value5 == 255u) {
                if (value4 == 255u) goto done2;
                goto done3;
            }
            if (value4 != 255u) goto done3;
            word0 = frame + 8u;
            word1 = arg1;
            word2 = load<U32>(((value5 << 2) + 4554180u), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
            store<U8>(arg2, 24, 255u);
            goto done2;
        }
        word0 = frame + 16u;
        word1 = arg1;
        word2 = load<U32>(((value4 << 2) + 4554128u), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    }
    store<U8>(arg1, 44, 255u);
    arg2 = load<U32>(arg3, 0);
    store<U8>(arg1, 24, 255u);
    store<U8>(arg1, 4, 0u);
    store<U32>(arg1, 0, arg2);
    arg2 = load<U8>(arg3, 24);
    if (arg2 != 255u) {
        word0 = frame + 24u;
        word1 = arg1 + 4u;
        word2 = arg3 + 4u;
        word3 = load<U32>(((arg2 << 2) + 4554316u), 0u);
        reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
        store<U8>(arg1, 24, U32(load<U8>(arg3, 24)));
    }
    store<U8>(arg1, 44, 10u);
    goto done2;
done3:;
    store<U32>(frame, 0, arg1);
    word0 = frame;
    word1 = arg1;
    word2 = arg3 + 4u;
    word3 = load<U32>(((value4 << 2) + 4554304u), 0u);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
done2:;
    clientmem::popframe(frame, 32);
}

// 原函式 3318
void indirect3318(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, word0, word1, word2;
    U32 word3;
    frame = clientmem::pushframe(32);
    arg1 = load<U32>(arg1, 0);
    value4 = load<U8>(arg1, 44);
    if (value4 != 255u) {
        if (value4 == 9u) {
            store<U32>(arg2, 0, load<U32>(arg3, 0));
            arg1 = arg2 + 4u;
            value4 = U32(load<U8>(arg3, 24));
            value5 = load<U8>(arg2, 24);
            if (value5 == 255u) {
                if (value4 == 255u) goto done2;
                goto done3;
            }
            if (value4 != 255u) goto done3;
            word0 = frame + 8u;
            word1 = arg1;
            word2 = load<U32>(((value5 << 2) + 4554180u), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
            store<U8>(arg2, 24, 255u);
            goto done2;
        }
        word0 = frame + 16u;
        word1 = arg1;
        word2 = load<U32>(((value4 << 2) + 4554128u), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    }
    store<U8>(arg1, 44, 255u);
    arg2 = load<U32>(arg3, 0);
    store<U8>(arg1, 24, 255u);
    store<U8>(arg1, 4, 0u);
    store<U32>(arg1, 0, arg2);
    arg2 = load<U8>(arg3, 24);
    if (arg2 != 255u) {
        word0 = frame + 24u;
        word1 = arg1 + 4u;
        word2 = arg3 + 4u;
        word3 = load<U32>(((arg2 << 2) + 4554316u), 0u);
        reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
        store<U8>(arg1, 24, U32(load<U8>(arg3, 24)));
    }
    store<U8>(arg1, 44, 9u);
    goto done2;
done3:;
    store<U32>(frame, 0, arg1);
    word0 = frame;
    word1 = arg1;
    word2 = arg3 + 4u;
    word3 = load<U32>(((value4 << 2) + 4554304u), 0u);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
done2:;
    clientmem::popframe(frame, 32);
}

// 原函式 3320
void indirect3320(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, word0, word1, word2;
    U32 word3;
    frame = clientmem::pushframe(32);
    arg1 = load<U32>(arg1, 0);
    value4 = load<U8>(arg1, 44);
    if (value4 != 255u) {
        if (value4 == 8u) {
            store<U64>(arg2, 0, load<U64>(arg3, 0));
            store<U32>(arg2, 16, load<U32>(arg3, 16));
            store<U64>(arg2, 8, load<U64>(arg3, 8));
            arg1 = arg2 + 20u;
            value4 = U32(load<U8>(arg3, 40));
            value5 = load<U8>(arg2, 40);
            if (value5 == 255u) {
                if (value4 == 255u) goto done2;
                goto done3;
            }
            if (value4 != 255u) goto done3;
            word0 = frame + 8u;
            word1 = arg1;
            word2 = load<U32>(((value5 << 2) + 4554180u), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
            store<U8>(arg2, 40, 255u);
            goto done2;
        }
        word0 = frame + 16u;
        word1 = arg1;
        word2 = load<U32>(((value4 << 2) + 4554128u), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    }
    store<U8>(arg1, 44, 255u);
    store<U64>(arg1, 0, load<U64>(arg3, 0));
    store<U64>(arg1, 8, load<U64>(arg3, 8));
    store<U32>(arg1, 16, load<U32>(arg3, 16));
    store<U8>(arg1, 40, 255u);
    store<U8>(arg1, 20, 0u);
    arg2 = load<U8>(arg3, 40);
    if (arg2 != 255u) {
        word0 = frame + 24u;
        word1 = arg1 + 20u;
        word2 = arg3 + 20u;
        word3 = load<U32>(((arg2 << 2) + 4554316u), 0u);
        reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
        store<U8>(arg1, 40, U32(load<U8>(arg3, 40)));
    }
    store<U8>(arg1, 44, 8u);
    goto done2;
done3:;
    store<U32>(frame, 0, arg1);
    word0 = frame;
    word1 = arg1;
    word2 = arg3 + 20u;
    word3 = load<U32>(((value4 << 2) + 4554304u), 0u);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
done2:;
    clientmem::popframe(frame, 32);
}

// 原函式 3322
U32 indirect3322(U32 input) {
    U32 word0, word1;
    input = input - 61u;
    word1 = load<U32>(input, 0);
    word1 = load<U32>(word1, 0);
    word0 = reinterpret_cast<U32(*)(U32)>(word1)(input);
    return input;
}

// 原函式 3324
U32 indirect3324(U32 arg1, U32 arg2, U32 arg3) {
    U32 word3;
    word3 = load<U32>(arg2, 0);
    word3 = load<U32>(word3, 32);
    return (reinterpret_cast<U32(*)(U32, U32, U32)>(word3)(arg2, (arg1 + 8u), arg3));
}

// 原函式 3330
void indirect3330(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, word0, word1, word2;
    U32 word3;
    frame = clientmem::pushframe(32);
    arg1 = load<U32>(arg1, 0);
    value4 = load<U8>(arg1, 44);
    if (value4 != 255u) {
        if (value4 == 7u) {
            store<U64>(arg2, 0, load<U64>(arg3, 0));
            store<U32>(arg2, 16, load<U32>(arg3, 16));
            store<U64>(arg2, 8, load<U64>(arg3, 8));
            arg1 = arg2 + 20u;
            value4 = U32(load<U8>(arg3, 40));
            value5 = load<U8>(arg2, 40);
            if (value5 == 255u) {
                if (value4 == 255u) goto done2;
                goto done3;
            }
            if (value4 != 255u) goto done3;
            word0 = frame + 8u;
            word1 = arg1;
            word2 = load<U32>(((value5 << 2) + 4554180u), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
            store<U8>(arg2, 40, 255u);
            goto done2;
        }
        word0 = frame + 16u;
        word1 = arg1;
        word2 = load<U32>(((value4 << 2) + 4554128u), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    }
    store<U8>(arg1, 44, 255u);
    store<U64>(arg1, 0, load<U64>(arg3, 0));
    store<U64>(arg1, 8, load<U64>(arg3, 8));
    store<U32>(arg1, 16, load<U32>(arg3, 16));
    store<U8>(arg1, 40, 255u);
    store<U8>(arg1, 20, 0u);
    arg2 = load<U8>(arg3, 40);
    if (arg2 != 255u) {
        word0 = frame + 24u;
        word1 = arg1 + 20u;
        word2 = arg3 + 20u;
        word3 = load<U32>(((arg2 << 2) + 4554316u), 0u);
        reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
        store<U8>(arg1, 40, U32(load<U8>(arg3, 40)));
    }
    store<U8>(arg1, 44, 7u);
    goto done2;
done3:;
    store<U32>(frame, 0, arg1);
    word0 = frame;
    word1 = arg1;
    word2 = arg3 + 20u;
    word3 = load<U32>(((value4 << 2) + 4554304u), 0u);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
done2:;
    clientmem::popframe(frame, 32);
}

// 原函式 3334
U32 indirect3334(U32 input) {
    U32 word0, word1;
    input = input - 77u;
    word1 = load<U32>(input, 0);
    word1 = load<U32>(word1, 0);
    word0 = reinterpret_cast<U32(*)(U32)>(word1)(input);
    return input;
}

// 原函式 3336
U32 indirect3336(U32 arg1, U32 arg2, U32 arg3) {
    U32 word3;
    word3 = load<U32>(arg2, 0);
    word3 = load<U32>(word3, 40);
    return (reinterpret_cast<U32(*)(U32, U32, U32)>(word3)(arg2, (arg1 + 8u), arg3));
}

// 原函式 3341
void indirect3341(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, word0, word1, word2;
    U32 word3;
    frame = clientmem::pushframe(32);
    arg1 = load<U32>(arg1, 0);
    value4 = load<U8>(arg1, 44);
    if (value4 != 255u) {
        if (value4 == 6u) {
            store<U64>(arg2, 0, load<U64>(arg3, 0));
            store<U64>(arg2, 8, load<U64>(arg3, 8));
            arg1 = arg2 + 16u;
            value4 = U32(load<U8>(arg3, 36));
            value5 = load<U8>(arg2, 36);
            if (value5 == 255u) {
                if (value4 == 255u) goto done2;
                goto done3;
            }
            if (value4 != 255u) goto done3;
            word0 = frame + 8u;
            word1 = arg1;
            word2 = load<U32>(((value5 << 2) + 4554180u), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
            store<U8>(arg2, 36, 255u);
            goto done2;
        }
        word0 = frame + 16u;
        word1 = arg1;
        word2 = load<U32>(((value4 << 2) + 4554128u), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    }
    store<U8>(arg1, 44, 255u);
    store<U64>(arg1, 0, load<U64>(arg3, 0));
    store<U64>(arg1, 8, load<U64>(arg3, 8));
    store<U8>(arg1, 36, 255u);
    store<U8>(arg1, 16, 0u);
    arg2 = load<U8>(arg3, 36);
    if (arg2 != 255u) {
        word0 = frame + 24u;
        word1 = arg1 + 16u;
        word2 = arg3 + 16u;
        word3 = load<U32>(((arg2 << 2) + 4554316u), 0u);
        reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
        store<U8>(arg1, 36, U32(load<U8>(arg3, 36)));
    }
    store<U8>(arg1, 44, 6u);
    goto done2;
done3:;
    store<U32>(frame, 0, arg1);
    word0 = frame;
    word1 = arg1;
    word2 = arg3 + 16u;
    word3 = load<U32>(((value4 << 2) + 4554304u), 0u);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
done2:;
    clientmem::popframe(frame, 32);
}

// 原函式 3347
U32 indirect3347(U32 input) {
    U32 word0, word1;
    input = input - 69u;
    word1 = load<U32>(input, 0);
    word1 = load<U32>(word1, 0);
    word0 = reinterpret_cast<U32(*)(U32)>(word1)(input);
    return input;
}

// 原函式 3349
void indirect3349(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, word0, word1, word2;
    U32 word3;
    frame = clientmem::pushframe(32);
    arg1 = load<U32>(arg1, 0);
    value4 = load<U8>(arg1, 44);
    if (value4 != 255u) {
        if (value4 == 5u) {
            store<U64>(arg2, 0, load<U64>(arg3, 0));
            store<U32>(arg2, 16, load<U32>(arg3, 16));
            store<U64>(arg2, 8, load<U64>(arg3, 8));
            arg1 = arg2 + 20u;
            value4 = U32(load<U8>(arg3, 40));
            value5 = load<U8>(arg2, 40);
            if (value5 == 255u) {
                if (value4 == 255u) goto done2;
                goto done3;
            }
            if (value4 != 255u) goto done3;
            word0 = frame + 8u;
            word1 = arg1;
            word2 = load<U32>(((value5 << 2) + 4554180u), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
            store<U8>(arg2, 40, 255u);
            goto done2;
        }
        word0 = frame + 16u;
        word1 = arg1;
        word2 = load<U32>(((value4 << 2) + 4554128u), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    }
    store<U8>(arg1, 44, 255u);
    store<U64>(arg1, 0, load<U64>(arg3, 0));
    store<U64>(arg1, 8, load<U64>(arg3, 8));
    store<U32>(arg1, 16, load<U32>(arg3, 16));
    store<U8>(arg1, 40, 255u);
    store<U8>(arg1, 20, 0u);
    arg2 = load<U8>(arg3, 40);
    if (arg2 != 255u) {
        word0 = frame + 24u;
        word1 = arg1 + 20u;
        word2 = arg3 + 20u;
        word3 = load<U32>(((arg2 << 2) + 4554316u), 0u);
        reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
        store<U8>(arg1, 40, U32(load<U8>(arg3, 40)));
    }
    store<U8>(arg1, 44, 5u);
    goto done2;
done3:;
    store<U32>(frame, 0, arg1);
    word0 = frame;
    word1 = arg1;
    word2 = arg3 + 20u;
    word3 = load<U32>(((value4 << 2) + 4554304u), 0u);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
done2:;
    clientmem::popframe(frame, 32);
}

// 原函式 3350
U32 indirect3350(U32 arg1, U32 arg2, U32 arg3) {
    U32 word3;
    word3 = load<U32>(arg2, 0);
    word3 = load<U32>(word3, 36);
    return (reinterpret_cast<U32(*)(U32, U32, U32)>(word3)(arg2, (arg1 + 8u), arg3));
}

// 原函式 3354
void indirect3354(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, frame = 0, word0, word1, word2;
    frame = clientmem::pushframe(16);
    arg1 = load<U32>(arg1, 0);
    value3 = load<U8>(arg1, 44);
    if (value3 != 255u) {
        if (value3 == 4u) {
            store<U64>(arg2, 0, load<U64>(arg3, 0));
            store<U64>(arg2, 5, load<U64>(arg3, 5));
            value3 = load<U32>(arg3, 16);
            store<U32>(arg3, 16, 0u);
            arg1 = load<U32>(arg2, 16);
            store<U32>(arg2, 16, value3);
            if (!arg1) goto done2;
            arg2 = load<U8>(arg1, 20);
            if (arg2 != 255u) {
                word0 = frame;
                word1 = arg1;
                word2 = load<U32>(((arg2 << 2) + 4554180u), 0u);
                reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
            }
            freeblock(arg1);
            goto done2;
        }
        word0 = frame + 8u;
        word1 = arg1;
        word2 = load<U32>(((value3 << 2) + 4554128u), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    }
    store<U8>(arg1, 44, 255u);
    store<U64>(arg1, 0, load<U64>(arg3, 0));
    store<U64>(arg1, 5, load<U64>(arg3, 5));
    arg2 = load<U32>(arg3, 16);
    store<U32>(arg3, 16, 0u);
    store<U8>(arg1, 44, 4u);
    store<U32>(arg1, 16, arg2);
done2:;
    clientmem::popframe(frame, 16);
}

// 原函式 3357
void indirect3357(U32 arg1, U32 arg2, U32 arg3) {
    U32 word0, word1, word2;
    arg2 = clientmem::pushframe(16);
    arg1 = load<U32>(arg1, 0);
    arg3 = load<U8>(arg1, 44);
    if (arg3 != 3u) {
        if (arg3 != 255u) {
            word0 = arg2 + 8u;
            word1 = arg1;
            word2 = load<U32>(((arg3 << 2) + 4554128u), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(arg1, 44, 3u);
    }
    clientmem::popframe(arg2, 16);
}

// 原函式 3366
void indirect3366(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, word0, word1, word2;
    frame = clientmem::pushframe(16);
    arg1 = load<U32>(arg1, 0);
    value4 = load<U8>(arg1, 44);
    if (value4 != 255u) {
        if (value4 == 2u) {
            store<U64>(arg2, 0, load<U64>(arg3, 0));
            store<U32>(arg2, 8, load<U32>(arg3, 8));
            goto done2;
        }
        word0 = frame + 8u;
        word1 = arg1;
        word2 = load<U32>(((value4 << 2) + 4554128u), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    }
    store<U8>(arg1, 44, 255u);
    store<U64>(arg1, 0, load<U64>(arg3, 0));
    store<U32>(arg1, 8, load<U32>(arg3, 8));
    store<U8>(arg1, 44, 2u);
done2:;
    clientmem::popframe(frame, 16);
}

// 原函式 3367
void indirect3367(U32 arg1, U32 arg2, U32 arg3) {
    U32 word0, word1, word2;
    arg2 = clientmem::pushframe(16);
    arg1 = load<U32>(arg1, 0);
    arg3 = load<U8>(arg1, 44);
    if (arg3 != 1u) {
        if (arg3 != 255u) {
            word0 = arg2 + 8u;
            word1 = arg1;
            word2 = load<U32>(((arg3 << 2) + 4554128u), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(arg1, 44, 1u);
    }
    clientmem::popframe(arg2, 16);
}

// 原函式 3369
void indirect3369(U32 arg1, U32 arg2, U32 arg3) {
    U32 word0, word1, word2;
    arg2 = clientmem::pushframe(16);
    arg1 = load<U32>(arg1, 0);
    arg3 = load<U8>(arg1, 44);
    if (arg3) {
        if (arg3 != 255u) {
            word0 = arg2 + 8u;
            word1 = arg1;
            word2 = load<U32>(((arg3 << 2) + 4554128u), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(arg1, 44, 0u);
    }
    clientmem::popframe(arg2, 16);
}

// 原函式 3374
void indirect3374(U32 arg1, U32 arg2) {
    U32 word0, word1, word2;
    F32 real1;
    word0 = arg2;
    real1 = load<F32>(arg1, 8);
    word2 = load<U32>(arg2, 0);
    word2 = load<U32>(word2, 20);
    reinterpret_cast<void(*)(U32, F32)>(word2)(word0, real1);
    word0 = arg2;
    real1 = load<F32>(arg1, 12);
    word2 = load<U32>(arg2, 0);
    word2 = load<U32>(word2, 20);
    reinterpret_cast<void(*)(U32, F32)>(word2)(word0, real1);
    word0 = arg2;
    word1 = load<U32>(arg1, 16);
    word2 = load<U32>(arg2, 0);
    word2 = load<U32>(word2, 36);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
}

// 原函式 3375
U32 indirect3375(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 value6 = 0, value7 = 0, word0, word1;
    F32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, real0;
    F32 real1, real2;
    arg5 = clientmem::pushframe(32);
    real0 = load<F32>(arg1, 8);
    if (real0 >= load<F32>(arg1, 12)) goto done2;
    arg6 = indirect1091((arg5 + 8u), arg3, 0u);
    arg4 = load<U32>(arg6, 4);
    do {
        value8 = 0.0f;
        if (arg4) {
            value8 = load<F32>(arg4, 40);
        }
        owners1026((arg5 + 16u), arg6);
        arg4 = load<U32>(arg5, 16);
        store<U32>(arg5, 16, 0u);
        value6 = load<U32>(arg6, 4);
        store<U32>(arg6, 4, arg4);
        value10 = value10 + value8;
        if (value6) {
            arg4 = load<U32>(value6, 4);
            store<U32>(value6, 4, (arg4 - 1u));
            if (arg4 == 1u) {
                word0 = value6;
                word1 = load<U32>(value6, 0);
                word1 = load<U32>(word1, 8);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            }
            arg4 = load<U32>(arg5, 16);
            if (!arg4) goto done7;
            value6 = load<U32>(arg4, 4);
            store<U32>(arg4, 4, (value6 - 1u));
            if (value6 != 1u) goto done7;
            word0 = arg4;
            word1 = load<U32>(arg4, 0);
            word1 = load<U32>(word1, 8);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        done7:;
            arg4 = load<U32>(arg6, 4);
        }
    } while (arg4);
    value11 = value10 * load<F32>(arg1, 12);
    value12 = value10 * load<F32>(arg1, 8);
    if (!load<U32>(arg1, 16)) {
        if (!U32(value11 > value12)) goto done8;
        arg1 = indirect1091((arg5 + 16u), arg3, 0u);
        arg4 = load<U32>(arg1, 4);
        value8 = 0.0f;
        do {
            real0 = value12;
            real1 = value8;
            if (arg4) {
                real2 = load<F32>(arg4, 40);
                goto done13;
            }
            real2 = 0.0f;
        done13:;
            value9 = real1 + real2;
            if (real0 < value9) {
                recordwriters1392(arg4, (value12 - value8), (value11 - value8), arg2, 1u);
                if (value9 >= value11) goto done12;
            }
            owners1026((arg5 + 24u), arg1);
            arg4 = load<U32>(arg5, 24);
            store<U32>(arg5, 24, 0u);
            arg3 = load<U32>(arg1, 4);
            store<U32>(arg1, 4, arg4);
            value8 = value9;
            if (arg3) {
                arg4 = load<U32>(arg3, 4);
                store<U32>(arg3, 4, (arg4 - 1u));
                if (arg4 == 1u) {
                    word0 = arg3;
                    word1 = load<U32>(arg3, 0);
                    word1 = load<U32>(word1, 8);
                    reinterpret_cast<void(*)(U32)>(word1)(word0);
                }
                arg3 = load<U32>(arg5, 24);
                if (!arg3) goto done17;
                arg4 = load<U32>(arg3, 4);
                store<U32>(arg3, 4, (arg4 - 1u));
                if (arg4 != 1u) goto done17;
                word0 = arg3;
                word1 = load<U32>(arg3, 0);
                word1 = load<U32>(word1, 8);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            done17:;
                arg4 = load<U32>(arg1, 4);
            }
        } while (arg4);
        goto done10;
    done12:;
        arg2 = load<U32>(arg1, 4);
        if (!arg2) goto done10;
        arg3 = load<U32>(arg2, 4);
        store<U32>(arg2, 4, (arg3 - 1u));
        if (arg3 != 1u) goto done10;
        word0 = arg2;
        word1 = load<U32>(arg2, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    done10:;
        arg2 = load<U32>(arg1, 0);
        store<U32>(arg1, 0, 0u);
        if (!arg2) goto done8;
        arg1 = load<U32>(arg2, 48);
        if (arg1) {
            freeblock(arg1);
        }
        arg1 = load<U32>(arg2, 32);
        if (arg1) {
            freeblock(arg1);
        }
        arg1 = load<U32>(arg2, 0);
        if (!arg1) goto done20;
        arg3 = load<U32>(arg1, 0);
        store<U32>(arg1, 0, (arg3 - 1u));
        if (arg3 != 1u) goto done20;
        indirect371((arg1 + 4u));
        freeblock(arg1);
    done20:;
        freeblock(arg2);
        goto done8;
    }
    word0 = 1u;
    if (!U32(value10 > value11)) goto done21;
    arg1 = indirect1091((arg5 + 16u), arg3, 0u);
    arg4 = load<U32>(arg1, 4);
    value8 = 0.0f;
    value7 = 1u;
    do {
        real0 = value11;
        real1 = value8;
        if (arg4) {
            real2 = load<F32>(arg4, 40);
            goto done25;
        }
        real2 = 0.0f;
    done25:;
        value9 = real1 + real2;
        if (real0 < value9) {
            recordwriters1392(arg4, (value11 - value8), (value10 - value8), arg2, 1u);
            if (value9 >= value10) goto done24;
        }
        owners1026((arg5 + 24u), arg1);
        arg4 = load<U32>(arg5, 24);
        store<U32>(arg5, 24, 0u);
        value6 = load<U32>(arg1, 4);
        store<U32>(arg1, 4, arg4);
        ++value7;
        value8 = value9;
        if (value6) {
            arg4 = load<U32>(value6, 4);
            store<U32>(value6, 4, (arg4 - 1u));
            if (arg4 == 1u) {
                word0 = value6;
                word1 = load<U32>(value6, 0);
                word1 = load<U32>(word1, 8);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            }
            arg4 = load<U32>(arg5, 24);
            if (!arg4) goto done29;
            value6 = load<U32>(arg4, 4);
            store<U32>(arg4, 4, (value6 - 1u));
            if (value6 != 1u) goto done29;
            word0 = arg4;
            word1 = load<U32>(arg4, 0);
            word1 = load<U32>(word1, 8);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        done29:;
            arg4 = load<U32>(arg1, 4);
        }
    } while (arg4);
    goto done22;
done24:;
    arg4 = load<U32>(arg1, 4);
    if (!arg4) goto done22;
    value6 = load<U32>(arg4, 4);
    store<U32>(arg4, 4, (value6 - 1u));
    if (value6 != 1u) goto done22;
    word0 = arg4;
    word1 = load<U32>(arg4, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
done22:;
    arg4 = load<U32>(arg1, 0);
    store<U32>(arg1, 0, 0u);
    if (arg4) {
        arg1 = load<U32>(arg4, 48);
        if (arg1) {
            freeblock(arg1);
        }
        arg1 = load<U32>(arg4, 32);
        if (arg1) {
            freeblock(arg1);
        }
        arg1 = load<U32>(arg4, 0);
        if (!arg1) goto done33;
        value6 = load<U32>(arg1, 0);
        store<U32>(arg1, 0, (value6 - 1u));
        if (value6 != 1u) goto done33;
        indirect371((arg1 + 4u));
        freeblock(arg1);
    done33:;
        freeblock(arg4);
    }
    word0 = 1u;
    if (value7 != 1u) goto done21;
    arg1 = load<U32>(arg3, 0);
    arg4 = load<U32>(arg1, 56);
    if (arg4) {
        word0 = (arg4 + load<U32>(arg1, 52)) - 1u;
        word0 = U32(load<U8>(word0, 0)) == 5u;
        goto done34;
    }
    word0 = 0u;
done34:;
    word0 = word0 ^ 1u;
done21:;
    value6 = word0;
    if (!U32(value12 > 0.0f)) goto done8;
    arg1 = indirect1091((arg5 + 16u), arg3, 0u);
    arg4 = load<U32>(arg1, 4);
    value8 = 0.0f;
    do {
        real0 = value8;
        if (arg4) {
            real1 = load<F32>(arg4, 40);
            goto done38;
        }
        real1 = 0.0f;
    done38:;
        value9 = real0 + real1;
        if (value9 > 0.0f) {
            recordwriters1392(arg4, (0.0f - value8), (value12 - value8), arg2, value6);
            if (value9 >= value12) goto done37;
        }
        owners1026((arg5 + 24u), arg1);
        arg4 = load<U32>(arg5, 24);
        store<U32>(arg5, 24, 0u);
        arg3 = load<U32>(arg1, 4);
        store<U32>(arg1, 4, arg4);
        value8 = value9;
        if (arg3) {
            arg4 = load<U32>(arg3, 4);
            store<U32>(arg3, 4, (arg4 - 1u));
            if (arg4 == 1u) {
                word0 = arg3;
                word1 = load<U32>(arg3, 0);
                word1 = load<U32>(word1, 8);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            }
            arg3 = load<U32>(arg5, 24);
            if (!arg3) goto done42;
            arg4 = load<U32>(arg3, 4);
            store<U32>(arg3, 4, (arg4 - 1u));
            if (arg4 != 1u) goto done42;
            word0 = arg3;
            word1 = load<U32>(arg3, 0);
            word1 = load<U32>(word1, 8);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        done42:;
            arg4 = load<U32>(arg1, 4);
        }
    } while (arg4);
    goto done35;
done37:;
    arg2 = load<U32>(arg1, 4);
    if (!arg2) goto done35;
    arg3 = load<U32>(arg2, 4);
    store<U32>(arg2, 4, (arg3 - 1u));
    if (arg3 != 1u) goto done35;
    word0 = arg2;
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
done35:;
    arg2 = load<U32>(arg1, 0);
    store<U32>(arg1, 0, 0u);
    if (!arg2) goto done8;
    arg1 = load<U32>(arg2, 48);
    if (arg1) {
        freeblock(arg1);
    }
    arg1 = load<U32>(arg2, 32);
    if (arg1) {
        freeblock(arg1);
    }
    arg1 = load<U32>(arg2, 0);
    if (!arg1) goto done45;
    arg3 = load<U32>(arg1, 0);
    store<U32>(arg1, 0, (arg3 - 1u));
    if (arg3 != 1u) goto done45;
    indirect371((arg1 + 4u));
    freeblock(arg1);
done45:;
    freeblock(arg2);
done8:;
    arg1 = load<U32>(arg6, 4);
    if (!arg1) goto done46;
    arg2 = load<U32>(arg1, 4);
    store<U32>(arg1, 4, (arg2 - 1u));
    if (arg2 != 1u) goto done46;
    word0 = arg1;
    word1 = load<U32>(arg1, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
done46:;
    arg1 = load<U32>(arg6, 0);
    store<U32>(arg6, 0, 0u);
    if (!arg1) goto done2;
    arg2 = load<U32>(arg1, 48);
    if (arg2) {
        freeblock(arg2);
    }
    arg2 = load<U32>(arg1, 32);
    if (arg2) {
        freeblock(arg2);
    }
    arg2 = load<U32>(arg1, 0);
    if (!arg2) goto done49;
    arg3 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (arg3 - 1u));
    if (arg3 != 1u) goto done49;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done49:;
    freeblock(arg1);
done2:;
    clientmem::popframe(arg5, 32);
    return 1u;
}

// 原函式 3392
U32 indirect3392(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, word1;
    value1 = input - 9u;
    input = load<U32>(value1, 0);
    if (input) {
        do {
            value2 = U32(load<U8>((input - 1u), 0u));
            word1 = load<U32>((input - 5u), 0u);
            value3 = reinterpret_cast<U32(*)(U32)>(word1)(input);
            input = value3 - value2;
        } while (value3);
    }
    freeblock(value1);
    return 0u;
}

// 原函式 3400
void indirect3400(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1, word2;
    store<U32>(arg2, 0, 4558088u);
    value2 = load<U32>(arg1, 24);
    if (!value2) {
        store<U32>(arg2, 24, 0u);
        return;
    }
    if ((arg1 + 8u) == value2) {
        word0 = arg2;
        arg2 = arg2 + 8u;
        store<U32>(word0, 24, arg2);
        arg1 = load<U32>(arg1, 24);
        word0 = arg1;
        word1 = arg2;
        word2 = load<U32>(arg1, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        return;
    }
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    store<U32>(arg2, 24, reinterpret_cast<U32(*)(U32)>(word2)(value2));
}

// 原函式 3401
U32 indirect3401(U32 input) {
    U32 value2 = 0, word0, word1, word2;
    const U32 allocatedblock = newblock(32u);
    store<U32>(allocatedblock, 0, 4558088u);
    value2 = load<U32>(input, 24);
    if (!value2) {
        store<U32>(allocatedblock, 24, 0u);
        return allocatedblock;
    }
    if ((input + 8u) == value2) {
        input = allocatedblock + 8u;
        store<U32>(allocatedblock, 24, input);
        word0 = value2;
        word1 = input;
        word2 = load<U32>(value2, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        return allocatedblock;
    }
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    store<U32>(allocatedblock, 24, reinterpret_cast<U32(*)(U32)>(word2)(value2));
    return allocatedblock;
}

// 原函式 3402
void indirect3402(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    store<U32>(input, 0, 4558088u);
    value1 = load<U32>(input, 24);
    word0 = value1;
    value2 = input + 8u;
    if (word0 == value2) {
        word0 = load<U32>(value2, 0) + 16u;
        goto done3;
    }
    if (value1) {
        value2 = value1;
        word0 = load<U32>(value2, 0) + 20u;
    done3:;
        value1 = word0;
        word0 = value2;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    freeblock(input);
}

// 原函式 3403
U32 indirect3403(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    store<U32>(input, 0, 4558088u);
    value1 = load<U32>(input, 24);
    word0 = value1;
    value2 = input + 8u;
    if (word0 == value2) {
        word0 = load<U32>(value2, 0) + 16u;
        goto done3;
    }
    if (value1) {
        value2 = value1;
        word0 = load<U32>(value1, 0) + 20u;
    done3:;
        value1 = word0;
        word0 = value2;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    return input;
}

// 原函式 3404
void indirect3404(U32 arg1, U32 arg2) {
    U32 word0, word1, word2;
    arg2 = clientmem::pushframe(16);
    recordwriters381(400305u, 0u);
    store<U32>(arg2, 12, 0u);
    arg1 = load<U32>(arg1, 24);
    if (!arg1) {
        browserhooks413();
        __builtin_trap();
    }
    word0 = arg1;
    word1 = arg2 + 12u;
    word2 = load<U32>(arg1, 0);
    word2 = load<U32>(word2, 24);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg2, 16);
}

// 原函式 3405
void indirect3405(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1, word2;
    store<U32>(arg2, 0, 4558124u);
    value2 = load<U32>(arg1, 24);
    if (!value2) {
        store<U32>(arg2, 24, 0u);
        return;
    }
    if ((arg1 + 8u) == value2) {
        word0 = arg2;
        arg2 = arg2 + 8u;
        store<U32>(word0, 24, arg2);
        arg1 = load<U32>(arg1, 24);
        word0 = arg1;
        word1 = arg2;
        word2 = load<U32>(arg1, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        return;
    }
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    store<U32>(arg2, 24, reinterpret_cast<U32(*)(U32)>(word2)(value2));
}

// 原函式 3406
U32 indirect3406(U32 input) {
    U32 value2 = 0, word0, word1, word2;
    const U32 allocatedblock = newblock(32u);
    store<U32>(allocatedblock, 0, 4558124u);
    value2 = load<U32>(input, 24);
    if (!value2) {
        store<U32>(allocatedblock, 24, 0u);
        return allocatedblock;
    }
    if ((input + 8u) == value2) {
        input = allocatedblock + 8u;
        store<U32>(allocatedblock, 24, input);
        word0 = value2;
        word1 = input;
        word2 = load<U32>(value2, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        return allocatedblock;
    }
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    store<U32>(allocatedblock, 24, reinterpret_cast<U32(*)(U32)>(word2)(value2));
    return allocatedblock;
}

// 原函式 3407
void indirect3407(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    store<U32>(input, 0, 4558124u);
    value1 = load<U32>(input, 24);
    word0 = value1;
    value2 = input + 8u;
    if (word0 == value2) {
        word0 = load<U32>(value2, 0) + 16u;
        goto done3;
    }
    if (value1) {
        value2 = value1;
        word0 = load<U32>(value2, 0) + 20u;
    done3:;
        value1 = word0;
        word0 = value2;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    freeblock(input);
}

// 原函式 3408
U32 indirect3408(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    store<U32>(input, 0, 4558124u);
    value1 = load<U32>(input, 24);
    word0 = value1;
    value2 = input + 8u;
    if (word0 == value2) {
        word0 = load<U32>(value2, 0) + 16u;
        goto done3;
    }
    if (value1) {
        value2 = value1;
        word0 = load<U32>(value1, 0) + 20u;
    done3:;
        value1 = word0;
        word0 = value2;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    return input;
}

// 原函式 3412
void indirect3412(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, frame = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 word0, word1, word2;
    frame = clientmem::pushframe(16);
    value2 = load<U32>(arg2, 0);
    word0 = value2;
    if (!word0) {
        store<U32>(frame, 4, 0u);
        arg1 = load<U32>(arg1, 24);
        word0 = arg1;
        if (!word0) goto done2;
        word0 = arg1;
        word1 = frame + 4u;
        word2 = load<U32>(arg1, 0);
        word2 = load<U32>(word2, 24);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done3;
    }
    value7 = load<U32>(value2, 0);
    word0 = value7;
    if (!word0) goto done6;
    arg2 = load<U32>(arg1, 32);
    word0 = arg2;
    if (!word0) goto done6;
    value3 = load<U32>(value2, 8);
    value11 = value3 + (value7 * 12u);
    value7 = load<U32>(arg1, 40);
    value8 = value7 + (arg2 * 48u);
    do {
        value2 = value7;
        value10 = textview{value3}.size(value9);
        word0 = value10;
        if (!word0) {
            do {
                word0 = load<U32>(value2, 40);
                value6 = load<U8>(value2, 47);
                word1 = value6;
                arg2 = S32((value6 << 24)) >> (24 & 31);
                word2 = arg2;
                if (U32(S32(word2) < 0) ? word0 : word1) goto done11;
                if (S32(arg2) <= 0) goto done5;
                word0 = load<U32>(value3, 0);
                arg2 = value9 ? word0 : value3;
                value4 = value2 + 36u;
                do {
                    word0 = load<U8>(value4, 0);
                    if (word0 != U32(load<U8>(arg2, 0))) goto done11;
                    ++arg2;
                    ++value4;
                    --value6;
                } while (value6);
                goto done5;
            done11:;
                value2 = value2 + 48u;
                word0 = value2;
            } while (word0 != value8);
            goto done8;
        }
        do {
            word0 = load<U32>(value2, 40);
            value6 = load<U8>(value2, 47);
            word1 = value6;
            value12 = S32((value6 << 24)) >> (24 & 31);
            value13 = S32(value12) < 0;
            if ((value13 ? word0 : word1) != value10) goto done14;
            arg2 = value2 + 36u;
            word0 = load<U32>(value3, 0);
            value4 = value9 ? word0 : value3;
            if (!value13) {
                if (!value12) goto done5;
                do {
                    word0 = load<U8>(arg2, 0);
                    if (word0 != U32(load<U8>(value4, 0))) goto done14;
                    ++value4;
                    ++arg2;
                    --value6;
                } while (value6);
                goto done5;
            }
            word0 = load<U32>(arg2, 0);
            if (!comparebytes(word0, value4, value10)) goto done5;
        done14:;
            value2 = value2 + 48u;
            word0 = value2;
        } while (word0 != value8);
    done8:;
        value3 = value3 + 12u;
        word0 = value3;
    } while (word0 != value11);
done6:;
    store<U32>(frame, 12, 0u);
    arg1 = load<U32>(arg1, 24);
    word0 = arg1;
    if (!word0) goto done2;
    word0 = arg1;
    word1 = frame + 12u;
    word2 = load<U32>(arg1, 0);
    word2 = load<U32>(word2, 24);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    goto done3;
done5:;
    store<U32>(frame, 8, value2);
    arg1 = load<U32>(arg1, 24);
    word0 = arg1;
    if (!word0) goto done2;
    word0 = arg1;
    word1 = frame + 8u;
    word2 = load<U32>(arg1, 0);
    word2 = load<U32>(word2, 24);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
done3:;
    clientmem::popframe(frame, 16);
    return;
done2:;
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 3413
void indirect3413(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    owners1174((input + 32u));
    value1 = load<U32>(input, 24);
    word0 = value1;
    value2 = input + 8u;
    if (word0 == value2) {
        word0 = load<U32>(value2, 0) + 16u;
        goto done3;
    }
    if (value1) {
        value2 = value1;
        word0 = load<U32>(value2, 0) + 20u;
    done3:;
        value1 = word0;
        word0 = value2;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    freeblock(input);
}

// 原函式 3414
void indirect3414(U32 input) {
    U32 value1 = 0, word0, word1;
    owners1174((input + 32u));
    value1 = load<U32>(input, 24);
    word0 = value1;
    input = input + 8u;
    if (word0 == input) {
        word0 = load<U32>(input, 0) + 16u;
        goto done3;
    }
    if (value1) {
        input = value1;
        word0 = load<U32>(input, 0) + 20u;
    done3:;
        value1 = word0;
        word0 = input;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
}

// 原函式 3415
void indirect3415(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    store<U32>(arg2, 0, 4558052u);
    value2 = load<U32>(arg1, 24);
    if (!value2) {
        store<U32>(arg2, 24, 0u);
        goto done2;
    }
    if ((arg1 + 8u) == value2) {
        value2 = arg2 + 8u;
        store<U32>(arg2, 24, value2);
        value3 = load<U32>(arg1, 24);
        word0 = value3;
        word1 = value2;
        word2 = load<U32>(value3, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done2;
    }
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    store<U32>(arg2, 24, reinterpret_cast<U32(*)(U32)>(word2)(value2));
done2:;
    owners1928((arg2 + 32u), (arg1 + 32u));
}

// 原函式 3416
U32 indirect3416(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, word0, word1, word2;
    value1 = newblock(48u);
    store<U32>(value1, 0, 4558052u);
    value2 = load<U32>(input, 24);
    if (!value2) {
        store<U32>(value1, 24, 0u);
        goto done2;
    }
    if ((input + 8u) == value2) {
        value3 = value1 + 8u;
        store<U32>(value1, 24, value3);
        word0 = value2;
        word1 = value3;
        word2 = load<U32>(value2, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done2;
    }
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    store<U32>(value1, 24, reinterpret_cast<U32(*)(U32)>(word2)(value2));
done2:;
    owners1928((value1 + 32u), (input + 32u));
    return value1;
}

// 原函式 3417
void indirect3417(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    store<U32>(input, 0, 4558052u);
    owners1174((input + 32u));
    value1 = load<U32>(input, 24);
    word0 = value1;
    value2 = input + 8u;
    if (word0 == value2) {
        word0 = load<U32>(value2, 0) + 16u;
        goto done3;
    }
    if (value1) {
        value2 = value1;
        word0 = load<U32>(value2, 0) + 20u;
    done3:;
        value1 = word0;
        word0 = value2;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    freeblock(input);
}

// 原函式 3418
U32 indirect3418(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    store<U32>(input, 0, 4558052u);
    owners1174((input + 32u));
    value1 = load<U32>(input, 24);
    word0 = value1;
    value2 = input + 8u;
    if (word0 == value2) {
        word0 = load<U32>(value2, 0) + 16u;
        goto done3;
    }
    if (value1) {
        value2 = value1;
        word0 = load<U32>(value1, 0) + 20u;
    done3:;
        value1 = word0;
        word0 = value2;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    return input;
}

// 原函式 3419
void indirect3419(U32 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, word0;
    U32 word1, word2;
    frame = clientmem::pushframe(16);
    arg2 = load<U32>(arg2, 0);
    if (!arg2) {
        store<U32>(frame, 0, 0u);
        arg1 = load<U32>(arg1, 24);
        if (!arg1) goto done2;
        word0 = arg1;
        word1 = frame;
        word2 = load<U32>(arg1, 0);
        word2 = load<U32>(word2, 24);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done3;
    }
    value5 = load<U32>(arg2, 0);
    if (!value5) {
        value5 = 0u;
        arg2 = 0u;
        goto done5;
    }
    value8 = load<U32>(arg2, 8);
    value10 = value8 + (value5 * 48u);
    arg2 = 0u;
    do {
        if (arg2 > value6) {
            value5 = value7;
            goto done8;
        }
        value2 = arg2 ? (arg2 << 1) : 5u;
        do {
            arg2 = value2;
            value2 = arg2 << 1;
        } while (arg2 <= value6);
        value5 = allocblock((arg2 * 12u));
        if (!value6) goto done11;
        value2 = 0u;
        if (value6 != 1u) {
            value11 = value6 & 1u;
            value12 = value6 & 2147483646u;
            do {
                value4 = value2 * 12u;
                value9 = value5 + value4;
                value4 = value4 + value7;
                store<U64>(value9, 0, load<U64>(value4, 0));
                store<U32>(value9, 8, load<U32>(value4, 8));
                store<U64>(value4, 0, 0ull);
                store<U32>(value4, 8, 0u);
                value4 = (value2 | 1u) * 12u;
                value9 = value5 + value4;
                value4 = value4 + value7;
                store<U32>(value9, 8, load<U32>(value4, 8));
                store<U64>(value9, 0, load<U64>(value4, 0));
                store<U64>(value4, 0, 0ull);
                store<U32>(value4, 8, 0u);
                value2 = value2 + 2u;
                word0 = value2;
            } while (word0 != value12);
            if (!value11) goto done11;
        }
        value2 = value2 * 12u;
        value4 = value5 + value2;
        value2 = value2 + value7;
        store<U64>(value4, 0, load<U64>(value2, 0));
        store<U32>(value4, 8, load<U32>(value2, 8));
        store<U64>(value2, 0, 0ull);
        store<U32>(value2, 8, 0u);
    done11:;
        freeblock(value7);
    done8:;
        value7 = value5 + (value6 * 12u);
        if (S32(load<S8>(value8, 47)) >= 0) {
            store<U64>(value7, 0, load<U64>(value8, 36));
            store<U32>(value7, 8, load<U32>(value8, 44));
            goto done14;
        }
        word1 = load<U32>(value8, 36);
        initterminatedtext(value7, word1, load<U32>(value8, 40));
    done14:;
        ++value6;
        value7 = value5;
        value8 = value8 + 48u;
        word0 = value8;
    } while (word0 != value10);
done5:;
    store<U32>(frame, 8, value5);
    store<U32>(frame, 4, arg2);
    store<U32>(frame, 0, value6);
    store<U32>(frame, 12, frame);
    arg1 = load<U32>(arg1, 24);
    if (!arg1) goto done2;
    word0 = arg1;
    word1 = frame + 12u;
    word2 = load<U32>(arg1, 0);
    word2 = load<U32>(word2, 24);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    arg2 = load<U32>(frame, 8);
    arg1 = load<U32>(frame, 0);
    if (arg1) {
        arg1 = arg2 + (arg1 * 12u);
        do {
            textview{arg2}.release();
            arg2 = arg2 + 12u;
            word0 = arg2;
        } while (word0 != arg1);
        arg2 = load<U32>(frame, 8);
    }
    store<U32>(frame, 0, 0u);
    freeblock(arg2);
done3:;
    clientmem::popframe(frame, 16);
    return;
done2:;
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 3420
void indirect3420(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1, word2;
    store<U32>(arg2, 0, 4557872u);
    value2 = load<U32>(arg1, 24);
    if (!value2) {
        store<U32>(arg2, 24, 0u);
        return;
    }
    if ((arg1 + 8u) == value2) {
        word0 = arg2;
        arg2 = arg2 + 8u;
        store<U32>(word0, 24, arg2);
        arg1 = load<U32>(arg1, 24);
        word0 = arg1;
        word1 = arg2;
        word2 = load<U32>(arg1, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        return;
    }
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    store<U32>(arg2, 24, reinterpret_cast<U32(*)(U32)>(word2)(value2));
}

// 原函式 3421
U32 indirect3421(U32 input) {
    U32 value2 = 0, word0, word1, word2;
    const U32 allocatedblock = newblock(32u);
    store<U32>(allocatedblock, 0, 4557872u);
    value2 = load<U32>(input, 24);
    if (!value2) {
        store<U32>(allocatedblock, 24, 0u);
        return allocatedblock;
    }
    if ((input + 8u) == value2) {
        input = allocatedblock + 8u;
        store<U32>(allocatedblock, 24, input);
        word0 = value2;
        word1 = input;
        word2 = load<U32>(value2, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        return allocatedblock;
    }
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    store<U32>(allocatedblock, 24, reinterpret_cast<U32(*)(U32)>(word2)(value2));
    return allocatedblock;
}

// 原函式 3422
void indirect3422(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    store<U32>(input, 0, 4557872u);
    value1 = load<U32>(input, 24);
    word0 = value1;
    value2 = input + 8u;
    if (word0 == value2) {
        word0 = load<U32>(value2, 0) + 16u;
        goto done3;
    }
    if (value1) {
        value2 = value1;
        word0 = load<U32>(value2, 0) + 20u;
    done3:;
        value1 = word0;
        word0 = value2;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    freeblock(input);
}

// 原函式 3423
U32 indirect3423(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    store<U32>(input, 0, 4557872u);
    value1 = load<U32>(input, 24);
    word0 = value1;
    value2 = input + 8u;
    if (word0 == value2) {
        word0 = load<U32>(value2, 0) + 16u;
        goto done3;
    }
    if (value1) {
        value2 = value1;
        word0 = load<U32>(value1, 0) + 20u;
    done3:;
        value1 = word0;
        word0 = value2;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    return input;
}

// 原函式 3434
void indirect3434(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, word0, word1;
    value1 = load<U32>(input, 40);
    value2 = input + 8u;
    value3 = load<U32>(input, 32);
    if (value3) {
        value3 = value1 + (value3 * 12u);
        do {
            textview{value1}.release();
            value1 = value1 + 12u;
            word0 = value1;
        } while (word0 != value3);
        value1 = load<U32>(input, 40);
    }
    store<U32>(input, 32, 0u);
    freeblock(value1);
    value1 = load<U32>(input, 24);
    if (value2 == value1) {
        word0 = load<U32>(value2, 0) + 16u;
        goto done6;
    }
    if (value1) {
        value2 = value1;
        word0 = load<U32>(value2, 0) + 20u;
    done6:;
        value1 = word0;
        word0 = value2;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    freeblock(input);
}

// 原函式 3435
void indirect3435(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, word0, word1;
    value1 = load<U32>(input, 40);
    value2 = input + 8u;
    value3 = load<U32>(input, 32);
    if (value3) {
        value3 = value1 + (value3 * 12u);
        do {
            textview{value1}.release();
            value1 = value1 + 12u;
            word0 = value1;
        } while (word0 != value3);
        value1 = load<U32>(input, 40);
    }
    store<U32>(input, 32, 0u);
    freeblock(value1);
    input = load<U32>(input, 24);
    if (value2 == input) {
        word0 = load<U32>(value2, 0) + 16u;
        goto done6;
    }
    if (input) {
        value2 = input;
        word0 = load<U32>(value2, 0) + 20u;
    done6:;
        input = word0;
        word0 = value2;
        word1 = load<U32>(input, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
}

// 原函式 3438
void indirect3438(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, word0, word1;
    store<U32>(input, 0, 4557836u);
    value1 = load<U32>(input, 40);
    value2 = input + 8u;
    value3 = load<U32>(input, 32);
    if (value3) {
        value3 = value1 + (value3 * 12u);
        do {
            textview{value1}.release();
            value1 = value1 + 12u;
            word0 = value1;
        } while (word0 != value3);
        value1 = load<U32>(input, 40);
    }
    store<U32>(input, 32, 0u);
    freeblock(value1);
    value1 = load<U32>(input, 24);
    if (value2 == value1) {
        word0 = load<U32>(value2, 0) + 16u;
        goto done6;
    }
    if (value1) {
        value2 = value1;
        word0 = load<U32>(value2, 0) + 20u;
    done6:;
        value1 = word0;
        word0 = value2;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    freeblock(input);
}

// 原函式 3439
U32 indirect3439(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, word0, word1;
    store<U32>(input, 0, 4557836u);
    value1 = load<U32>(input, 40);
    value2 = input + 8u;
    value3 = load<U32>(input, 32);
    if (value3) {
        value3 = value1 + (value3 * 12u);
        do {
            textview{value1}.release();
            value1 = value1 + 12u;
            word0 = value1;
        } while (word0 != value3);
        value1 = load<U32>(input, 40);
    }
    store<U32>(input, 32, 0u);
    freeblock(value1);
    value1 = load<U32>(input, 24);
    if (value2 == value1) {
        word0 = load<U32>(value2, 0) + 16u;
        goto done6;
    }
    if (value1) {
        value2 = value1;
        word0 = load<U32>(value2, 0) + 20u;
    done6:;
        value1 = word0;
        word0 = value2;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    return input;
}

// 原函式 3440
void indirect3440(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 word0, word1, word2, word3;
    frame = clientmem::pushframe(160);
    value9 = load<U32>(arg2, 0);
    if (!value9) {
        store<U32>(frame, 96, 0u);
        arg1 = load<U32>(arg1, 24);
        if (!arg1) goto done5;
        word0 = arg1;
        word1 = frame + 96u;
        word2 = load<U32>(arg1, 0);
        word2 = load<U32>(word2, 24);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done2;
    }
    store<U32>(frame, 88, 0u);
    store<U64>(frame, 80, 0ull);
    arg2 = load<U32>(value9, 0);
    if (arg2) {
        value8 = load<U32>(value9, 8);
        value11 = value8 + (arg2 * 48u);
        arg2 = 0u;
        do {
            if (arg2 > value6) {
                value5 = value7;
                goto done9;
            }
            value3 = arg2 ? (arg2 << 1) : 5u;
            do {
                arg2 = value3;
                value3 = arg2 << 1;
            } while (arg2 <= value6);
            value5 = allocblock((arg2 * 12u));
            if (!value6) goto done12;
            value3 = 0u;
            if (value6 != 1u) {
                value12 = value6 & 1u;
                value13 = value6 & 2147483646u;
                do {
                    value4 = value3 * 12u;
                    value10 = value5 + value4;
                    value4 = value4 + value7;
                    store<U64>(value10, 0, load<U64>(value4, 0));
                    store<U32>(value10, 8, load<U32>(value4, 8));
                    store<U64>(value4, 0, 0ull);
                    store<U32>(value4, 8, 0u);
                    value4 = (value3 | 1u) * 12u;
                    value10 = value5 + value4;
                    value4 = value4 + value7;
                    store<U32>(value10, 8, load<U32>(value4, 8));
                    store<U64>(value10, 0, load<U64>(value4, 0));
                    store<U64>(value4, 0, 0ull);
                    store<U32>(value4, 8, 0u);
                    value3 = value3 + 2u;
                    word0 = value3;
                } while (word0 != value13);
                if (!value12) goto done12;
            }
            value3 = value3 * 12u;
            value4 = value5 + value3;
            value3 = value3 + value7;
            store<U64>(value4, 0, load<U64>(value3, 0));
            store<U32>(value4, 8, load<U32>(value3, 8));
            store<U64>(value3, 0, 0ull);
            store<U32>(value3, 8, 0u);
        done12:;
            freeblock(value7);
            store<U32>(frame, 88, value5);
            store<U32>(frame, 84, arg2);
        done9:;
            value7 = value5 + (value6 * 12u);
            if (S32(load<S8>(value8, 47)) >= 0) {
                store<U64>(value7, 0, load<U64>(value8, 36));
                store<U32>(value7, 8, load<U32>(value8, 44));
                goto done15;
            }
            word1 = load<U32>(value8, 36);
            initterminatedtext(value7, word1, load<U32>(value8, 40));
        done15:;
            ++value6;
            value7 = value5;
            value8 = value8 + 48u;
            word1 = value8;
        } while (value11 != word1);
        goto done4;
    }
    store<U32>(frame, 72, 0u);
    store<U64>(frame, 64, 0ull);
    goto done3;
done5:;
    browserhooks413();
    __builtin_trap();
done4:;
    store<U32>(frame, 80, value6);
    arg2 = load<U32>(value9, 8);
    value5 = load<U32>(value9, 0);
    store<U32>(frame, 72, 0u);
    store<U64>(frame, 64, 0ull);
    if (!value5) goto done3;
    value5 = arg2 + (value5 * 48u);
    do {
        owners1413((frame + 64u), arg2);
        arg2 = arg2 + 48u;
        word0 = arg2;
    } while (word0 != value5);
done3:;
    word0 = frame;
    arg2 = load<U32>(arg1, 24);
    if (arg2) {
        arg1 = arg1 + 8u;
        if (arg1 == arg2) {
            store<U32>(frame, 16, frame);
            word1 = arg1;
            word2 = frame;
            word3 = load<U32>(arg1, 0);
            word3 = load<U32>(word3, 12);
            reinterpret_cast<void(*)(U32, U32)>(word3)(word1, word2);
            value3 = load<U32>(frame, 16);
            goto done18;
        }
        word2 = load<U32>(arg2, 0);
        word2 = load<U32>(word2, 8);
        word1 = reinterpret_cast<U32(*)(U32)>(word2)(arg2);
        goto done19;
    }
    word1 = 0u;
done19:;
    value3 = word1;
    store<U32>(word0, 16, word1);
done18:;
    store<U64>(frame, 28, load<U64>(frame, 68));
    store<U32>(frame, 24, load<U32>(frame, 64));
    store<U32>(frame, 72, 0u);
    store<U64>(frame, 64, 0ull);
    arg1 = newblock(48u);
    store<U32>(arg1, 0, 4558052u);
    if (!value3) {
        store<U32>(arg1, 24, 0u);
        goto done21;
    }
    if (frame == value3) {
        arg2 = arg1 + 8u;
        store<U32>(arg1, 24, arg2);
        word0 = frame;
        word1 = arg2;
        word2 = load<U32>(frame, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done21;
    }
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    store<U32>(arg1, 24, reinterpret_cast<U32(*)(U32)>(word2)(value3));
done21:;
    store<U32>(arg1, 32, load<U32>(frame, 24));
    store<U32>(arg1, 36, load<U32>(frame, 28));
    store<U32>(arg1, 40, load<U32>(frame, 32));
    store<U32>(frame, 32, 0u);
    store<U64>(frame, 24, 0ull);
    store<U32>(frame, 56, arg1);
    switch (load<U32>(frame, 80)) {
        case 0: goto done27;
        case 1: goto done26;
        default: goto done25;
    }
done27:;
    store<U32>(frame, 96, 0u);
    word0 = arg1;
    word1 = frame + 96u;
    word2 = load<U32>(arg1, 0);
    word2 = load<U32>(word2, 24);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    goto done24;
done26:;
    store<U32>(frame, 96, (frame + 80u));
    word0 = arg1;
    word1 = frame + 96u;
    word2 = load<U32>(arg1, 0);
    word2 = load<U32>(word2, 24);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    goto done24;
done25:;
    word1 = load<U32>(arg1, 0);
    word1 = load<U32>(word1, 8);
    arg2 = reinterpret_cast<U32(*)(U32)>(word1)(arg1);
    store<U64>(frame, 124, load<U64>(frame, 84));
    store<U32>(frame, 112, arg2);
    arg1 = load<U32>(frame, 80);
    store<U32>(frame, 80, 0u);
    store<U32>(frame, 120, arg1);
    store<U64>(frame, 84, 0ull);
    arg1 = newblock(48u);
    store<U32>(arg1, 0, 4557836u);
    if (!arg2) {
        store<U32>(arg1, 24, 0u);
        goto done28;
    }
    if ((frame + 96u) == arg2) {
        arg2 = arg1 + 8u;
        store<U32>(arg1, 24, arg2);
        word0 = frame + 96u;
        word1 = arg2;
        word2 = load<U32>(frame, 96);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done28;
    }
    word2 = load<U32>(arg2, 0);
    word2 = load<U32>(word2, 8);
    store<U32>(arg1, 24, reinterpret_cast<U32(*)(U32)>(word2)(arg2));
done28:;
    store<U32>(arg1, 32, load<U32>(frame, 120));
    store<U32>(arg1, 36, load<U32>(frame, 124));
    store<U32>(arg1, 40, load<U32>(frame, 128));
    store<U32>(frame, 128, 0u);
    store<U64>(frame, 120, 0ull);
    store<U32>(frame, 152, arg1);
    arg1 = frame + 136u;
    strings1414(364457u, arg1);
    arg2 = load<U32>(frame, 152);
    if (arg1 == arg2) {
        arg2 = frame + 136u;
        word0 = load<U32>(frame, 136) + 16u;
        goto done32;
    }
    if (arg2) {
        word0 = load<U32>(arg2, 0) + 20u;
    done32:;
        arg1 = word0;
        word0 = arg2;
        word1 = load<U32>(arg1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    arg2 = load<U32>(frame, 128);
    arg1 = load<U32>(frame, 120);
    if (arg1) {
        arg1 = arg2 + (arg1 * 12u);
        do {
            textview{arg2}.release();
            arg2 = arg2 + 12u;
            word0 = arg2;
        } while (word0 != arg1);
        arg2 = load<U32>(frame, 128);
    }
    store<U32>(frame, 120, 0u);
    freeblock(arg2);
    arg2 = load<U32>(frame, 112);
    if (arg2 == (frame + 96u)) {
        arg2 = frame + 96u;
        word0 = load<U32>(frame, 96) + 16u;
        goto done37;
    }
    if (!arg2) goto done24;
    word0 = load<U32>(arg2, 0) + 20u;
done37:;
    arg1 = word0;
    word0 = arg2;
    word1 = load<U32>(arg1, 0);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
done24:;
    arg2 = load<U32>(frame, 56);
    if (arg2 == (frame + 40u)) {
        arg2 = frame + 40u;
        word0 = load<U32>(frame, 40) + 16u;
        goto done40;
    }
    if (arg2) {
        word0 = load<U32>(arg2, 0) + 20u;
    done40:;
        arg1 = word0;
        word0 = arg2;
        word1 = load<U32>(arg1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    arg2 = load<U32>(frame, 32);
    arg1 = load<U32>(frame, 24);
    if (arg1) {
        arg1 = arg2 + (arg1 * 48u);
        do {
            textview{arg2, 36}.release();
            textview{arg2, 24}.release();
            textview{arg2, 12}.release();
            textview{arg2}.release();
            arg2 = arg2 + 48u;
            word0 = arg2;
        } while (word0 != arg1);
        arg2 = load<U32>(frame, 32);
    }
    store<U32>(frame, 24, 0u);
    freeblock(arg2);
    arg2 = load<U32>(frame, 16);
    if (frame == arg2) {
        arg2 = frame;
        word0 = load<U32>(frame, 0) + 16u;
        goto done49;
    }
    if (arg2) {
        word0 = load<U32>(arg2, 0) + 20u;
    done49:;
        arg1 = word0;
        word0 = arg2;
        word1 = load<U32>(arg1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    freeblock(load<U32>(frame, 72));
    arg2 = load<U32>(frame, 88);
    arg1 = load<U32>(frame, 80);
    if (arg1) {
        arg1 = arg2 + (arg1 * 12u);
        do {
            textview{arg2}.release();
            arg2 = arg2 + 12u;
            word0 = arg2;
        } while (word0 != arg1);
        arg2 = load<U32>(frame, 88);
    }
    store<U32>(frame, 80, 0u);
    freeblock(arg2);
done2:;
    clientmem::popframe(frame, 160);
}

// 原函式 3441
void indirect3441(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1, word2;
    store<U32>(arg2, 0, 4558016u);
    value2 = load<U32>(arg1, 24);
    if (!value2) {
        store<U32>(arg2, 24, 0u);
        return;
    }
    if ((arg1 + 8u) == value2) {
        word0 = arg2;
        arg2 = arg2 + 8u;
        store<U32>(word0, 24, arg2);
        arg1 = load<U32>(arg1, 24);
        word0 = arg1;
        word1 = arg2;
        word2 = load<U32>(arg1, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        return;
    }
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    store<U32>(arg2, 24, reinterpret_cast<U32(*)(U32)>(word2)(value2));
}

// 原函式 3442
U32 indirect3442(U32 input) {
    U32 value2 = 0, word0, word1, word2;
    const U32 allocatedblock = newblock(32u);
    store<U32>(allocatedblock, 0, 4558016u);
    value2 = load<U32>(input, 24);
    if (!value2) {
        store<U32>(allocatedblock, 24, 0u);
        return allocatedblock;
    }
    if ((input + 8u) == value2) {
        input = allocatedblock + 8u;
        store<U32>(allocatedblock, 24, input);
        word0 = value2;
        word1 = input;
        word2 = load<U32>(value2, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        return allocatedblock;
    }
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    store<U32>(allocatedblock, 24, reinterpret_cast<U32(*)(U32)>(word2)(value2));
    return allocatedblock;
}

// 原函式 3443
void indirect3443(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    store<U32>(input, 0, 4558016u);
    value1 = load<U32>(input, 24);
    word0 = value1;
    value2 = input + 8u;
    if (word0 == value2) {
        word0 = load<U32>(value2, 0) + 16u;
        goto done3;
    }
    if (value1) {
        value2 = value1;
        word0 = load<U32>(value2, 0) + 20u;
    done3:;
        value1 = word0;
        word0 = value2;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    freeblock(input);
}

// 原函式 3444
U32 indirect3444(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    store<U32>(input, 0, 4558016u);
    value1 = load<U32>(input, 24);
    word0 = value1;
    value2 = input + 8u;
    if (word0 == value2) {
        word0 = load<U32>(value2, 0) + 16u;
        goto done3;
    }
    if (value1) {
        value2 = value1;
        word0 = load<U32>(value1, 0) + 20u;
    done3:;
        value1 = word0;
        word0 = value2;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    return input;
}

// 原函式 3445
void indirect3445(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, word0, word1, word2;
    frame = clientmem::pushframe(16);
    arg2 = load<U32>(arg2, 0);
    word0 = arg2;
    if (!word0) {
        store<U32>(frame, 4, 0u);
        arg1 = load<U32>(arg1, 40);
        word0 = arg1;
        if (!word0) goto done2;
        word0 = arg1;
        word1 = frame + 4u;
        word2 = load<U32>(arg1, 0);
        word2 = load<U32>(word2, 24);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done3;
    }
    value3 = load<U32>(arg2, 0);
    if (value3) {
        value4 = load<U32>(arg2, 8);
        value8 = value4 + (value3 * 48u);
        word0 = load<U32>(arg1, 12);
        arg2 = load<U8>(arg1, 19);
        word1 = arg2;
        arg2 = S32(S8(arg2)) < 0;
        value6 = arg2 ? word0 : word1;
        word0 = load<U32>(arg1, 8);
        value7 = arg2 ? word0 : (arg1 + 8u);
        do {
            word0 = load<U32>(value4, 40);
            value5 = load<U8>(value4, 47);
            value9 = S32((value5 << 24)) >> (24 & 31);
            value3 = S32(value9) < 0;
            arg2 = value3 ? word0 : value5;
            word0 = arg2;
            if (!word0) goto done7;
            if (arg2 != value6) goto done7;
            arg2 = value4 + 36u;
            if (!value3) {
                value3 = value7;
                if (!value9) goto done8;
                do {
                    word0 = load<U8>(arg2, 0);
                    if (word0 != U32(load<U8>(value3, 0))) goto done7;
                    ++value3;
                    ++arg2;
                    --value5;
                } while (value5);
                goto done8;
            }
            word0 = load<U32>(arg2, 0);
            if (comparebytes(word0, value7, value6)) goto done7;
        done8:;
            store<U32>(frame, 8, value4);
            arg1 = load<U32>(arg1, 40);
            word0 = arg1;
            if (!word0) goto done2;
            word0 = arg1;
            word1 = frame + 8u;
            word2 = load<U32>(arg1, 0);
            word2 = load<U32>(word2, 24);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
            goto done3;
        done7:;
            value4 = value4 + 48u;
            word0 = value4;
        } while (word0 != value8);
    }
    store<U32>(frame, 12, 0u);
    arg1 = load<U32>(arg1, 40);
    word0 = arg1;
    if (!word0) goto done2;
    word0 = arg1;
    word1 = frame + 12u;
    word2 = load<U32>(arg1, 0);
    word2 = load<U32>(word2, 24);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
done3:;
    clientmem::popframe(frame, 16);
    return;
done2:;
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 3446
void indirect3446(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    value1 = load<U32>(input, 40);
    word0 = value1;
    value2 = input + 24u;
    if (word0 == value2) {
        word0 = load<U32>(value2, 0) + 16u;
        goto done3;
    }
    if (value1) {
        value2 = value1;
        word0 = load<U32>(value2, 0) + 20u;
    done3:;
        value1 = word0;
        word0 = value2;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    textview{input, 8}.release();
    freeblock(input);
}

// 原函式 3447
void indirect3447(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    value1 = load<U32>(input, 40);
    word0 = value1;
    value2 = input + 24u;
    if (word0 == value2) {
        word0 = load<U32>(value2, 0) + 16u;
        goto done3;
    }
    if (value1) {
        value2 = value1;
        word0 = load<U32>(value2, 0) + 20u;
    done3:;
        value1 = word0;
        word0 = value2;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    textview{input, 8}.release();
}

// 原函式 3448
void indirect3448(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    store<U32>(arg2, 0, 4557800u);
    value2 = arg2 + 8u;
    if (S32(load<S8>(arg1, 19)) >= 0) {
        value3 = arg1 + 8u;
        store<U64>(value2, 0, load<U64>(value3, 0));
        store<U32>(value2, 8, load<U32>(value3, 8));
        goto done2;
    }
    word1 = load<U32>(arg1, 8);
    initterminatedtext(value2, word1, load<U32>(arg1, 12));
done2:;
    value2 = load<U32>(arg1, 40);
    if (!value2) {
        store<U32>(arg2, 40, 0u);
        return;
    }
    if ((arg1 + 24u) == value2) {
        word0 = arg2;
        arg2 = arg2 + 24u;
        store<U32>(word0, 40, arg2);
        arg1 = load<U32>(arg1, 40);
        word0 = arg1;
        word1 = arg2;
        word2 = load<U32>(arg1, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        return;
    }
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    store<U32>(arg2, 40, reinterpret_cast<U32(*)(U32)>(word2)(value2));
}

// 原函式 3449
U32 indirect3449(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, word0, word1, word2;
    value2 = newblock(48u);
    store<U32>(value2, 0, 4557800u);
    value1 = value2 + 8u;
    if (S32(load<S8>(input, 19)) >= 0) {
        value3 = input + 8u;
        store<U64>(value1, 0, load<U64>(value3, 0));
        store<U32>(value1, 8, load<U32>(value3, 8));
        goto done2;
    }
    word1 = load<U32>(input, 8);
    initterminatedtext(value1, word1, load<U32>(input, 12));
done2:;
    value1 = load<U32>(input, 40);
    if (!value1) {
        store<U32>(value2, 40, 0u);
        return value2;
    }
    if ((input + 24u) == value1) {
        input = value2 + 24u;
        store<U32>(value2, 40, input);
        word0 = value1;
        word1 = input;
        word2 = load<U32>(value1, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        return value2;
    }
    word2 = load<U32>(value1, 0);
    word2 = load<U32>(word2, 8);
    store<U32>(value2, 40, reinterpret_cast<U32(*)(U32)>(word2)(value1));
    return value2;
}

// 原函式 3450
void indirect3450(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    store<U32>(input, 0, 4557800u);
    value1 = load<U32>(input, 40);
    word0 = value1;
    value2 = input + 24u;
    if (word0 == value2) {
        word0 = load<U32>(value2, 0) + 16u;
        goto done3;
    }
    if (value1) {
        value2 = value1;
        word0 = load<U32>(value2, 0) + 20u;
    done3:;
        value1 = word0;
        word0 = value2;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    textview{input, 8}.release();
    freeblock(input);
}

// 原函式 3451
U32 indirect3451(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    store<U32>(input, 0, 4557800u);
    value1 = load<U32>(input, 40);
    word0 = value1;
    value2 = input + 24u;
    if (word0 == value2) {
        word0 = load<U32>(value2, 0) + 16u;
        goto done3;
    }
    if (value1) {
        value2 = value1;
        word0 = load<U32>(value2, 0) + 20u;
    done3:;
        value1 = word0;
        word0 = value2;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    textview{input, 8}.release();
    return input;
}

// 原函式 3454
void indirect3454(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1, word2;
    store<U32>(arg2, 0, 4557728u);
    value2 = load<U32>(arg1, 24);
    if (!value2) {
        store<U32>(arg2, 24, 0u);
        return;
    }
    if ((arg1 + 8u) == value2) {
        word0 = arg2;
        arg2 = arg2 + 8u;
        store<U32>(word0, 24, arg2);
        arg1 = load<U32>(arg1, 24);
        word0 = arg1;
        word1 = arg2;
        word2 = load<U32>(arg1, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        return;
    }
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    store<U32>(arg2, 24, reinterpret_cast<U32(*)(U32)>(word2)(value2));
}

// 原函式 3455
U32 indirect3455(U32 input) {
    U32 value2 = 0, word0, word1, word2;
    const U32 allocatedblock = newblock(32u);
    store<U32>(allocatedblock, 0, 4557728u);
    value2 = load<U32>(input, 24);
    if (!value2) {
        store<U32>(allocatedblock, 24, 0u);
        return allocatedblock;
    }
    if ((input + 8u) == value2) {
        input = allocatedblock + 8u;
        store<U32>(allocatedblock, 24, input);
        word0 = value2;
        word1 = input;
        word2 = load<U32>(value2, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        return allocatedblock;
    }
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    store<U32>(allocatedblock, 24, reinterpret_cast<U32(*)(U32)>(word2)(value2));
    return allocatedblock;
}

// 原函式 3456
void indirect3456(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    store<U32>(input, 0, 4557728u);
    value1 = load<U32>(input, 24);
    word0 = value1;
    value2 = input + 8u;
    if (word0 == value2) {
        word0 = load<U32>(value2, 0) + 16u;
        goto done3;
    }
    if (value1) {
        value2 = value1;
        word0 = load<U32>(value2, 0) + 20u;
    done3:;
        value1 = word0;
        word0 = value2;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    freeblock(input);
}

// 原函式 3457
U32 indirect3457(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    store<U32>(input, 0, 4557728u);
    value1 = load<U32>(input, 24);
    word0 = value1;
    value2 = input + 8u;
    if (word0 == value2) {
        word0 = load<U32>(value2, 0) + 16u;
        goto done3;
    }
    if (value1) {
        value2 = value1;
        word0 = load<U32>(value1, 0) + 20u;
    done3:;
        value1 = word0;
        word0 = value2;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    return input;
}

// 原函式 3458
void indirect3458(U32 arg1, U32 arg2) {
    U32 word0, word1, word2;
    arg2 = clientmem::pushframe(16);
    recordwriters381(400244u, 0u);
    store<U32>(arg2, 12, 0u);
    arg1 = load<U32>(arg1, 24);
    if (!arg1) {
        browserhooks413();
        __builtin_trap();
    }
    word0 = arg1;
    word1 = arg2 + 12u;
    word2 = load<U32>(arg1, 0);
    word2 = load<U32>(word2, 24);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg2, 16);
}

// 原函式 3459
void indirect3459(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1, word2;
    store<U32>(arg2, 0, 4557764u);
    value2 = load<U32>(arg1, 24);
    if (!value2) {
        store<U32>(arg2, 24, 0u);
        return;
    }
    if ((arg1 + 8u) == value2) {
        word0 = arg2;
        arg2 = arg2 + 8u;
        store<U32>(word0, 24, arg2);
        arg1 = load<U32>(arg1, 24);
        word0 = arg1;
        word1 = arg2;
        word2 = load<U32>(arg1, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        return;
    }
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    store<U32>(arg2, 24, reinterpret_cast<U32(*)(U32)>(word2)(value2));
}

// 原函式 3460
U32 indirect3460(U32 input) {
    U32 value2 = 0, word0, word1, word2;
    const U32 allocatedblock = newblock(32u);
    store<U32>(allocatedblock, 0, 4557764u);
    value2 = load<U32>(input, 24);
    if (!value2) {
        store<U32>(allocatedblock, 24, 0u);
        return allocatedblock;
    }
    if ((input + 8u) == value2) {
        input = allocatedblock + 8u;
        store<U32>(allocatedblock, 24, input);
        word0 = value2;
        word1 = input;
        word2 = load<U32>(value2, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        return allocatedblock;
    }
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    store<U32>(allocatedblock, 24, reinterpret_cast<U32(*)(U32)>(word2)(value2));
    return allocatedblock;
}

// 原函式 3461
void indirect3461(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    store<U32>(input, 0, 4557764u);
    value1 = load<U32>(input, 24);
    word0 = value1;
    value2 = input + 8u;
    if (word0 == value2) {
        word0 = load<U32>(value2, 0) + 16u;
        goto done3;
    }
    if (value1) {
        value2 = value1;
        word0 = load<U32>(value2, 0) + 20u;
    done3:;
        value1 = word0;
        word0 = value2;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    freeblock(input);
}

// 原函式 3462
U32 indirect3462(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    store<U32>(input, 0, 4557764u);
    value1 = load<U32>(input, 24);
    word0 = value1;
    value2 = input + 8u;
    if (word0 == value2) {
        word0 = load<U32>(value2, 0) + 16u;
        goto done3;
    }
    if (value1) {
        value2 = value1;
        word0 = load<U32>(value1, 0) + 20u;
    done3:;
        value1 = word0;
        word0 = value2;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    return input;
}

// 原函式 3465
void indirect3465(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, word0, word1, word2;
    U64 value6 = 0;
    frame = clientmem::pushframe(48);
    value4 = load<U32>(arg2, 0);
    word0 = load<U32>(value4, 24);
    value6 = load<U64>(word0, 0);
    arg2 = U32(value6);
    value5 = U32((value6 >> (32ull & 63)));
    if (value5 == 7u) {
        value5 = load<U32>(value4, 28);
        if (comparebytes(arg2, 383566u, 7u)) goto done3;
        word0 = load<U32>(value5, 8);
        arg2 = word0 + (load<U32>(arg3, 0) * 924u);
        if (load<U8>(arg2, 920)) goto done2;
        word0 = load<U32>(value4, 32);
        value4 = load<U32>(word0, 0);
        word0 = load<U32>(value4, 120);
        owners871(word0, load<U32>(value4, 128), arg2);
        store<U8>(arg1, 48, 0u);
        store<U8>(arg1, 0, 0u);
        store<U32>(frame, 32, arg1);
        arg1 = load<U8>(arg3, 24);
        if (arg1 == 255u) goto done2;
        store<U32>(frame, 40, (frame + 32u));
        word0 = frame + 40u;
        word1 = arg3 + 4u;
        word2 = load<U32>(((arg1 << 2) + 4554532u), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        clientmem::popframe(frame, 48);
        return;
    }
    store<U32>(frame, 20, arg2);
    store<U32>(frame, 16, value5);
    browserhooks436(377046u, (frame + 16u));
    __builtin_trap();
done3:;
    store<U32>(frame, 4, arg2);
    store<U32>(frame, 0, 7u);
    browserhooks436(377046u, frame);
    __builtin_trap();
done2:;
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 3469
void indirect3469(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    value1 = load<U32>((input + 1848u), 0u);
    value2 = load<U32>(input, 1840);
    if (value2) {
        value2 = value1 + (value2 * 12u);
        do {
            textview{value1}.release();
            value1 = value1 + 12u;
            word0 = value1;
        } while (word0 != value2);
        value1 = load<U32>(input, 1848);
    }
    store<U32>(input, 1840, 0u);
    freeblock(value1);
    value1 = load<U32>(input, 1816);
    store<U32>(input, 1816, 0u);
    if (value1) {
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    textview{input, 1780}.release();
    textview{input, 1768}.release();
    store<U32>(input, 0, 4423572u);
    word0 = components1225((input + 8u));
    freeblock(input);
}

// 原函式 3470
U32 indirect3470(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    value1 = load<U32>((input + 1848u), 0u);
    value2 = load<U32>(input, 1840);
    if (value2) {
        value2 = value1 + (value2 * 12u);
        do {
            textview{value1}.release();
            value1 = value1 + 12u;
            word0 = value1;
        } while (word0 != value2);
        value1 = load<U32>(input, 1848);
    }
    store<U32>(input, 1840, 0u);
    freeblock(value1);
    value1 = load<U32>(input, 1816);
    store<U32>(input, 1816, 0u);
    if (value1) {
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    textview{input, 1780}.release();
    textview{input, 1768}.release();
    store<U32>(input, 0, 4423572u);
    word0 = components1225((input + 8u));
    return input;
}

// 原函式 3474
void indirect3474(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, word0, word1, word2;
    U64 value6 = 0;
    frame = clientmem::pushframe(48);
    value4 = load<U32>(arg2, 0);
    word0 = load<U32>(value4, 12);
    value6 = load<U64>(word0, 0);
    arg2 = U32(value6);
    value5 = U32((value6 >> (32ull & 63)));
    if (value5 == 8u) {
        value5 = load<U32>(value4, 16);
        if (comparebytes(arg2, 395146u, 8u)) goto done3;
        word0 = load<U32>(value5, 8);
        arg2 = word0 + (load<U32>(arg3, 0) * 924u);
        if (load<U8>(arg2, 920)) goto done2;
        word0 = load<U32>(value4, 20);
        value4 = load<U32>(word0, 0);
        word0 = load<U32>(value4, 120);
        owners871(word0, load<U32>(value4, 128), arg2);
        store<U8>(arg1, 48, 0u);
        store<U8>(arg1, 0, 0u);
        store<U32>(frame, 32, arg1);
        arg1 = load<U8>(arg3, 24);
        if (arg1 == 255u) goto done2;
        store<U32>(frame, 40, (frame + 32u));
        word0 = frame + 40u;
        word1 = arg3 + 4u;
        word2 = load<U32>(((arg1 << 2) + 4554520u), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        clientmem::popframe(frame, 48);
        return;
    }
    store<U32>(frame, 20, arg2);
    store<U32>(frame, 16, value5);
    browserhooks436(377046u, (frame + 16u));
    __builtin_trap();
done3:;
    store<U32>(frame, 4, arg2);
    store<U32>(frame, 0, 8u);
    browserhooks436(377046u, frame);
    __builtin_trap();
done2:;
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 3480
void indirect3480(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, word0, word1, word2;
    U64 value6 = 0;
    frame = clientmem::pushframe(48);
    value4 = load<U32>(arg2, 0);
    word0 = load<U32>(value4, 0);
    value6 = load<U64>(word0, 0);
    arg2 = U32(value6);
    value5 = U32((value6 >> (32ull & 63)));
    if (value5 == 4u) {
        value5 = load<U32>(value4, 4);
        if (comparebytes(arg2, 388473u, 4u)) goto done3;
        word0 = load<U32>(value5, 8);
        arg2 = word0 + (load<U32>(arg3, 0) * 924u);
        if (load<U8>(arg2, 920)) goto done2;
        word0 = load<U32>(value4, 8);
        value4 = load<U32>(word0, 0);
        word0 = load<U32>(value4, 120);
        owners871(word0, load<U32>(value4, 128), arg2);
        store<U8>(arg1, 48, 0u);
        store<U8>(arg1, 0, 0u);
        store<U32>(frame, 32, arg1);
        arg1 = load<U8>(arg3, 24);
        if (arg1 == 255u) goto done2;
        store<U32>(frame, 40, (frame + 32u));
        word0 = frame + 40u;
        word1 = arg3 + 4u;
        word2 = load<U32>(((arg1 << 2) + 4554508u), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        clientmem::popframe(frame, 48);
        return;
    }
    store<U32>(frame, 20, arg2);
    store<U32>(frame, 16, value5);
    browserhooks436(377046u, (frame + 16u));
    __builtin_trap();
done3:;
    store<U32>(frame, 4, arg2);
    store<U32>(frame, 0, 4u);
    browserhooks436(377046u, frame);
    __builtin_trap();
done2:;
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 3482
void indirect3482(U32 input) {
    U32 value1 = 0, word0, word1;
    input = load<U32>(6304904u, 0);
    if (input == 6304888u) {
        word0 = load<U32>(6304888u, 0) + 16u;
        goto done3;
    }
    if (input) {
        word0 = load<U32>(input, 0) + 20u;
    done3:;
        value1 = word0;
        word0 = input;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(6304872u, 0, 0u);
    freeblock(load<U32>(6304880u, 0));
    word0 = owners370(6304200u);
    textview{6304172u}.release();
    textview{6304124u}.release();
    textview{6304076u}.release();
}

// 原函式 3486
void indirect3486(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 word0, word1, word2;
    U64 value9 = 0;
    frame = clientmem::pushframe(48);
    value7 = load<U32>(arg2, 0);
    word0 = load<U32>(value7, 72);
    value9 = load<U64>(word0, 0);
    arg2 = U32(value9);
    value5 = U32((value9 >> (32ull & 63)));
    if (value5 == 4u) {
        value5 = load<U32>(value7, 76);
        if (comparebytes(arg2, 395181u, 4u)) goto done4;
        word0 = load<U32>(value5, 8);
        value5 = word0 + (load<U32>(arg3, 0) * 924u);
        if (load<U8>(value5, 920)) goto done3;
        store<U64>(frame, 40, load<U64>(arg3, 4));
        value6 = value5 + 360u;
        arg2 = value5 + 60u;
        value4 = load<U32>(value5, 364);
        if (!value4) goto done7;
        word0 = (value4 + load<U32>(value6, 0)) - 1u;
        if (load<U8>(word0, 0)) goto done7;
        value4 = load<U32>(arg2, 260);
        if (!value4) goto done2;
        word0 = (load<U32>(arg2, 256) + (value4 << 3)) - 8u;
        store<U64>(word0, 0, load<U64>(frame, 40));
        goto done6;
    done7:;
        store<U32>(arg2, 400, load<U32>(arg2, 260));
        browserhooks395((arg2 + 256u), (frame + 40u));
        store<U8>(frame, 32, 0u);
        browserhooks380(value6, (frame + 32u));
        if (((U32(load<U8>(arg2, 404)) - 1u) & 255u) <= 1u) {
            store<U8>(arg2, 404, 0u);
        }
        store<U32>(arg2, 392, 4u);
    done6:;
        if (load<U8>(arg2, 416)) {
            value4 = load<U32>(arg2, 408);
            if (!value4) goto done10;
            value8 = load<U32>(value4, 0);
            store<U32>(value4, 0, (value8 - 1u));
            if (value8 != 1u) goto done10;
            indirect371((value4 + 4u));
            freeblock(value4);
        done10:;
            store<U8>(arg2, 416, 0u);
        }
        if (load<U8>(arg2, 424)) {
            value4 = load<U32>(arg2, 420);
            if (value4 != 4294967295u) {
                releasepathid(value4);
                store<U32>(arg2, 420, 4294967295u);
            }
            store<U8>(arg2, 424, 0u);
        }
        store<U64>(frame, 40, load<U64>(arg3, 12));
        recordwriters387(arg2);
        browserhooks395((arg2 + 256u), (frame + 40u));
        store<U8>(frame, 32, 1u);
        browserhooks380(value6, (frame + 32u));
        store<U32>(arg2, 396, (load<U32>(arg2, 396) | 1u));
        if (load<U8>(arg2, 416)) {
            value4 = load<U32>(arg2, 408);
            if (!value4) goto done14;
            value6 = load<U32>(value4, 0);
            store<U32>(value4, 0, (value6 - 1u));
            if (value6 != 1u) goto done14;
            indirect371((value4 + 4u));
            freeblock(value4);
        done14:;
            store<U8>(arg2, 416, 0u);
        }
        if (load<U8>(arg2, 424)) {
            value4 = load<U32>(arg2, 420);
            if (value4 != 4294967295u) {
                releasepathid(value4);
                store<U32>(arg2, 420, 4294967295u);
            }
            store<U8>(arg2, 424, 0u);
        }
        word0 = load<U32>(value7, 80);
        arg2 = load<U32>(word0, 0);
        word0 = load<U32>(arg2, 120);
        owners871(word0, load<U32>(arg2, 128), value5);
        store<U8>(arg1, 48, 0u);
        store<U8>(arg1, 0, 0u);
        store<U32>(frame, 32, arg1);
        arg1 = load<U8>(arg3, 40);
        if (arg1 == 255u) goto done3;
        store<U32>(frame, 40, (frame + 32u));
        word0 = frame + 40u;
        word1 = arg3 + 20u;
        word2 = load<U32>(((arg1 << 2) + 4554496u), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        clientmem::popframe(frame, 48);
        return;
    }
    store<U32>(frame, 20, arg2);
    store<U32>(frame, 16, value5);
    browserhooks436(377046u, (frame + 16u));
    __builtin_trap();
done4:;
    store<U32>(frame, 4, arg2);
    store<U32>(frame, 0, 4u);
    browserhooks436(377046u, frame);
    __builtin_trap();
done3:;
    browserhooks413();
    __builtin_trap();
done2:;
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 3494
void indirect3494(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, word0, word1, word2;
    F32 value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U64 value14 = 0;
    frame = clientmem::pushframe(80);
    value7 = load<U32>(arg2, 0);
    word0 = load<U32>(value7, 60);
    value14 = load<U64>(word0, 0);
    arg2 = U32(value14);
    value4 = U32((value14 >> (32ull & 63)));
    if (value4 == 7u) {
        value4 = load<U32>(value7, 64);
        if (comparebytes(arg2, 394519u, 7u)) goto done4;
        word0 = load<U32>(value4, 8);
        value8 = word0 + (load<U32>(arg3, 0) * 924u);
        if (load<U8>(value8, 920)) goto done3;
        arg2 = value8 + 60u;
        value10 = load<F32>(arg3, 8);
        value11 = load<F32>(arg3, 4);
        value12 = load<F32>(arg3, 16);
        value13 = load<F32>(arg3, 12);
        if (!U32(F64(value13) < 1e-05)) goto done9;
        if (!U32(F64(value12) < 1e-05)) goto done9;
        store<F32>(frame, 44, value10);
        store<F32>(frame, 40, value11);
        value5 = arg2 + 300u;
        value4 = load<U32>(arg2, 304);
        if (!value4) goto done11;
        word0 = (value4 + load<U32>(value5, 0)) - 1u;
        if (load<U8>(word0, 0)) goto done11;
        value4 = load<U32>(arg2, 260);
        if (!value4) goto done2;
        word0 = (load<U32>(arg2, 256) + (value4 << 3)) - 8u;
        store<U64>(word0, 0, load<U64>(frame, 40));
        goto done10;
    done11:;
        store<U32>(arg2, 400, load<U32>(arg2, 260));
        browserhooks395((arg2 + 256u), (frame + 40u));
        store<U8>(frame, 24, 0u);
        browserhooks380(value5, (frame + 24u));
        if (((U32(load<U8>(arg2, 404)) - 1u) & 255u) <= 1u) {
            store<U8>(arg2, 404, 0u);
        }
        store<U32>(arg2, 392, 4u);
    done10:;
        if (load<U8>(arg2, 416)) {
            value4 = load<U32>(arg2, 408);
            if (!value4) goto done14;
            value6 = load<U32>(value4, 0);
            store<U32>(value4, 0, (value6 - 1u));
            if (value6 != 1u) goto done14;
            indirect371((value4 + 4u));
            freeblock(value4);
        done14:;
            store<U8>(arg2, 416, 0u);
        }
        value6 = arg2 + 420u;
        value9 = arg2 + 424u;
        if (load<U8>(value9, 0)) {
            value4 = load<U32>(arg2, 420);
            if (value4 != 4294967295u) {
                releasepathid(value4);
                store<U32>(arg2, 420, 4294967295u);
            }
            store<U8>(arg2, 424, 0u);
        }
        store<F32>(frame, 44, value10);
        store<F32>(frame, 40, value11);
        recordwriters387(arg2);
        browserhooks395((arg2 + 256u), (frame + 40u));
        store<U8>(frame, 24, 1u);
        browserhooks380(value5, (frame + 24u));
        store<U32>(arg2, 396, (load<U32>(arg2, 396) | 1u));
        if (load<U8>(arg2, 416)) {
            value4 = load<U32>(arg2, 408);
            if (!value4) goto done18;
            value5 = load<U32>(value4, 0);
            store<U32>(value4, 0, (value5 - 1u));
            if (value5 != 1u) goto done18;
            indirect371((value4 + 4u));
            freeblock(value4);
        done18:;
            store<U8>(arg2, 416, 0u);
        }
        if (!load<U8>(arg2, 424)) goto done6;
        value4 = load<U32>(arg2, 420);
        if (!(value4 != 4294967295u)) {
            goto done7;
        done9:;
            store<U32>(frame, 72, 1065353216u);
            store<U64>(frame, 64, 0ull);
            store<U64>(frame, 52, 4575657221408423936ull);
            store<U64>(frame, 40, 1065353216ull);
            store<F32>(frame, 60, (-value10));
            store<F32>(frame, 48, (-value11));
            value4 = U32(value11 != 0.0f) ? 17u : U32(U32(value10 != 0.0f) ? 17u : 16u);
            store<U32>(frame, 76, value4);
            arg2 = browserhooks624(arg2, (frame + 40u));
            store<F32>(frame, 36, ((value12 + value12) - value12));
            store<F32>(frame, 32, ((value13 + value13) - value13));
            store<F32>(frame, 28, (-value12));
            store<F32>(frame, 24, (-value13));
            word0 = arg2;
            arg2 = frame + 24u;
            word0 = mathusers483(word0, arg2, 0.0f, 180.0f);
            arg2 = mathusers483(word0, arg2, 180.0f, 180.0f);
            store<U32>(frame, 76, value4);
            store<U32>(frame, 72, 1065353216u);
            store<U64>(frame, 64, 0ull);
            store<F32>(frame, 60, value10);
            store<U64>(frame, 52, 4575657221408423936ull);
            store<F32>(frame, 48, value11);
            store<U64>(frame, 40, 1065353216ull);
            arg2 = browserhooks624(arg2, (frame + 40u));
            if (load<U8>(arg2, 416)) {
                value4 = load<U32>(arg2, 408);
                if (!value4) goto done20;
                value5 = load<U32>(value4, 0);
                store<U32>(value4, 0, (value5 - 1u));
                if (value5 != 1u) goto done20;
                indirect371((value4 + 4u));
                freeblock(value4);
            done20:;
                store<U8>(arg2, 416, 0u);
            }
            value9 = arg2 + 424u;
            if (!load<U8>(value9, 0)) goto done6;
            value4 = load<U32>(arg2, 420);
            if (value4 == 4294967295u) goto done7;
            value6 = arg2 + 420u;
        }
        releasepathid(value4);
        store<U32>(value6, 0, 4294967295u);
    done7:;
        store<U8>(value9, 0, 0u);
    done6:;
        word0 = load<U32>(value7, 68);
        arg2 = load<U32>(word0, 0);
        word0 = load<U32>(arg2, 120);
        owners871(word0, load<U32>(arg2, 128), value8);
        store<U8>(arg1, 48, 0u);
        store<U8>(arg1, 0, 0u);
        store<U32>(frame, 24, arg1);
        arg1 = load<U8>(arg3, 40);
        if (arg1 == 255u) goto done3;
        store<U32>(frame, 40, (frame + 24u));
        word0 = frame + 40u;
        word1 = arg3 + 20u;
        word2 = load<U32>(((arg1 << 2) + 4554484u), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        clientmem::popframe(frame, 80);
        return;
    }
    store<U32>(frame, 20, arg2);
    store<U32>(frame, 16, value4);
    browserhooks436(377046u, (frame + 16u));
    __builtin_trap();
done4:;
    store<U32>(frame, 4, arg2);
    store<U32>(frame, 0, 7u);
    browserhooks436(377046u, frame);
    __builtin_trap();
done3:;
    browserhooks413();
    __builtin_trap();
done2:;
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 3503
void indirect3503(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, word0, word1, word2;
    U64 value6 = 0;
    F64 decimal1, decimal2;
    frame = clientmem::pushframe(48);
    value4 = load<U32>(arg2, 0);
    word0 = load<U32>(value4, 48);
    value6 = load<U64>(word0, 0);
    arg2 = U32(value6);
    value5 = U32((value6 >> (32ull & 63)));
    if (value5 == 6u) {
        value5 = load<U32>(value4, 52);
        if (comparebytes(arg2, 396597u, 6u)) goto done3;
        word0 = load<U32>(value5, 8);
        arg2 = word0 + (load<U32>(arg3, 0) * 924u);
        if (load<U8>(arg2, 920)) goto done2;
        decimal1 = F64(load<F32>(arg3, 4));
        decimal2 = F64(load<F32>(arg3, 8));
        owners677((arg2 + 60u), decimal1, decimal2, F64(load<F32>(arg3, 12)), 0.0, 6.283185307179586);
        word0 = load<U32>(value4, 56);
        value4 = load<U32>(word0, 0);
        word0 = load<U32>(value4, 120);
        owners871(word0, load<U32>(value4, 128), arg2);
        store<U8>(arg1, 48, 0u);
        store<U8>(arg1, 0, 0u);
        store<U32>(frame, 32, arg1);
        arg1 = load<U8>(arg3, 36);
        if (arg1 == 255u) goto done2;
        store<U32>(frame, 40, (frame + 32u));
        word0 = frame + 40u;
        word1 = arg3 + 16u;
        word2 = load<U32>(((arg1 << 2) + 4554472u), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        clientmem::popframe(frame, 48);
        return;
    }
    store<U32>(frame, 20, arg2);
    store<U32>(frame, 16, value5);
    browserhooks436(377046u, (frame + 16u));
    __builtin_trap();
done3:;
    store<U32>(frame, 4, arg2);
    store<U32>(frame, 0, 6u);
    browserhooks436(377046u, frame);
    __builtin_trap();
done2:;
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 3522
void indirect3522(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, word0;
    U32 word1, word2;
    F32 value8 = 0, value9 = 0, value10 = 0;
    U64 value11 = 0;
    frame = clientmem::pushframe(48);
    value5 = load<U32>(arg2, 0);
    word0 = load<U32>(value5, 36);
    value11 = load<U64>(word0, 0);
    arg2 = U32(value11);
    value4 = U32((value11 >> (32ull & 63)));
    if (value4 == 4u) {
        value4 = load<U32>(value5, 40);
        if (comparebytes(arg2, 371564u, 4u)) goto done3;
        word0 = load<U32>(value4, 8);
        value6 = word0 + (load<U32>(arg3, 0) * 924u);
        if (load<U8>(value6, 920)) goto done2;
        value9 = load<F32>(arg3, 12);
        value8 = load<F32>(arg3, 4);
        value10 = load<F32>(arg3, 8);
        store<F32>(frame, 44, (value10 + load<F32>(arg3, 16)));
        store<F32>(frame, 40, (value8 + value9));
        store<F32>(frame, 36, value10);
        store<F32>(frame, 32, value8);
        arg2 = recordwriters519((value6 + 60u), (frame + 32u), 0u, 0u);
        if (load<U8>(arg2, 416)) {
            value4 = load<U32>(arg2, 408);
            if (!value4) goto done6;
            value7 = load<U32>(value4, 0);
            store<U32>(value4, 0, (value7 - 1u));
            if (value7 != 1u) goto done6;
            indirect371((value4 + 4u));
            freeblock(value4);
        done6:;
            store<U8>(arg2, 416, 0u);
        }
        if (load<U8>(arg2, 424)) {
            value4 = load<U32>(arg2, 420);
            if (value4 != 4294967295u) {
                releasepathid(value4);
                store<U32>(arg2, 420, 4294967295u);
            }
            store<U8>(arg2, 424, 0u);
        }
        word0 = load<U32>(value5, 44);
        arg2 = load<U32>(word0, 0);
        word0 = load<U32>(arg2, 120);
        owners871(word0, load<U32>(arg2, 128), value6);
        store<U8>(arg1, 48, 0u);
        store<U8>(arg1, 0, 0u);
        store<U32>(frame, 24, arg1);
        arg1 = load<U8>(arg3, 40);
        if (arg1 == 255u) goto done2;
        store<U32>(frame, 32, (frame + 24u));
        word0 = frame + 32u;
        word1 = arg3 + 20u;
        word2 = load<U32>(((arg1 << 2) + 4554460u), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        clientmem::popframe(frame, 48);
        return;
    }
    store<U32>(frame, 20, arg2);
    store<U32>(frame, 16, value4);
    browserhooks436(377046u, (frame + 16u));
    __builtin_trap();
done3:;
    store<U32>(frame, 4, arg2);
    store<U32>(frame, 0, 4u);
    browserhooks436(377046u, frame);
    __builtin_trap();
done2:;
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 3526
void indirect3526(U32 arg1, U32 arg2) {
    F32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 word0, word1, word2;
    arg1 = load<U32>(arg1, 0);
    switch (load<U32>(arg2, 0)) {
        case 0: goto done6;
        case 1: goto done5;
        case 2: goto done4;
        case 3: goto done3;
        default: goto done2;
    }
done6:;
    if (!load<U8>(5715636u, 0)) {
        recordwriters561();
        store<U8>(5715636u, 0, 1u);
    }
    word0 = load<U32>(arg1, 12);
    arg2 = load<U32>(word0, 0);
    store<U8>(arg2, 48, 1u);
    value2 = load<F32>(arg2, 16);
    value3 = load<F32>(arg2, 0);
    value4 = value3 * 0.0f;
    value5 = load<F32>(arg2, 8);
    value6 = value5 * 0.0f;
    store<F32>(arg2, 16, (value2 + (value4 + value6)));
    value2 = value2 * 0.0f;
    store<F32>(arg2, 8, (value2 + (value4 + (value5 * 0.01600000075995922f))));
    store<F32>(arg2, 0, (value2 + ((value3 * 0.01600000075995922f) + value6)));
    value2 = load<F32>(arg2, 20);
    value3 = load<F32>(arg2, 4);
    value4 = value3 * 0.0f;
    value5 = load<F32>(arg2, 12);
    value6 = value5 * 0.0f;
    store<F32>(arg2, 20, (value2 + (value4 + value6)));
    value2 = value2 * 0.0f;
    store<F32>(arg2, 12, (value2 + (value4 + (value5 * 0.01600000075995922f))));
    store<F32>(arg2, 4, (value2 + ((value3 * 0.01600000075995922f) + value6)));
    word0 = load<U32>(arg1, 12);
    word0 = load<U32>(word0, 0);
    word1 = load<U32>(5713600u, 0);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    return;
done5:;
    if (!load<U8>(6475768u, 0)) {
        browserhooks1955(6475304u, 5660767223871ull, 0.800000011920929f);
        store<U8>(6475768u, 0, 1u);
    }
    word1 = load<U32>(arg1, 12);
    paths1954(6475304u, load<U32>(word1, 0));
    return;
done4:;
    if (!load<U8>(6476236u, 0)) {
        browserhooks1955(6475772u, 18687403010899ull, 0.699999988079071f);
        store<U8>(6476236u, 0, 1u);
    }
    word1 = load<U32>(arg1, 12);
    paths1954(6475772u, load<U32>(word1, 0));
    return;
done3:;
    if (!load<U8>(6476256u, 0)) {
        store<U16>(6476244u, 0, 76u);
        store<U32>(6476240u, 0, 4435688u);
        store<U8>(6476256u, 0, 1u);
        store<U8>(6476246u, 0, 0u);
        store<U32>(6476248u, 0, 0u);
    }
    store<U8>(6476252u, 0, 1u);
    word0 = load<U32>(arg1, 12);
    arg2 = load<U32>(word0, 0);
    store<U8>(arg2, 48, 1u);
    value2 = load<F32>(arg2, 16);
    value3 = load<F32>(arg2, 0);
    value4 = value3 * 0.0f;
    value5 = load<F32>(arg2, 8);
    value6 = value5 * 0.0f;
    store<F32>(arg2, 16, (value2 + (value4 + value6)));
    value2 = value2 * 0.0f;
    store<F32>(arg2, 8, (value2 + (value4 + (value5 * 0.02857142873108387f))));
    store<F32>(arg2, 0, (value2 + ((value3 * 0.02857142873108387f) + value6)));
    value2 = load<F32>(arg2, 20);
    value3 = load<F32>(arg2, 4);
    value4 = value3 * 0.0f;
    value5 = load<F32>(arg2, 12);
    value6 = value5 * 0.0f;
    store<F32>(arg2, 20, (value2 + (value4 + value6)));
    value2 = value2 * 0.0f;
    store<F32>(arg2, 12, (value2 + (value4 + (value5 * 0.02857142873108387f))));
    store<F32>(arg2, 4, (value2 + ((value3 * 0.02857142873108387f) + value6)));
    word2 = load<U32>(arg1, 12);
    artbarrel(6476240u, 0u, load<U32>(word2, 0), 0.0f);
done2:;
}

// 原函式 3527
void indirect3527(U32 arg1, U32 arg2) {
    F32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, word0, word1;
    arg2 = U32(load<U8>(arg2, 0));
    value7 = load<U32>(arg1, 0);
    if (!load<U8>(5715636u, 0)) {
        recordwriters561();
        store<U8>(5715636u, 0, 1u);
    }
    word0 = load<U32>(value7, 8);
    arg1 = load<U32>(word0, 0);
    store<U8>(arg1, 48, 1u);
    value2 = load<F32>(arg1, 16);
    value3 = load<F32>(arg1, 0);
    value4 = value3 * 0.0f;
    value5 = load<F32>(arg1, 8);
    value6 = value5 * 0.0f;
    store<F32>(arg1, 16, (value2 + (value4 + value6)));
    value2 = value2 * 0.0f;
    store<F32>(arg1, 8, (value2 + (value4 + (value5 * 0.01600000075995922f))));
    store<F32>(arg1, 0, (value2 + ((value3 * 0.01600000075995922f) + value6)));
    value2 = load<F32>(arg1, 20);
    value3 = load<F32>(arg1, 4);
    value4 = value3 * 0.0f;
    value5 = load<F32>(arg1, 12);
    value6 = value5 * 0.0f;
    store<F32>(arg1, 20, (value2 + (value4 + value6)));
    value2 = value2 * 0.0f;
    store<F32>(arg1, 12, (value2 + (value4 + (value5 * 0.01600000075995922f))));
    store<F32>(arg1, 4, (value2 + ((value3 * 0.01600000075995922f) + value6)));
    word0 = load<U32>(value7, 8);
    word0 = load<U32>(word0, 0);
    word1 = load<U32>(U32(U32(U32(U32(U32(arg2 > 111u) ? 0u : arg2) & 255u) * 56u) + 5709400u), 0u);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
}

// 原函式 3530
void indirect3530(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, word0, word1;
    U32 word2, word3;
    U64 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, wide0;
    F32 value18 = 0, value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0;
    F32 value24 = 0, value25 = 0;
    frame = clientmem::pushframe(80);
    value6 = load<U32>(arg2, 0);
    word0 = load<U32>(value6, 84);
    value13 = load<U64>(word0, 0);
    value3 = U32(value13);
    arg2 = U32((value13 >> (32ull & 63)));
    if (!(arg2 == 1u)) goto branch8;
    if (!(U32(load<U8>(value3, 0)) == 103u)) goto branch9;
    value7 = load<U32>(value6, 88);
    if (!load<U8>(arg3, 12)) goto done4;
    value16 = load<U64>(arg3, 4);
    value9 = U32(value16);
    value8 = U32((value16 >> (32ull & 63)));
    if (value8 < 4u) {
        arg2 = value9;
        value5 = value8;
        value3 = value5;
        word0 = value3;
        goto done10;
    }
    value3 = value8 - 4u;
    if (value3 & 4u) {
        value6 = value8;
        value5 = value6;
        word0 = value5;
        word0 = value9;
        goto done12;
    }
    arg2 = load<U32>(value9, 0) * 1540483477u;
    value5 = (((arg2 >> 24) ^ arg2) * 1540483477u) ^ (value8 * 1540483477u);
    value6 = value3;
    word0 = value9 + 4u;
done12:;
    arg2 = word0;
    if (value3 < 4u) goto done10;
    value3 = value6;
    do {
        value6 = load<U32>(arg2, 4) * 1540483477u;
        word0 = ((value6 >> 24) ^ value6) * 1540483477u;
        value6 = load<U32>(arg2, 0) * 1540483477u;
        value5 = word0 ^ (((((value6 >> 24) ^ value6) * 1540483477u) ^ (value5 * 1540483477u)) * 1540483477u);
        arg2 = arg2 + 8u;
        value3 = value3 - 8u;
        word0 = value3;
    } while (word0 > 3u);
done10:;
    switch ((value3 - 1u)) {
        case 0: goto done16;
        case 1: goto done17;
        case 2: goto done18;
        default: goto done15;
    }
done18:;
    value5 = (U32(load<U8>(arg2, 2)) << 16) ^ value5;
done17:;
    value5 = (U32(load<U8>(arg2, 1)) << 8) ^ value5;
done16:;
    value5 = (value5 ^ U32(load<U8>(arg2, 0))) * 1540483477u;
done15:;
    arg2 = ((value5 >> 13) ^ value5) * 1540483477u;
    value13 = (U64(((arg2 >> 15) ^ arg2))) * 3432918353ull;
    value13 = (value13 >> (32ull & 63)) ^ value13;
    value17 = (value13 & 127ull) * 72340172838076673ull;
    value12 = U32(value13);
    value3 = value12 >> 7;
    value5 = load<U32>(value7, 16);
    value10 = load<U32>(value7, 24);
    value6 = load<U32>(value7, 12);
    if (!value8) {
    repeat19:;
        arg2 = value3 & value10;
        value15 = load<U64>((value6 + arg2), 0u);
        value13 = value15 ^ value17;
        value14 = ((value13 ^ 18446744073709551615ull) & (value13 - 72340172838076673ull)) & 9259542123273814144ull;
        if (!U32(!value14)) {
            do {
                value3 = ((U32(U64(__builtin_ctzg(value14, 64))) >> 3) + arg2) & value10;
                if ((load<U64>((value5 + (value3 * 12u)), 0u)) < 4294967296ull) goto done6;
                value14 = (value14 - 1ull) & value14;
                wide0 = value14;
            } while (!U32(!wide0));
        }
        word0 = ((value15 & ((value15 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
        if (word0) goto done5;
        value11 = value11 + 8u;
        value3 = value11 + arg2;
        goto repeat19;
    branch9:;
        store<U32>(frame, 20, value3);
        store<U32>(frame, 16, 1u);
        browserhooks436(377046u, (frame + 16u));
        __builtin_trap();
    branch8:;
        store<U32>(frame, 36, value3);
        store<U32>(frame, 32, arg2);
        browserhooks436(377046u, (frame + 32u));
        __builtin_trap();
    }
repeat22:;
    arg2 = value3 & value10;
    value15 = load<U64>((value6 + arg2), 0u);
    value13 = value15 ^ value17;
    value14 = ((value13 ^ 18446744073709551615ull) & (value13 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value14)) {
        do {
            value3 = ((U32(U64(__builtin_ctzg(value14, 64))) >> 3) + arg2) & value10;
            value13 = load<U64>((value5 + (value3 * 12u)), 0u);
            if (value8 == (U32((value13 >> (32ull & 63))))) {
                if (!comparebytes(U32(value13), value9, value8)) goto done6;
            }
            value14 = (value14 - 1ull) & value14;
            wide0 = value14;
        } while (wide0 != 0ull);
    }
    word0 = ((value15 & ((value15 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (word0) goto done5;
    value11 = value11 + 8u;
    value3 = value11 + arg2;
    goto repeat22;
done6:;
    if (!(value3 != 4294967295u)) {
    done5:;
        value3 = claimsliceslot((value7 + 12u), value12);
        arg2 = load<U32>(value7, 16) + (value3 * 12u);
        store<U64>(arg2, 0, load<U64>(arg3, 4));
        store<U32>(arg2, 8, load<U32>(arg3, 0));
        value6 = value12 & 127u;
        store<U8>((value3 + load<U32>(value7, 12)), 0u, value6);
        word0 = load<U32>(value7, 12);
        arg2 = load<U32>(value7, 24);
        store<U8>((word0 + ((arg2 & (value3 - 8u)) + (arg2 & 7u))), 1u, value6);
    done4:;
        arg2 = load<U32>(value7, 8);
        value3 = arg2 + (load<U32>(arg3, 0) * 924u);
        if (U32(load<U8>(value3, 920)) != 1u) goto done2;
        if (!load<U32>(value3, 20)) goto done26;
        word1 = load<U32>(value3, 28);
        value6 = arg2 + (load<U32>(word1, 0) * 924u);
        arg2 = load<U8>(value6, 920);
        if (arg2 == 255u) goto done2;
        store<U32>(frame, 64, (frame + 40u));
        store<U64>(frame, 72, load<U64>(4554432u, 0));
        word0 = frame + 48u;
        word1 = frame + 64u;
        word2 = value6;
        word3 = load<U32>(((frame + 72u) + (arg2 << 2)), 0u);
        reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
        store<U64>(value3, 8, load<U64>(frame, 56));
        store<U64>(value3, 0, load<U64>(frame, 48));
        if (load<U32>(value3, 20) == 1u) goto done26;
        value5 = load<U32>(value3, 28) + 4u;
        value13 = load<U64>(4554440u, 0);
        do {
            word0 = load<U32>(value7, 8);
            value6 = word0 + (load<U32>(value5, 0) * 924u);
            arg2 = load<U8>(value6, 920);
            if (arg2 == 255u) goto done2;
            store<U32>(frame, 64, (frame + 40u));
            store<U64>(frame, 72, value13);
            word0 = frame + 48u;
            word1 = frame + 64u;
            word2 = value6;
            word3 = load<U32>(((frame + 72u) + (arg2 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
            value23 = load<F32>(frame, 60);
            value19 = load<F32>(frame, 56);
            value18 = load<F32>(frame, 48);
            value20 = load<F32>(frame, 52);
            value21 = load<F32>(value3, 4);
            value24 = U32(value20 < value21) ? value20 : value21;
            store<F32>(value3, 4, value24);
            value22 = load<F32>(value3, 0);
            value25 = U32(value18 < value22) ? value18 : value22;
            store<F32>(value3, 0, value25);
            value18 = value18 + value19;
            value19 = value22 + load<F32>(value3, 8);
            store<F32>(value3, 8, ((U32(value18 > value19) ? value18 : value19) - value25));
            value18 = value20 + value23;
            value19 = value21 + load<F32>(value3, 12);
            store<F32>(value3, 12, ((U32(value18 > value19) ? value18 : value19) - value24));
            value5 = value5 + 4u;
            word0 = value5;
            word1 = load<U32>(value3, 28);
        } while (word0 != (word1 + (load<U32>(value3, 20) << 2)));
    done26:;
        store<U8>(arg1, 48, 0u);
        store<U8>(arg1, 0, 0u);
        store<U32>(frame, 72, arg1);
        arg2 = load<U32>(arg3, 16);
        arg1 = load<U8>(arg2, 20);
        if (arg1 == 255u) goto done2;
        store<U32>(frame, 48, (frame + 72u));
        word0 = frame + 48u;
        word1 = arg2;
        word2 = load<U32>(((arg1 << 2) + 4554448u), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        clientmem::popframe(frame, 80);
        return;
    }
    store<U32>(frame, 4, value16);
    store<U32>(frame, 0, (value16 >> (32ull & 63)));
    browserhooks436(377268u, frame);
    __builtin_trap();
done2:;
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 3547
void indirect3547(U32 input) {
    U32 value1 = 0, frame = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U32 word1, word2;
    U64 value6 = 0;
    frame = clientmem::pushframe(16);
    if (load<U8>(5985752u, 0)) {
        value3 = load<U32>(5985748u, 0);
        input = load<U32>(5985740u, 0);
        if (input) {
            value5 = value3 + (input << 5);
            value6 = load<U64>(4429136u, 0);
            do {
                value1 = load<U32>(value3, 8);
                value4 = load<U32>(value3, 0);
                if (value4) {
                    input = value1;
                    if (value4 & 1u) {
                        input = load<U8>(value1, 52);
                        if (input != 255u) {
                            store<U64>(frame, 8, value6);
                            word0 = frame;
                            word1 = value1 + 4u;
                            word2 = load<U32>(((frame + 8u) + (input << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(value1, 52, 255u);
                        input = value1 + 56u;
                    }
                    if ((value4 - 1u) & 536870911u) {
                        value1 = value1 + (value4 * 56u);
                        do {
                            value4 = load<U8>(input, 52);
                            if (!(value4 != 255u)) goto branch10;
                            store<U64>(frame, 8, value6);
                            word0 = frame;
                            word1 = input + 4u;
                            word2 = load<U32>(((frame + 8u) + (value4 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        branch10:;
                            store<U8>(input, 52, 255u);
                            value4 = load<U8>(input, 108);
                            if (!(value4 != 255u)) goto branch11;
                            store<U64>(frame, 8, value6);
                            word0 = frame;
                            word1 = input + 60u;
                            word2 = load<U32>(((frame + 8u) + (value4 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        branch11:;
                            store<U8>(input, 108, 255u);
                            input = input + 112u;
                            word0 = input;
                        } while (word0 != value1);
                    }
                    value1 = load<U32>(value3, 8);
                }
                store<U32>(value3, 0, 0u);
                freeblock(value1);
                value3 = value3 + 32u;
                word0 = value3;
            } while (word0 != value5);
            value3 = load<U32>(5985748u, 0);
        }
        store<U32>(5985740u, 0, 0u);
        freeblock(value3);
    }
    clientmem::popframe(frame, 16);
}

// 原函式 3565
void indirect3565(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    word0 = browserhooks398(5211092u);
    input = load<U32>(5211056u, 0);
    store<U32>(5211056u, 0, 0u);
    if (input) {
        word0 = input;
        word1 = load<U32>(input, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    textview{5211024u}.release();
    textview{5210972u}.release();
    textview{5210912u}.release();
    value1 = load<U32>(5210880u, 0);
    if (value1) {
        store<U32>(value1, 0, (load<U32>(value1, 0) - 1u));
        input = load<U32>(5210888u, 0);
        value2 = load<U32>(5210884u, 0);
        if (value2) {
            store<U32>(value2, 8, input);
            input = load<U32>(5210888u, 0);
            goto done7;
        }
        store<U32>(value1, 4, input);
    done7:;
        store<U32>((input ? (input + 4u) : (value1 + 8u)), 0u, value2);
        store<U64>(5210880u, 0, 0ull);
        store<U32>(5210888u, 0, 0u);
    }
}

// 原函式 3578
void indirect3578(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    word0 = browserhooks398(5208984u);
    input = load<U32>(5208948u, 0);
    store<U32>(5208948u, 0, 0u);
    if (input) {
        word0 = input;
        word1 = load<U32>(input, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    textview{5208916u}.release();
    textview{5208864u}.release();
    textview{5208804u}.release();
    value1 = load<U32>(5208772u, 0);
    if (value1) {
        store<U32>(value1, 0, (load<U32>(value1, 0) - 1u));
        input = load<U32>(5208780u, 0);
        value2 = load<U32>(5208776u, 0);
        if (value2) {
            store<U32>(value2, 8, input);
            input = load<U32>(5208780u, 0);
            goto done7;
        }
        store<U32>(value1, 4, input);
    done7:;
        store<U32>((input ? (input + 4u) : (value1 + 8u)), 0u, value2);
        store<U64>(5208772u, 0, 0ull);
        store<U32>(5208780u, 0, 0u);
    }
}

// 原函式 3581
void indirect3581(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U32 word1;
    input = 5196080u;
    do {
        word0 = browserhooks398((input - 32u));
        value3 = input - 276u;
        value1 = load<U32>(value3, 208);
        store<U32>(value3, 208, 0u);
        if (value1) {
            word0 = value1;
            word1 = load<U32>(value1, 0);
            word1 = load<U32>(word1, 4);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        if (S32(U32(load<S8>((input - 89u), 0u))) < 0) {
            freeblock((load<U32>((input - 100u), 0u)));
        }
        if (S32(U32(load<S8>((input - 141u), 0u))) < 0) {
            freeblock((load<U32>((input - 152u), 0u)));
        }
        if (S32(U32(load<S8>((input - 201u), 0u))) < 0) {
            freeblock((load<U32>((input - 212u), 0u)));
        }
        value5 = input - 244u;
        value1 = load<U32>(value5, 0);
        if (value1) {
            store<U32>(value1, 0, (load<U32>(value1, 0) - 1u));
            value2 = input - 276u;
            input = load<U32>(value2, 40);
            value4 = load<U32>(value2, 36);
            if (value4) {
                store<U32>(value4, 8, input);
                input = load<U32>(value2, 40);
                goto done8;
            }
            store<U32>(value1, 4, input);
        done8:;
            store<U32>((input ? (input + 4u) : (value1 + 8u)), 0u, value4);
            store<U32>(value5, 0, 0u);
            store<U32>(value2, 36, 0u);
            store<U32>(value2, 40, 0u);
        }
        input = value3;
        word0 = input;
    } while (word0 != 5190560u);
}

// 原函式 3585
void indirect3585(U32 input) {
    U32 value1 = 0, frame = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U32 word1, word2;
    U64 value6 = 0;
    frame = clientmem::pushframe(16);
    value3 = load<U32>(5474372u, 0);
    input = load<U32>(5474364u, 0);
    if (input) {
        value5 = value3 + (input << 5);
        value6 = load<U64>(4429136u, 0);
        do {
            value1 = load<U32>(value3, 8);
            value4 = load<U32>(value3, 0);
            if (value4) {
                input = value1;
                if (value4 & 1u) {
                    input = load<U8>(value1, 52);
                    if (input != 255u) {
                        store<U64>(frame, 8, value6);
                        word0 = frame;
                        word1 = value1 + 4u;
                        word2 = load<U32>(((frame + 8u) + (input << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(value1, 52, 255u);
                    input = value1 + 56u;
                }
                if ((value4 - 1u) & 536870911u) {
                    value1 = value1 + (value4 * 56u);
                    do {
                        value4 = load<U8>(input, 52);
                        if (value4 != 255u) {
                            store<U64>(frame, 8, value6);
                            word0 = frame;
                            word1 = input + 4u;
                            word2 = load<U32>(((frame + 8u) + (value4 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(input, 52, 255u);
                        value4 = load<U8>(input, 108);
                        if (value4 != 255u) {
                            store<U64>(frame, 8, value6);
                            word0 = frame;
                            word1 = input + 60u;
                            word2 = load<U32>(((frame + 8u) + (value4 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(input, 108, 255u);
                        input = input + 112u;
                        word0 = input;
                    } while (word0 != value1);
                }
                value1 = load<U32>(value3, 8);
            }
            store<U32>(value3, 0, 0u);
            freeblock(value1);
            value3 = value3 + 32u;
            word0 = value3;
        } while (word0 != value5);
        value3 = load<U32>(5474372u, 0);
    }
    store<U32>(5474364u, 0, 0u);
    freeblock(value3);
    clientmem::popframe(frame, 16);
}

// 原函式 3590
void indirect3590(U32 input) {
    U32 value1 = 0, frame = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U32 word1, word2;
    U64 value6 = 0;
    frame = clientmem::pushframe(16);
    value3 = load<U32>(5473612u, 0);
    input = load<U32>(5473604u, 0);
    if (input) {
        value5 = value3 + (input << 5);
        value6 = load<U64>(4429136u, 0);
        do {
            value1 = load<U32>(value3, 8);
            value4 = load<U32>(value3, 0);
            if (value4) {
                input = value1;
                if (value4 & 1u) {
                    input = load<U8>(value1, 52);
                    if (input != 255u) {
                        store<U64>(frame, 8, value6);
                        word0 = frame;
                        word1 = value1 + 4u;
                        word2 = load<U32>(((frame + 8u) + (input << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(value1, 52, 255u);
                    input = value1 + 56u;
                }
                if ((value4 - 1u) & 536870911u) {
                    value1 = value1 + (value4 * 56u);
                    do {
                        value4 = load<U8>(input, 52);
                        if (value4 != 255u) {
                            store<U64>(frame, 8, value6);
                            word0 = frame;
                            word1 = input + 4u;
                            word2 = load<U32>(((frame + 8u) + (value4 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(input, 52, 255u);
                        value4 = load<U8>(input, 108);
                        if (value4 != 255u) {
                            store<U64>(frame, 8, value6);
                            word0 = frame;
                            word1 = input + 60u;
                            word2 = load<U32>(((frame + 8u) + (value4 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(input, 108, 255u);
                        input = input + 112u;
                        word0 = input;
                    } while (word0 != value1);
                }
                value1 = load<U32>(value3, 8);
            }
            store<U32>(value3, 0, 0u);
            freeblock(value1);
            value3 = value3 + 32u;
            word0 = value3;
        } while (word0 != value5);
        value3 = load<U32>(5473612u, 0);
    }
    store<U32>(5473604u, 0, 0u);
    freeblock(value3);
    clientmem::popframe(frame, 16);
}

// 原函式 3602
void indirect3602(U32 input) {
    U32 word0, word1;
    input = load<U32>(5733076u, 0);
    store<U32>(5733076u, 0, 0u);
    if (input) {
        word0 = input;
        word1 = load<U32>(input, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
}

// 原函式 3614
void indirect3614(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, word0, word1, word2;
    U32 copydest;
    U32 copydest2;
    U32 copydest3;
    U32 copydest4;
    U32 copydest5;
    U32 copydest6;
    U32 copydest7;
    U32 copydest8;
    U64 value12 = 0, wide1;
    frame = clientmem::pushframe(976);
    value6 = load<U32>(arg2, 0);
    value10 = load<U32>(value6, 0);
    word0 = load<U32>(value10, 8);
    value5 = word0 + (load<U32>(arg3, 0) * 924u);
    if (!(U32(load<U8>(value5, 920)) == 1u)) goto branch2;
    word0 = load<U32>(value6, 4);
    value12 = load<U64>(word0, 0);
    arg2 = U32(value12);
    switch (((U32((value12 >> (32ull & 63)))) - 1u)) {
        case 0: goto done6;
        case 1: goto done4;
        case 2: goto done4;
        case 3: goto done13;
        case 4: goto done4;
        case 5: goto done9;
        case 6: goto done11;
        case 7: goto done12;
        default: goto done4;
    }
done13:;
    if (comparebytes(arg2, 388473u, 4u)) goto done10;
    value6 = load<U32>(value10, 0);
    arg2 = load<U32>(value5, 24);
    word0 = arg2;
    value7 = load<U32>(value5, 20);
    value8 = value7 + 1u;
    if (word0 >= value8) {
        value4 = load<U32>(value5, 28);
        goto done14;
    }
    value4 = arg2 ? (arg2 << 1) : 16u;
    do {
        arg2 = value4;
        value4 = arg2 << 1;
    } while (arg2 < value8);
    value9 = load<U32>(value5, 28);
    value4 = allocblock((arg2 << 2));
    copydest = copymemory(value4, value9, (value7 << 2));
    freeblock(value9);
    store<U32>(value5, 28, copydest);
    store<U32>(value5, 24, arg2);
done14:;
    store<U32>((value4 + (value7 << 2)), 0u, value6);
    store<U32>(value5, 20, value8);
    store<U64>((frame + 64u), 0u, 0ull);
    store<U16>(frame, 521, 0u);
    store<U64>(frame, 496, 137438953472ull);
    store<U32>(frame, 492, (frame + 428u));
    store<U64>(frame, 420, 274877906944ull);
    store<U32>(frame, 416, (frame + 384u));
    store<U32>(frame, 372, (frame + 116u));
    store<U64>(frame, 72, 4575657221408423936ull);
    store<U64>(frame, 376, 274877906944ull);
    store<U8>(frame, 520, 0u);
    store<U16>(frame, 504, 0u);
    store<U64>(frame, 512, 18446744069414584320ull);
    store<U64>(frame, 56, 0ull);
    store<U64>(frame, 108, 4575657222490554368ull);
    store<U8>(frame, 104, 0u);
    store<U64>(frame, 96, 1065353216ull);
    store<U8>(frame, 92, 0u);
    store<U8>(frame, 84, 0u);
    store<U8>(frame, 80, 1u);
    store<U16>(frame, 949, 0u);
    store<U64>(frame, 924, 137438953472ull);
    store<U32>(frame, 920, (frame + 856u));
    store<U64>(frame, 848, 274877906944ull);
    store<U32>(frame, 844, (frame + 812u));
    store<U32>(frame, 800, (frame + 544u));
    store<U8>(frame, 540, 0u);
    store<U8>(frame, 536, 0u);
    store<U8>(frame, 532, 0u);
    store<U8>(frame, 524, 0u);
    store<U32>(frame, 508, 4u);
    store<U64>(frame, 804, 274877906944ull);
    store<U16>(frame, 932, 0u);
    store<U64>(frame, 940, 18446744069414584320ull);
    store<U8>(frame, 948, 0u);
    store<U32>(frame, 936, 4u);
    store<U8>(frame, 968, 0u);
    store<U8>(frame, 964, 0u);
    store<U8>(frame, 960, 0u);
    store<U8>(frame, 952, 0u);
    store<U8>(frame, 972, 0u);
    indirect583(value10, (frame + 56u));
    if (!load<U8>(frame, 968)) goto done17;
    arg2 = load<U32>(frame, 964);
    if (arg2 == 4294967295u) goto done17;
    releasepathid(arg2);
    store<U32>(frame, 964, 4294967295u);
done17:;
    if (!load<U8>(frame, 960)) goto done18;
    arg2 = load<U32>(frame, 952);
    if (!arg2) goto done18;
    value4 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (value4 - 1u));
    if (value4 != 1u) goto done18;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done18:;
    if (!(U32(load<U8>(frame, 928)) & 1u)) goto done19;
    arg2 = load<U32>(frame, 920);
    if (!arg2) goto done19;
    freeblock(arg2);
done19:;
    if (!(U32(load<U8>(frame, 852)) & 1u)) goto done20;
    arg2 = load<U32>(frame, 844);
    if (!arg2) goto done20;
    freeblock(arg2);
done20:;
    if (!(U32(load<U8>(frame, 808)) & 1u)) goto done21;
    arg2 = load<U32>(frame, 800);
    if (!arg2) goto done21;
    freeblock(arg2);
done21:;
    if (!load<U8>(frame, 540)) goto done22;
    arg2 = load<U32>(frame, 536);
    if (arg2 == 4294967295u) goto done22;
    releasepathid(arg2);
    store<U32>(frame, 536, 4294967295u);
done22:;
    if (!load<U8>(frame, 532)) goto done23;
    arg2 = load<U32>(frame, 524);
    if (!arg2) goto done23;
    value4 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (value4 - 1u));
    if (value4 != 1u) goto done23;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done23:;
    if (!(U32(load<U8>(frame, 500)) & 1u)) goto done24;
    arg2 = load<U32>(frame, 492);
    if (!arg2) goto done24;
    freeblock(arg2);
done24:;
    if (!(U32(load<U8>(frame, 424)) & 1u)) goto done25;
    arg2 = load<U32>(frame, 416);
    if (!arg2) goto done25;
    freeblock(arg2);
done25:;
    if (!(U32(load<U8>(frame, 380)) & 1u)) goto done26;
    arg2 = load<U32>(frame, 372);
    if (!arg2) goto done26;
    freeblock(arg2);
done26:;
    arg2 = load<U32>(arg3, 16);
    store<U32>(arg3, 16, 0u);
    store<U32>(arg1, 0, value6);
    store<U64>(arg1, 4, load<U64>(arg3, 0));
    store<U64>(arg1, 9, load<U64>(arg3, 5));
    store<U8>(arg1, 48, 1u);
    store<U8>(arg1, 44, 9u);
    store<U8>(arg1, 24, 2u);
    store<U32>(arg1, 20, arg2);
    goto done5;
done12:;
    if (comparebytes(arg2, 395146u, 8u)) goto done4;
    value6 = load<U32>(value10, 0);
    arg2 = load<U32>(value5, 24);
    word0 = arg2;
    value7 = load<U32>(value5, 20);
    value8 = value7 + 1u;
    if (word0 >= value8) {
        value4 = load<U32>(value5, 28);
        goto done27;
    }
    value4 = arg2 ? (arg2 << 1) : 16u;
    do {
        arg2 = value4;
        value4 = arg2 << 1;
    } while (arg2 < value8);
    value9 = load<U32>(value5, 28);
    value4 = allocblock((arg2 << 2));
    copydest2 = copymemory(value4, value9, (value7 << 2));
    freeblock(value9);
    store<U32>(value5, 28, copydest2);
    store<U32>(value5, 24, arg2);
done27:;
    store<U32>((value4 + (value7 << 2)), 0u, value6);
    store<U32>(value5, 20, value8);
    store<U64>((frame + 64u), 0u, 0ull);
    store<U16>(frame, 521, 0u);
    store<U64>(frame, 496, 137438953472ull);
    store<U32>(frame, 492, (frame + 428u));
    store<U64>(frame, 420, 274877906944ull);
    store<U32>(frame, 416, (frame + 384u));
    store<U32>(frame, 372, (frame + 116u));
    store<U64>(frame, 72, 4575657221408423936ull);
    store<U64>(frame, 376, 274877906944ull);
    store<U8>(frame, 520, 0u);
    store<U16>(frame, 504, 0u);
    store<U64>(frame, 512, 18446744069414584320ull);
    store<U64>(frame, 56, 0ull);
    store<U64>(frame, 108, 4575657222490554368ull);
    store<U8>(frame, 104, 0u);
    store<U64>(frame, 96, 1065353216ull);
    store<U8>(frame, 92, 0u);
    store<U8>(frame, 84, 0u);
    store<U8>(frame, 80, 1u);
    store<U16>(frame, 949, 0u);
    store<U64>(frame, 924, 137438953472ull);
    store<U32>(frame, 920, (frame + 856u));
    store<U64>(frame, 848, 274877906944ull);
    store<U32>(frame, 844, (frame + 812u));
    store<U32>(frame, 800, (frame + 544u));
    store<U8>(frame, 540, 0u);
    store<U8>(frame, 536, 0u);
    store<U8>(frame, 532, 0u);
    store<U8>(frame, 524, 0u);
    store<U32>(frame, 508, 4u);
    store<U64>(frame, 804, 274877906944ull);
    store<U16>(frame, 932, 0u);
    store<U64>(frame, 940, 18446744069414584320ull);
    store<U8>(frame, 948, 0u);
    store<U32>(frame, 936, 4u);
    store<U8>(frame, 968, 0u);
    store<U8>(frame, 964, 0u);
    store<U8>(frame, 960, 0u);
    store<U8>(frame, 952, 0u);
    store<U8>(frame, 972, 0u);
    indirect583(value10, (frame + 56u));
    if (!load<U8>(frame, 968)) goto done30;
    arg2 = load<U32>(frame, 964);
    if (arg2 == 4294967295u) goto done30;
    releasepathid(arg2);
    store<U32>(frame, 964, 4294967295u);
done30:;
    if (!load<U8>(frame, 960)) goto done31;
    arg2 = load<U32>(frame, 952);
    if (!arg2) goto done31;
    value4 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (value4 - 1u));
    if (value4 != 1u) goto done31;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done31:;
    if (!(U32(load<U8>(frame, 928)) & 1u)) goto done32;
    arg2 = load<U32>(frame, 920);
    if (!arg2) goto done32;
    freeblock(arg2);
done32:;
    if (!(U32(load<U8>(frame, 852)) & 1u)) goto done33;
    arg2 = load<U32>(frame, 844);
    if (!arg2) goto done33;
    freeblock(arg2);
done33:;
    if (!(U32(load<U8>(frame, 808)) & 1u)) goto done34;
    arg2 = load<U32>(frame, 800);
    if (!arg2) goto done34;
    freeblock(arg2);
done34:;
    if (!load<U8>(frame, 540)) goto done35;
    arg2 = load<U32>(frame, 536);
    if (arg2 == 4294967295u) goto done35;
    releasepathid(arg2);
    store<U32>(frame, 536, 4294967295u);
done35:;
    if (!load<U8>(frame, 532)) goto done36;
    arg2 = load<U32>(frame, 524);
    if (!arg2) goto done36;
    value4 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (value4 - 1u));
    if (value4 != 1u) goto done36;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done36:;
    if (!(U32(load<U8>(frame, 500)) & 1u)) goto done37;
    arg2 = load<U32>(frame, 492);
    if (!arg2) goto done37;
    freeblock(arg2);
done37:;
    if (!(U32(load<U8>(frame, 424)) & 1u)) goto done38;
    arg2 = load<U32>(frame, 416);
    if (!arg2) goto done38;
    freeblock(arg2);
done38:;
    if (!(U32(load<U8>(frame, 380)) & 1u)) goto done39;
    arg2 = load<U32>(frame, 372);
    if (!arg2) goto done39;
    freeblock(arg2);
done39:;
    arg2 = load<U32>(arg3, 16);
    store<U32>(arg3, 16, 0u);
    store<U32>(arg1, 0, value6);
    store<U64>(arg1, 4, load<U64>(arg3, 0));
    store<U64>(arg1, 9, load<U64>(arg3, 5));
    store<U8>(arg1, 48, 1u);
    store<U8>(arg1, 44, 10u);
    store<U8>(arg1, 24, 2u);
    store<U32>(arg1, 20, arg2);
    goto done5;
done11:;
    if (comparebytes(arg2, 383566u, 7u)) goto done8;
    value6 = load<U32>(value10, 0);
    arg2 = load<U32>(value5, 24);
    word0 = arg2;
    value7 = load<U32>(value5, 20);
    value8 = value7 + 1u;
    if (word0 >= value8) {
        value4 = load<U32>(value5, 28);
        goto done40;
    }
    value4 = arg2 ? (arg2 << 1) : 16u;
    do {
        arg2 = value4;
        value4 = arg2 << 1;
    } while (arg2 < value8);
    value9 = load<U32>(value5, 28);
    value4 = allocblock((arg2 << 2));
    copydest3 = copymemory(value4, value9, (value7 << 2));
    freeblock(value9);
    store<U32>(value5, 28, copydest3);
    store<U32>(value5, 24, arg2);
done40:;
    store<U32>((value4 + (value7 << 2)), 0u, value6);
    store<U32>(value5, 20, value8);
    store<U64>((frame + 64u), 0u, 0ull);
    store<U16>(frame, 521, 0u);
    store<U64>(frame, 496, 137438953472ull);
    store<U32>(frame, 492, (frame + 428u));
    store<U64>(frame, 420, 274877906944ull);
    store<U32>(frame, 416, (frame + 384u));
    store<U32>(frame, 372, (frame + 116u));
    store<U64>(frame, 72, 4575657221408423936ull);
    store<U64>(frame, 376, 274877906944ull);
    store<U8>(frame, 520, 0u);
    store<U16>(frame, 504, 0u);
    store<U64>(frame, 512, 18446744069414584320ull);
    store<U64>(frame, 56, 0ull);
    store<U64>(frame, 108, 4575657222490554368ull);
    store<U8>(frame, 104, 0u);
    store<U64>(frame, 96, 1065353216ull);
    store<U8>(frame, 92, 0u);
    store<U8>(frame, 84, 0u);
    store<U8>(frame, 80, 1u);
    store<U16>(frame, 949, 0u);
    store<U64>(frame, 924, 137438953472ull);
    store<U32>(frame, 920, (frame + 856u));
    store<U64>(frame, 848, 274877906944ull);
    store<U32>(frame, 844, (frame + 812u));
    store<U32>(frame, 800, (frame + 544u));
    store<U8>(frame, 540, 0u);
    store<U8>(frame, 536, 0u);
    store<U8>(frame, 532, 0u);
    store<U8>(frame, 524, 0u);
    store<U32>(frame, 508, 4u);
    store<U64>(frame, 804, 274877906944ull);
    store<U16>(frame, 932, 0u);
    store<U64>(frame, 940, 18446744069414584320ull);
    store<U8>(frame, 948, 0u);
    store<U32>(frame, 936, 4u);
    store<U8>(frame, 968, 0u);
    store<U8>(frame, 964, 0u);
    store<U8>(frame, 960, 0u);
    store<U8>(frame, 952, 0u);
    store<U8>(frame, 972, 0u);
    indirect583(value10, (frame + 56u));
    if (!load<U8>(frame, 968)) goto done43;
    arg2 = load<U32>(frame, 964);
    if (arg2 == 4294967295u) goto done43;
    releasepathid(arg2);
    store<U32>(frame, 964, 4294967295u);
done43:;
    if (!load<U8>(frame, 960)) goto done44;
    arg2 = load<U32>(frame, 952);
    if (!arg2) goto done44;
    value4 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (value4 - 1u));
    if (value4 != 1u) goto done44;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done44:;
    if (!(U32(load<U8>(frame, 928)) & 1u)) goto done45;
    arg2 = load<U32>(frame, 920);
    if (!arg2) goto done45;
    freeblock(arg2);
done45:;
    if (!(U32(load<U8>(frame, 852)) & 1u)) goto done46;
    arg2 = load<U32>(frame, 844);
    if (!arg2) goto done46;
    freeblock(arg2);
done46:;
    if (!(U32(load<U8>(frame, 808)) & 1u)) goto done47;
    arg2 = load<U32>(frame, 800);
    if (!arg2) goto done47;
    freeblock(arg2);
done47:;
    if (!load<U8>(frame, 540)) goto done48;
    arg2 = load<U32>(frame, 536);
    if (arg2 == 4294967295u) goto done48;
    releasepathid(arg2);
    store<U32>(frame, 536, 4294967295u);
done48:;
    if (!load<U8>(frame, 532)) goto done49;
    arg2 = load<U32>(frame, 524);
    if (!arg2) goto done49;
    value4 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (value4 - 1u));
    if (value4 != 1u) goto done49;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done49:;
    if (!(U32(load<U8>(frame, 500)) & 1u)) goto done50;
    arg2 = load<U32>(frame, 492);
    if (!arg2) goto done50;
    freeblock(arg2);
done50:;
    if (!(U32(load<U8>(frame, 424)) & 1u)) goto done51;
    arg2 = load<U32>(frame, 416);
    if (!arg2) goto done51;
    freeblock(arg2);
done51:;
    if (!(U32(load<U8>(frame, 380)) & 1u)) goto done52;
    arg2 = load<U32>(frame, 372);
    if (!arg2) goto done52;
    freeblock(arg2);
done52:;
    arg2 = load<U32>(arg3, 16);
    store<U32>(arg3, 16, 0u);
    store<U32>(arg1, 0, value6);
    store<U64>(arg1, 4, load<U64>(arg3, 0));
    store<U64>(arg1, 9, load<U64>(arg3, 5));
    store<U8>(arg1, 48, 1u);
    store<U8>(arg1, 44, 11u);
    store<U8>(arg1, 24, 2u);
    store<U32>(arg1, 20, arg2);
    goto done5;
done10:;
    if (comparebytes(arg2, 371564u, 4u)) goto done7;
    value6 = load<U32>(value10, 0);
    arg2 = load<U32>(value5, 24);
    word0 = arg2;
    value7 = load<U32>(value5, 20);
    value8 = value7 + 1u;
    if (word0 >= value8) {
        value4 = load<U32>(value5, 28);
        goto done53;
    }
    value4 = arg2 ? (arg2 << 1) : 16u;
    do {
        arg2 = value4;
        value4 = arg2 << 1;
    } while (arg2 < value8);
    value9 = load<U32>(value5, 28);
    value4 = allocblock((arg2 << 2));
    copydest4 = copymemory(value4, value9, (value7 << 2));
    freeblock(value9);
    store<U32>(value5, 28, copydest4);
    store<U32>(value5, 24, arg2);
done53:;
    store<U32>((value4 + (value7 << 2)), 0u, value6);
    store<U32>(value5, 20, value8);
    store<U64>((frame + 64u), 0u, 0ull);
    store<U16>(frame, 521, 0u);
    store<U64>(frame, 496, 137438953472ull);
    store<U32>(frame, 492, (frame + 428u));
    store<U64>(frame, 420, 274877906944ull);
    store<U32>(frame, 416, (frame + 384u));
    store<U32>(frame, 372, (frame + 116u));
    store<U64>(frame, 72, 4575657221408423936ull);
    store<U64>(frame, 376, 274877906944ull);
    store<U8>(frame, 520, 0u);
    store<U16>(frame, 504, 0u);
    store<U64>(frame, 512, 18446744069414584320ull);
    store<U64>(frame, 56, 0ull);
    store<U64>(frame, 108, 4575657222490554368ull);
    store<U8>(frame, 104, 0u);
    store<U64>(frame, 96, 1065353216ull);
    store<U8>(frame, 92, 0u);
    store<U8>(frame, 84, 0u);
    store<U8>(frame, 80, 1u);
    store<U16>(frame, 949, 0u);
    store<U64>(frame, 924, 137438953472ull);
    store<U32>(frame, 920, (frame + 856u));
    store<U64>(frame, 848, 274877906944ull);
    store<U32>(frame, 844, (frame + 812u));
    store<U32>(frame, 800, (frame + 544u));
    store<U8>(frame, 540, 0u);
    store<U8>(frame, 536, 0u);
    store<U8>(frame, 532, 0u);
    store<U8>(frame, 524, 0u);
    store<U32>(frame, 508, 4u);
    store<U64>(frame, 804, 274877906944ull);
    store<U16>(frame, 932, 0u);
    store<U64>(frame, 940, 18446744069414584320ull);
    store<U8>(frame, 948, 0u);
    store<U32>(frame, 936, 4u);
    store<U8>(frame, 968, 0u);
    store<U8>(frame, 964, 0u);
    store<U8>(frame, 960, 0u);
    store<U8>(frame, 952, 0u);
    store<U8>(frame, 972, 0u);
    indirect583(value10, (frame + 56u));
    if (!load<U8>(frame, 968)) goto done56;
    arg2 = load<U32>(frame, 964);
    if (arg2 == 4294967295u) goto done56;
    releasepathid(arg2);
    store<U32>(frame, 964, 4294967295u);
done56:;
    if (!load<U8>(frame, 960)) goto done57;
    arg2 = load<U32>(frame, 952);
    if (!arg2) goto done57;
    value4 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (value4 - 1u));
    if (value4 != 1u) goto done57;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done57:;
    if (!(U32(load<U8>(frame, 928)) & 1u)) goto done58;
    arg2 = load<U32>(frame, 920);
    if (!arg2) goto done58;
    freeblock(arg2);
done58:;
    if (!(U32(load<U8>(frame, 852)) & 1u)) goto done59;
    arg2 = load<U32>(frame, 844);
    if (!arg2) goto done59;
    freeblock(arg2);
done59:;
    if (!(U32(load<U8>(frame, 808)) & 1u)) goto done60;
    arg2 = load<U32>(frame, 800);
    if (!arg2) goto done60;
    freeblock(arg2);
done60:;
    if (!load<U8>(frame, 540)) goto done61;
    arg2 = load<U32>(frame, 536);
    if (arg2 == 4294967295u) goto done61;
    releasepathid(arg2);
    store<U32>(frame, 536, 4294967295u);
done61:;
    if (!load<U8>(frame, 532)) goto done62;
    arg2 = load<U32>(frame, 524);
    if (!arg2) goto done62;
    value4 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (value4 - 1u));
    if (value4 != 1u) goto done62;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done62:;
    if (!(U32(load<U8>(frame, 500)) & 1u)) goto done63;
    arg2 = load<U32>(frame, 492);
    if (!arg2) goto done63;
    freeblock(arg2);
done63:;
    if (!(U32(load<U8>(frame, 424)) & 1u)) goto done64;
    arg2 = load<U32>(frame, 416);
    if (!arg2) goto done64;
    freeblock(arg2);
done64:;
    if (!(U32(load<U8>(frame, 380)) & 1u)) goto done65;
    arg2 = load<U32>(frame, 372);
    if (!arg2) goto done65;
    freeblock(arg2);
done65:;
    arg2 = load<U32>(arg3, 16);
    store<U32>(arg3, 16, 0u);
    store<U64>(arg1, 4, 0ull);
    store<U32>(arg1, 0, value6);
    store<U64>(arg1, 12, 0ull);
    store<U64>(arg1, 20, load<U64>(arg3, 0));
    store<U64>(arg1, 25, load<U64>(arg3, 5));
    store<U8>(arg1, 48, 1u);
    store<U8>(arg1, 44, 5u);
    store<U8>(arg1, 40, 2u);
    store<U32>(arg1, 36, arg2);
    goto done5;
done9:;
    if (comparebytes(arg2, 396597u, 6u)) goto done4;
    value6 = load<U32>(value10, 0);
    arg2 = load<U32>(value5, 24);
    word0 = arg2;
    value7 = load<U32>(value5, 20);
    value8 = value7 + 1u;
    if (word0 >= value8) {
        value4 = load<U32>(value5, 28);
        goto done66;
    }
    value4 = arg2 ? (arg2 << 1) : 16u;
    do {
        arg2 = value4;
        value4 = arg2 << 1;
    } while (arg2 < value8);
    value9 = load<U32>(value5, 28);
    value4 = allocblock((arg2 << 2));
    copydest5 = copymemory(value4, value9, (value7 << 2));
    freeblock(value9);
    store<U32>(value5, 28, copydest5);
    store<U32>(value5, 24, arg2);
done66:;
    store<U32>((value4 + (value7 << 2)), 0u, value6);
    store<U32>(value5, 20, value8);
    store<U64>((frame + 64u), 0u, 0ull);
    store<U16>(frame, 521, 0u);
    store<U64>(frame, 496, 137438953472ull);
    store<U32>(frame, 492, (frame + 428u));
    store<U64>(frame, 420, 274877906944ull);
    store<U32>(frame, 416, (frame + 384u));
    store<U32>(frame, 372, (frame + 116u));
    store<U64>(frame, 72, 4575657221408423936ull);
    store<U64>(frame, 376, 274877906944ull);
    store<U8>(frame, 520, 0u);
    store<U16>(frame, 504, 0u);
    store<U64>(frame, 512, 18446744069414584320ull);
    store<U64>(frame, 56, 0ull);
    store<U64>(frame, 108, 4575657222490554368ull);
    store<U8>(frame, 104, 0u);
    store<U64>(frame, 96, 1065353216ull);
    store<U8>(frame, 92, 0u);
    store<U8>(frame, 84, 0u);
    store<U8>(frame, 80, 1u);
    store<U16>(frame, 949, 0u);
    store<U64>(frame, 924, 137438953472ull);
    store<U32>(frame, 920, (frame + 856u));
    store<U64>(frame, 848, 274877906944ull);
    store<U32>(frame, 844, (frame + 812u));
    store<U32>(frame, 800, (frame + 544u));
    store<U8>(frame, 540, 0u);
    store<U8>(frame, 536, 0u);
    store<U8>(frame, 532, 0u);
    store<U8>(frame, 524, 0u);
    store<U32>(frame, 508, 4u);
    store<U64>(frame, 804, 274877906944ull);
    store<U16>(frame, 932, 0u);
    store<U64>(frame, 940, 18446744069414584320ull);
    store<U8>(frame, 948, 0u);
    store<U32>(frame, 936, 4u);
    store<U8>(frame, 968, 0u);
    store<U8>(frame, 964, 0u);
    store<U8>(frame, 960, 0u);
    store<U8>(frame, 952, 0u);
    store<U8>(frame, 972, 0u);
    indirect583(value10, (frame + 56u));
    if (!load<U8>(frame, 968)) goto done69;
    arg2 = load<U32>(frame, 964);
    if (arg2 == 4294967295u) goto done69;
    releasepathid(arg2);
    store<U32>(frame, 964, 4294967295u);
done69:;
    if (!load<U8>(frame, 960)) goto done70;
    arg2 = load<U32>(frame, 952);
    if (!arg2) goto done70;
    value4 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (value4 - 1u));
    if (value4 != 1u) goto done70;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done70:;
    if (!(U32(load<U8>(frame, 928)) & 1u)) goto done71;
    arg2 = load<U32>(frame, 920);
    if (!arg2) goto done71;
    freeblock(arg2);
done71:;
    if (!(U32(load<U8>(frame, 852)) & 1u)) goto done72;
    arg2 = load<U32>(frame, 844);
    if (!arg2) goto done72;
    freeblock(arg2);
done72:;
    if (!(U32(load<U8>(frame, 808)) & 1u)) goto done73;
    arg2 = load<U32>(frame, 800);
    if (!arg2) goto done73;
    freeblock(arg2);
done73:;
    if (!load<U8>(frame, 540)) goto done74;
    arg2 = load<U32>(frame, 536);
    if (arg2 == 4294967295u) goto done74;
    releasepathid(arg2);
    store<U32>(frame, 536, 4294967295u);
done74:;
    if (!load<U8>(frame, 532)) goto done75;
    arg2 = load<U32>(frame, 524);
    if (!arg2) goto done75;
    value4 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (value4 - 1u));
    if (value4 != 1u) goto done75;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done75:;
    if (!(U32(load<U8>(frame, 500)) & 1u)) goto done76;
    arg2 = load<U32>(frame, 492);
    if (!arg2) goto done76;
    freeblock(arg2);
done76:;
    if (!(U32(load<U8>(frame, 424)) & 1u)) goto done77;
    arg2 = load<U32>(frame, 416);
    if (!arg2) goto done77;
    freeblock(arg2);
done77:;
    if (!(U32(load<U8>(frame, 380)) & 1u)) goto done78;
    arg2 = load<U32>(frame, 372);
    if (!arg2) goto done78;
    freeblock(arg2);
done78:;
    arg2 = load<U32>(arg3, 16);
    store<U32>(arg3, 16, 0u);
    store<U32>(arg1, 12, 0u);
    store<U64>(arg1, 4, 0ull);
    store<U32>(arg1, 0, value6);
    store<U64>(arg1, 16, load<U64>(arg3, 0));
    store<U64>(arg1, 21, load<U64>(arg3, 5));
    store<U8>(arg1, 48, 1u);
    store<U8>(arg1, 44, 6u);
    store<U8>(arg1, 36, 2u);
    store<U32>(arg1, 32, arg2);
    goto done5;
done8:;
    if (comparebytes(arg2, 394519u, 7u)) goto done4;
    value6 = load<U32>(value10, 0);
    arg2 = load<U32>(value5, 24);
    word0 = arg2;
    value7 = load<U32>(value5, 20);
    value8 = value7 + 1u;
    if (word0 >= value8) {
        value4 = load<U32>(value5, 28);
        goto done79;
    }
    value4 = arg2 ? (arg2 << 1) : 16u;
    do {
        arg2 = value4;
        value4 = arg2 << 1;
    } while (arg2 < value8);
    value9 = load<U32>(value5, 28);
    value4 = allocblock((arg2 << 2));
    copydest6 = copymemory(value4, value9, (value7 << 2));
    freeblock(value9);
    store<U32>(value5, 28, copydest6);
    store<U32>(value5, 24, arg2);
done79:;
    store<U32>((value4 + (value7 << 2)), 0u, value6);
    store<U32>(value5, 20, value8);
    store<U64>((frame + 64u), 0u, 0ull);
    store<U16>(frame, 521, 0u);
    store<U64>(frame, 496, 137438953472ull);
    store<U32>(frame, 492, (frame + 428u));
    store<U64>(frame, 420, 274877906944ull);
    store<U32>(frame, 416, (frame + 384u));
    store<U32>(frame, 372, (frame + 116u));
    store<U64>(frame, 72, 4575657221408423936ull);
    store<U64>(frame, 376, 274877906944ull);
    store<U8>(frame, 520, 0u);
    store<U16>(frame, 504, 0u);
    store<U64>(frame, 512, 18446744069414584320ull);
    store<U64>(frame, 56, 0ull);
    store<U64>(frame, 108, 4575657222490554368ull);
    store<U8>(frame, 104, 0u);
    store<U64>(frame, 96, 1065353216ull);
    store<U8>(frame, 92, 0u);
    store<U8>(frame, 84, 0u);
    store<U8>(frame, 80, 1u);
    store<U16>(frame, 949, 0u);
    store<U64>(frame, 924, 137438953472ull);
    store<U32>(frame, 920, (frame + 856u));
    store<U64>(frame, 848, 274877906944ull);
    store<U32>(frame, 844, (frame + 812u));
    store<U32>(frame, 800, (frame + 544u));
    store<U8>(frame, 540, 0u);
    store<U8>(frame, 536, 0u);
    store<U8>(frame, 532, 0u);
    store<U8>(frame, 524, 0u);
    store<U32>(frame, 508, 4u);
    store<U64>(frame, 804, 274877906944ull);
    store<U16>(frame, 932, 0u);
    store<U64>(frame, 940, 18446744069414584320ull);
    store<U8>(frame, 948, 0u);
    store<U32>(frame, 936, 4u);
    store<U8>(frame, 968, 0u);
    store<U8>(frame, 964, 0u);
    store<U8>(frame, 960, 0u);
    store<U8>(frame, 952, 0u);
    store<U8>(frame, 972, 0u);
    indirect583(value10, (frame + 56u));
    if (!load<U8>(frame, 968)) goto done82;
    arg2 = load<U32>(frame, 964);
    if (arg2 == 4294967295u) goto done82;
    releasepathid(arg2);
    store<U32>(frame, 964, 4294967295u);
done82:;
    if (!load<U8>(frame, 960)) goto done83;
    arg2 = load<U32>(frame, 952);
    if (!arg2) goto done83;
    value4 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (value4 - 1u));
    if (value4 != 1u) goto done83;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done83:;
    if (!(U32(load<U8>(frame, 928)) & 1u)) goto done84;
    arg2 = load<U32>(frame, 920);
    if (!arg2) goto done84;
    freeblock(arg2);
done84:;
    if (!(U32(load<U8>(frame, 852)) & 1u)) goto done85;
    arg2 = load<U32>(frame, 844);
    if (!arg2) goto done85;
    freeblock(arg2);
done85:;
    if (!(U32(load<U8>(frame, 808)) & 1u)) goto done86;
    arg2 = load<U32>(frame, 800);
    if (!arg2) goto done86;
    freeblock(arg2);
done86:;
    if (!load<U8>(frame, 540)) goto done87;
    arg2 = load<U32>(frame, 536);
    if (arg2 == 4294967295u) goto done87;
    releasepathid(arg2);
    store<U32>(frame, 536, 4294967295u);
done87:;
    if (!load<U8>(frame, 532)) goto done88;
    arg2 = load<U32>(frame, 524);
    if (!arg2) goto done88;
    value4 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (value4 - 1u));
    if (value4 != 1u) goto done88;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done88:;
    if (!(U32(load<U8>(frame, 500)) & 1u)) goto done89;
    arg2 = load<U32>(frame, 492);
    if (!arg2) goto done89;
    freeblock(arg2);
done89:;
    if (!(U32(load<U8>(frame, 424)) & 1u)) goto done90;
    arg2 = load<U32>(frame, 416);
    if (!arg2) goto done90;
    freeblock(arg2);
done90:;
    if (!(U32(load<U8>(frame, 380)) & 1u)) goto done91;
    arg2 = load<U32>(frame, 372);
    if (!arg2) goto done91;
    freeblock(arg2);
done91:;
    arg2 = load<U32>(arg3, 16);
    store<U32>(arg3, 16, 0u);
    store<U64>(arg1, 4, 0ull);
    store<U32>(arg1, 0, value6);
    store<U64>(arg1, 12, 0ull);
    store<U64>(arg1, 20, load<U64>(arg3, 0));
    store<U64>(arg1, 25, load<U64>(arg3, 5));
    store<U8>(arg1, 48, 1u);
    store<U8>(arg1, 44, 7u);
    store<U8>(arg1, 40, 2u);
    store<U32>(arg1, 36, arg2);
    goto done5;
done7:;
    if (comparebytes(arg2, 395181u, 4u)) goto done4;
    store<U64>(frame, 20, 0ull);
    store<U8>(frame, 48, 0u);
    store<U64>(frame, 12, 0ull);
    arg2 = load<U32>(value10, 0);
    store<U32>(frame, 8, arg2);
    value4 = load<U32>(value5, 24);
    word0 = value4;
    value7 = load<U32>(value5, 20);
    value8 = value7 + 1u;
    if (word0 >= value8) {
        value4 = load<U32>(value5, 28);
        goto done92;
    }
    value4 = value4 ? (value4 << 1) : 16u;
    do {
        arg2 = value4;
        value4 = arg2 << 1;
    } while (arg2 < value8);
    value9 = load<U32>(value5, 28);
    value4 = allocblock((arg2 << 2));
    copydest7 = copymemory(value4, value9, (value7 << 2));
    freeblock(value9);
    store<U32>(value5, 28, copydest7);
    store<U32>(value5, 24, arg2);
    arg2 = load<U32>(frame, 8);
done92:;
    store<U32>((value4 + (value7 << 2)), 0u, arg2);
    store<U32>(value5, 20, value8);
    store<U64>((frame + 64u), 0u, 0ull);
    store<U16>(frame, 521, 0u);
    store<U64>(frame, 496, 137438953472ull);
    store<U32>(frame, 492, (frame + 428u));
    store<U64>(frame, 420, 274877906944ull);
    store<U32>(frame, 416, (frame + 384u));
    store<U32>(frame, 372, (frame + 116u));
    store<U64>(frame, 72, 4575657221408423936ull);
    store<U64>(frame, 376, 274877906944ull);
    store<U8>(frame, 520, 0u);
    store<U16>(frame, 504, 0u);
    store<U64>(frame, 512, 18446744069414584320ull);
    store<U64>(frame, 56, 0ull);
    store<U64>(frame, 108, 4575657222490554368ull);
    store<U8>(frame, 104, 0u);
    store<U64>(frame, 96, 1065353216ull);
    store<U8>(frame, 92, 0u);
    store<U8>(frame, 84, 0u);
    store<U8>(frame, 80, 1u);
    store<U16>(frame, 949, 0u);
    store<U64>(frame, 924, 137438953472ull);
    store<U32>(frame, 920, (frame + 856u));
    store<U64>(frame, 848, 274877906944ull);
    store<U32>(frame, 844, (frame + 812u));
    store<U32>(frame, 800, (frame + 544u));
    store<U8>(frame, 540, 0u);
    store<U8>(frame, 536, 0u);
    store<U8>(frame, 532, 0u);
    arg2 = frame + 524u;
    store<U8>(arg2, 0, 0u);
    store<U32>(frame, 508, 4u);
    store<U64>(frame, 804, 274877906944ull);
    store<U16>(frame, 932, 0u);
    store<U64>(frame, 940, 18446744069414584320ull);
    store<U8>(frame, 948, 0u);
    store<U32>(frame, 936, 4u);
    store<U8>(frame, 968, 0u);
    store<U8>(frame, 964, 0u);
    store<U8>(frame, 960, 0u);
    value4 = frame + 952u;
    store<U8>(value4, 0, 0u);
    store<U8>(frame, 972, 0u);
    indirect583(value10, (frame + 56u));
    if (!load<U8>(frame, 968)) goto done95;
    value5 = load<U32>(frame, 964);
    if (value5 == 4294967295u) goto done95;
    releasepathid(value5);
    store<U32>(frame, 964, 4294967295u);
done95:;
    if (load<U8>(frame, 960)) {
        owners555(value4);
    }
    if (!(U32(load<U8>(frame, 928)) & 1u)) goto done97;
    value4 = load<U32>(frame, 920);
    if (!value4) goto done97;
    freeblock(value4);
done97:;
    if (!(U32(load<U8>(frame, 852)) & 1u)) goto done98;
    value4 = load<U32>(frame, 844);
    if (!value4) goto done98;
    freeblock(value4);
done98:;
    if (!(U32(load<U8>(frame, 808)) & 1u)) goto done99;
    value4 = load<U32>(frame, 800);
    if (!value4) goto done99;
    freeblock(value4);
done99:;
    if (!load<U8>(frame, 540)) goto done100;
    value4 = load<U32>(frame, 536);
    if (value4 == 4294967295u) goto done100;
    releasepathid(value4);
    store<U32>(frame, 536, 4294967295u);
done100:;
    if (load<U8>(frame, 532)) {
        owners555(arg2);
    }
    if (!(U32(load<U8>(frame, 500)) & 1u)) goto done102;
    arg2 = load<U32>(frame, 492);
    if (!arg2) goto done102;
    freeblock(arg2);
done102:;
    if (!(U32(load<U8>(frame, 424)) & 1u)) goto done103;
    arg2 = load<U32>(frame, 416);
    if (!arg2) goto done103;
    freeblock(arg2);
done103:;
    if (!(U32(load<U8>(frame, 380)) & 1u)) goto done104;
    arg2 = load<U32>(frame, 372);
    if (!arg2) goto done104;
    freeblock(arg2);
done104:;
    arg2 = frame + 28u;
    value4 = load<U8>(frame, 48);
    if (value4 != 255u) {
        if (value4 == 2u) {
            store<U64>(arg2, 0, load<U64>(arg3, 0));
            store<U64>(arg2, 5, load<U64>(arg3, 5));
            value4 = load<U32>(arg3, 16);
            store<U32>(arg3, 16, 0u);
            arg3 = load<U32>(frame, 44);
            store<U32>(frame, 44, value4);
            if (!arg3) goto done106;
            value4 = load<U8>(arg3, 20);
            if (value4 != 255u) {
                word0 = frame + 56u;
                word1 = arg3;
                word2 = load<U32>(((value4 << 2) + 4554180u), 0u);
                reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
            }
            freeblock(arg3);
            store<U32>(arg1, 16, load<U32>(frame, 24));
            store<U64>(arg1, 8, load<U64>(frame, 16));
            store<U64>(arg1, 0, load<U64>(frame, 8));
            store<U8>(arg1, 40, 255u);
            store<U8>(arg1, 20, 0u);
            word0 = arg1 + 20u;
            goto done105;
        }
        word0 = frame + 56u;
        word1 = arg2;
        word2 = load<U32>(((value4 << 2) + 4554180u), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    }
    store<U64>(arg2, 0, load<U64>(arg3, 0));
    store<U64>(arg2, 5, load<U64>(arg3, 5));
    value4 = load<U32>(arg3, 16);
    store<U32>(arg3, 16, 0u);
    store<U32>(frame, 44, value4);
    store<U8>(frame, 48, 2u);
done106:;
    store<U64>(arg1, 0, load<U64>(frame, 8));
    store<U32>(arg1, 16, load<U32>(frame, 24));
    store<U64>(arg1, 8, load<U64>(frame, 16));
    store<U8>(arg1, 20, 0u);
    word0 = arg1 + 20u;
done105:;
    arg3 = word0;
    store<U64>(word0, 0, load<U64>(arg2, 0));
    store<U64>(arg3, 5, load<U64>(arg2, 5));
    value4 = load<U32>(arg2, 16);
    store<U32>(arg2, 16, 0u);
    store<U32>(arg3, 16, value4);
    arg3 = U32(load<U8>(frame, 48));
    store<U8>(arg1, 48, 1u);
    store<U8>(arg1, 44, 8u);
    store<U8>(arg1, 40, arg3);
    if (arg3 == 255u) goto done5;
    word0 = frame + 56u;
    word1 = arg2;
    word2 = load<U32>(((arg3 << 2) + 4554180u), 0u);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    if (load<U8>(arg1, 48)) goto done5;
    goto done3;
done6:;
    if (U32(load<U8>(arg2, 0)) != 103u) goto done4;
    value6 = load<U32>(value10, 0);
    arg2 = load<U32>(value5, 24);
    word0 = arg2;
    value7 = load<U32>(value5, 20);
    value8 = value7 + 1u;
    if (word0 >= value8) {
        value4 = load<U32>(value5, 28);
        goto done110;
    }
    value4 = arg2 ? (arg2 << 1) : 16u;
    do {
        arg2 = value4;
        value4 = arg2 << 1;
    } while (arg2 < value8);
    value9 = load<U32>(value5, 28);
    value4 = allocblock((arg2 << 2));
    copydest8 = copymemory(value4, value9, (value7 << 2));
    freeblock(value9);
    store<U32>(value5, 28, copydest8);
    store<U32>(value5, 24, arg2);
done110:;
    store<U32>((value4 + (value7 << 2)), 0u, value6);
    store<U32>(value5, 20, value8);
    arg2 = newblock(24u);
    store<U64>(arg2, 5, load<U64>(arg3, 5));
    store<U64>(arg2, 0, load<U64>(arg3, 0));
    value4 = load<U32>(arg3, 16);
    store<U32>(arg3, 16, 0u);
    store<U8>(arg2, 20, 2u);
    store<U32>(arg2, 16, value4);
    store<U64>((frame + 64u), 0u, 0ull);
    store<U64>(frame, 80, 0ull);
    store<U64>(frame, 56, 0ull);
    store<U64>(frame, 72, 1065353216ull);
    indirect1431(value10, (frame + 56u));
    freeblock(load<U32>(frame, 84));
    store<U8>(arg1, 48, 1u);
    store<U8>(arg1, 44, 4u);
    store<U32>(arg1, 16, arg2);
    store<U8>(arg1, 12, 0u);
    store<U8>(arg1, 4, 0u);
    store<U32>(arg1, 0, value6);
done5:;
    clientmem::popframe(frame, 976);
    return;
done4:;
    store<U8>(arg1, 48, 0u);
    store<U8>(arg1, 0, 0u);
done3:;
    word1 = load<U32>(value6, 4);
    wide1 = load<U64>(word1, 0);
    store<U64>(frame, 0, U64(__builtin_rotateleft64(wide1, 32ull)));
    browserhooks436(377009u, frame);
    __builtin_trap();
branch2:;
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 3622
void indirect3622(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, word0, word1, word2;
    U64 value5 = 0, wide1;
    arg3 = clientmem::pushframe(976);
    value3 = load<U32>(arg2, 0);
    arg2 = load<U32>(value3, 8);
    word0 = load<U32>(value3, 12);
    value5 = load<U64>(word0, 0);
    value4 = U32(value5);
    switch (((U32((value5 >> (32ull & 63)))) - 1u)) {
        case 0: goto done4;
        case 1: goto done2;
        case 2: goto done2;
        case 3: goto done11;
        case 4: goto done2;
        case 5: goto done7;
        case 6: goto done9;
        case 7: goto done10;
        default: goto done2;
    }
done11:;
    if (comparebytes(value4, 388473u, 4u)) goto done8;
    value4 = load<U32>(arg2, 0);
    store<U64>((arg3 + 64u), 0u, 0ull);
    store<U16>(arg3, 521, 0u);
    store<U64>(arg3, 496, 137438953472ull);
    store<U32>(arg3, 492, (arg3 + 428u));
    store<U64>(arg3, 420, 274877906944ull);
    store<U32>(arg3, 416, (arg3 + 384u));
    store<U32>(arg3, 372, (arg3 + 116u));
    store<U64>(arg3, 72, 4575657221408423936ull);
    store<U64>(arg3, 376, 274877906944ull);
    store<U8>(arg3, 520, 0u);
    store<U16>(arg3, 504, 0u);
    store<U64>(arg3, 512, 18446744069414584320ull);
    store<U64>(arg3, 56, 0ull);
    store<U64>(arg3, 108, 4575657222490554368ull);
    store<U8>(arg3, 104, 0u);
    store<U64>(arg3, 96, 1065353216ull);
    store<U8>(arg3, 92, 0u);
    store<U8>(arg3, 84, 0u);
    store<U8>(arg3, 80, 1u);
    store<U16>(arg3, 949, 0u);
    store<U64>(arg3, 924, 137438953472ull);
    store<U32>(arg3, 920, (arg3 + 856u));
    store<U64>(arg3, 848, 274877906944ull);
    store<U32>(arg3, 844, (arg3 + 812u));
    store<U32>(arg3, 800, (arg3 + 544u));
    store<U8>(arg3, 540, 0u);
    store<U8>(arg3, 536, 0u);
    store<U8>(arg3, 532, 0u);
    store<U8>(arg3, 524, 0u);
    store<U32>(arg3, 508, 4u);
    store<U64>(arg3, 804, 274877906944ull);
    store<U16>(arg3, 932, 0u);
    store<U64>(arg3, 940, 18446744069414584320ull);
    store<U8>(arg3, 948, 0u);
    store<U32>(arg3, 936, 4u);
    store<U8>(arg3, 968, 0u);
    store<U8>(arg3, 964, 0u);
    store<U8>(arg3, 960, 0u);
    store<U8>(arg3, 952, 0u);
    store<U8>(arg3, 972, 0u);
    indirect583(arg2, (arg3 + 56u));
    if (!load<U8>(arg3, 968)) goto done12;
    arg2 = load<U32>(arg3, 964);
    if (arg2 == 4294967295u) goto done12;
    releasepathid(arg2);
    store<U32>(arg3, 964, 4294967295u);
done12:;
    if (!load<U8>(arg3, 960)) goto done13;
    arg2 = load<U32>(arg3, 952);
    if (!arg2) goto done13;
    value3 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (value3 - 1u));
    if (value3 != 1u) goto done13;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done13:;
    if (!(U32(load<U8>(arg3, 928)) & 1u)) goto done14;
    arg2 = load<U32>(arg3, 920);
    if (!arg2) goto done14;
    freeblock(arg2);
done14:;
    if (!(U32(load<U8>(arg3, 852)) & 1u)) goto done15;
    arg2 = load<U32>(arg3, 844);
    if (!arg2) goto done15;
    freeblock(arg2);
done15:;
    if (!(U32(load<U8>(arg3, 808)) & 1u)) goto done16;
    arg2 = load<U32>(arg3, 800);
    if (!arg2) goto done16;
    freeblock(arg2);
done16:;
    if (!load<U8>(arg3, 540)) goto done17;
    arg2 = load<U32>(arg3, 536);
    if (arg2 == 4294967295u) goto done17;
    releasepathid(arg2);
    store<U32>(arg3, 536, 4294967295u);
done17:;
    if (!load<U8>(arg3, 532)) goto done18;
    arg2 = load<U32>(arg3, 524);
    if (!arg2) goto done18;
    value3 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (value3 - 1u));
    if (value3 != 1u) goto done18;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done18:;
    if (!(U32(load<U8>(arg3, 500)) & 1u)) goto done19;
    arg2 = load<U32>(arg3, 492);
    if (!arg2) goto done19;
    freeblock(arg2);
done19:;
    if (!(U32(load<U8>(arg3, 424)) & 1u)) goto done20;
    arg2 = load<U32>(arg3, 416);
    if (!arg2) goto done20;
    freeblock(arg2);
done20:;
    if (!(U32(load<U8>(arg3, 380)) & 1u)) goto done21;
    arg2 = load<U32>(arg3, 372);
    if (!arg2) goto done21;
    freeblock(arg2);
done21:;
    store<U8>(arg1, 48, 1u);
    store<U8>(arg1, 44, 9u);
    store<U8>(arg1, 4, 0u);
    store<U32>(arg1, 0, value4);
    store<U8>(arg1, 24, 1u);
    goto done3;
done10:;
    if (comparebytes(value4, 395146u, 8u)) goto done2;
    value4 = load<U32>(arg2, 0);
    store<U64>((arg3 + 64u), 0u, 0ull);
    store<U16>(arg3, 521, 0u);
    store<U64>(arg3, 496, 137438953472ull);
    store<U32>(arg3, 492, (arg3 + 428u));
    store<U64>(arg3, 420, 274877906944ull);
    store<U32>(arg3, 416, (arg3 + 384u));
    store<U32>(arg3, 372, (arg3 + 116u));
    store<U64>(arg3, 72, 4575657221408423936ull);
    store<U64>(arg3, 376, 274877906944ull);
    store<U8>(arg3, 520, 0u);
    store<U16>(arg3, 504, 0u);
    store<U64>(arg3, 512, 18446744069414584320ull);
    store<U64>(arg3, 56, 0ull);
    store<U64>(arg3, 108, 4575657222490554368ull);
    store<U8>(arg3, 104, 0u);
    store<U64>(arg3, 96, 1065353216ull);
    store<U8>(arg3, 92, 0u);
    store<U8>(arg3, 84, 0u);
    store<U8>(arg3, 80, 1u);
    store<U16>(arg3, 949, 0u);
    store<U64>(arg3, 924, 137438953472ull);
    store<U32>(arg3, 920, (arg3 + 856u));
    store<U64>(arg3, 848, 274877906944ull);
    store<U32>(arg3, 844, (arg3 + 812u));
    store<U32>(arg3, 800, (arg3 + 544u));
    store<U8>(arg3, 540, 0u);
    store<U8>(arg3, 536, 0u);
    store<U8>(arg3, 532, 0u);
    store<U8>(arg3, 524, 0u);
    store<U32>(arg3, 508, 4u);
    store<U64>(arg3, 804, 274877906944ull);
    store<U16>(arg3, 932, 0u);
    store<U64>(arg3, 940, 18446744069414584320ull);
    store<U8>(arg3, 948, 0u);
    store<U32>(arg3, 936, 4u);
    store<U8>(arg3, 968, 0u);
    store<U8>(arg3, 964, 0u);
    store<U8>(arg3, 960, 0u);
    store<U8>(arg3, 952, 0u);
    store<U8>(arg3, 972, 0u);
    indirect583(arg2, (arg3 + 56u));
    if (!load<U8>(arg3, 968)) goto done22;
    arg2 = load<U32>(arg3, 964);
    if (arg2 == 4294967295u) goto done22;
    releasepathid(arg2);
    store<U32>(arg3, 964, 4294967295u);
done22:;
    if (!load<U8>(arg3, 960)) goto done23;
    arg2 = load<U32>(arg3, 952);
    if (!arg2) goto done23;
    value3 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (value3 - 1u));
    if (value3 != 1u) goto done23;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done23:;
    if (!(U32(load<U8>(arg3, 928)) & 1u)) goto done24;
    arg2 = load<U32>(arg3, 920);
    if (!arg2) goto done24;
    freeblock(arg2);
done24:;
    if (!(U32(load<U8>(arg3, 852)) & 1u)) goto done25;
    arg2 = load<U32>(arg3, 844);
    if (!arg2) goto done25;
    freeblock(arg2);
done25:;
    if (!(U32(load<U8>(arg3, 808)) & 1u)) goto done26;
    arg2 = load<U32>(arg3, 800);
    if (!arg2) goto done26;
    freeblock(arg2);
done26:;
    if (!load<U8>(arg3, 540)) goto done27;
    arg2 = load<U32>(arg3, 536);
    if (arg2 == 4294967295u) goto done27;
    releasepathid(arg2);
    store<U32>(arg3, 536, 4294967295u);
done27:;
    if (!load<U8>(arg3, 532)) goto done28;
    arg2 = load<U32>(arg3, 524);
    if (!arg2) goto done28;
    value3 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (value3 - 1u));
    if (value3 != 1u) goto done28;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done28:;
    if (!(U32(load<U8>(arg3, 500)) & 1u)) goto done29;
    arg2 = load<U32>(arg3, 492);
    if (!arg2) goto done29;
    freeblock(arg2);
done29:;
    if (!(U32(load<U8>(arg3, 424)) & 1u)) goto done30;
    arg2 = load<U32>(arg3, 416);
    if (!arg2) goto done30;
    freeblock(arg2);
done30:;
    if (!(U32(load<U8>(arg3, 380)) & 1u)) goto done31;
    arg2 = load<U32>(arg3, 372);
    if (!arg2) goto done31;
    freeblock(arg2);
done31:;
    store<U8>(arg1, 48, 1u);
    store<U8>(arg1, 44, 10u);
    store<U8>(arg1, 4, 0u);
    store<U32>(arg1, 0, value4);
    store<U8>(arg1, 24, 1u);
    goto done3;
done9:;
    if (comparebytes(value4, 383566u, 7u)) goto done6;
    value4 = load<U32>(arg2, 0);
    store<U64>((arg3 + 64u), 0u, 0ull);
    store<U16>(arg3, 521, 0u);
    store<U64>(arg3, 496, 137438953472ull);
    store<U32>(arg3, 492, (arg3 + 428u));
    store<U64>(arg3, 420, 274877906944ull);
    store<U32>(arg3, 416, (arg3 + 384u));
    store<U32>(arg3, 372, (arg3 + 116u));
    store<U64>(arg3, 72, 4575657221408423936ull);
    store<U64>(arg3, 376, 274877906944ull);
    store<U8>(arg3, 520, 0u);
    store<U16>(arg3, 504, 0u);
    store<U64>(arg3, 512, 18446744069414584320ull);
    store<U64>(arg3, 56, 0ull);
    store<U64>(arg3, 108, 4575657222490554368ull);
    store<U8>(arg3, 104, 0u);
    store<U64>(arg3, 96, 1065353216ull);
    store<U8>(arg3, 92, 0u);
    store<U8>(arg3, 84, 0u);
    store<U8>(arg3, 80, 1u);
    store<U16>(arg3, 949, 0u);
    store<U64>(arg3, 924, 137438953472ull);
    store<U32>(arg3, 920, (arg3 + 856u));
    store<U64>(arg3, 848, 274877906944ull);
    store<U32>(arg3, 844, (arg3 + 812u));
    store<U32>(arg3, 800, (arg3 + 544u));
    store<U8>(arg3, 540, 0u);
    store<U8>(arg3, 536, 0u);
    store<U8>(arg3, 532, 0u);
    store<U8>(arg3, 524, 0u);
    store<U32>(arg3, 508, 4u);
    store<U64>(arg3, 804, 274877906944ull);
    store<U16>(arg3, 932, 0u);
    store<U64>(arg3, 940, 18446744069414584320ull);
    store<U8>(arg3, 948, 0u);
    store<U32>(arg3, 936, 4u);
    store<U8>(arg3, 968, 0u);
    store<U8>(arg3, 964, 0u);
    store<U8>(arg3, 960, 0u);
    store<U8>(arg3, 952, 0u);
    store<U8>(arg3, 972, 0u);
    indirect583(arg2, (arg3 + 56u));
    if (!load<U8>(arg3, 968)) goto done32;
    arg2 = load<U32>(arg3, 964);
    if (arg2 == 4294967295u) goto done32;
    releasepathid(arg2);
    store<U32>(arg3, 964, 4294967295u);
done32:;
    if (!load<U8>(arg3, 960)) goto done33;
    arg2 = load<U32>(arg3, 952);
    if (!arg2) goto done33;
    value3 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (value3 - 1u));
    if (value3 != 1u) goto done33;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done33:;
    if (!(U32(load<U8>(arg3, 928)) & 1u)) goto done34;
    arg2 = load<U32>(arg3, 920);
    if (!arg2) goto done34;
    freeblock(arg2);
done34:;
    if (!(U32(load<U8>(arg3, 852)) & 1u)) goto done35;
    arg2 = load<U32>(arg3, 844);
    if (!arg2) goto done35;
    freeblock(arg2);
done35:;
    if (!(U32(load<U8>(arg3, 808)) & 1u)) goto done36;
    arg2 = load<U32>(arg3, 800);
    if (!arg2) goto done36;
    freeblock(arg2);
done36:;
    if (!load<U8>(arg3, 540)) goto done37;
    arg2 = load<U32>(arg3, 536);
    if (arg2 == 4294967295u) goto done37;
    releasepathid(arg2);
    store<U32>(arg3, 536, 4294967295u);
done37:;
    if (!load<U8>(arg3, 532)) goto done38;
    arg2 = load<U32>(arg3, 524);
    if (!arg2) goto done38;
    value3 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (value3 - 1u));
    if (value3 != 1u) goto done38;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done38:;
    if (!(U32(load<U8>(arg3, 500)) & 1u)) goto done39;
    arg2 = load<U32>(arg3, 492);
    if (!arg2) goto done39;
    freeblock(arg2);
done39:;
    if (!(U32(load<U8>(arg3, 424)) & 1u)) goto done40;
    arg2 = load<U32>(arg3, 416);
    if (!arg2) goto done40;
    freeblock(arg2);
done40:;
    if (!(U32(load<U8>(arg3, 380)) & 1u)) goto done41;
    arg2 = load<U32>(arg3, 372);
    if (!arg2) goto done41;
    freeblock(arg2);
done41:;
    store<U8>(arg1, 48, 1u);
    store<U8>(arg1, 44, 11u);
    store<U8>(arg1, 4, 0u);
    store<U32>(arg1, 0, value4);
    store<U8>(arg1, 24, 1u);
    goto done3;
done8:;
    if (comparebytes(value4, 371564u, 4u)) goto done5;
    value4 = load<U32>(arg2, 0);
    store<U64>((arg3 + 64u), 0u, 0ull);
    store<U16>(arg3, 521, 0u);
    store<U64>(arg3, 496, 137438953472ull);
    store<U32>(arg3, 492, (arg3 + 428u));
    store<U64>(arg3, 420, 274877906944ull);
    store<U32>(arg3, 416, (arg3 + 384u));
    store<U32>(arg3, 372, (arg3 + 116u));
    store<U64>(arg3, 72, 4575657221408423936ull);
    store<U64>(arg3, 376, 274877906944ull);
    store<U8>(arg3, 520, 0u);
    store<U16>(arg3, 504, 0u);
    store<U64>(arg3, 512, 18446744069414584320ull);
    store<U64>(arg3, 56, 0ull);
    store<U64>(arg3, 108, 4575657222490554368ull);
    store<U8>(arg3, 104, 0u);
    store<U64>(arg3, 96, 1065353216ull);
    store<U8>(arg3, 92, 0u);
    store<U8>(arg3, 84, 0u);
    store<U8>(arg3, 80, 1u);
    store<U16>(arg3, 949, 0u);
    store<U64>(arg3, 924, 137438953472ull);
    store<U32>(arg3, 920, (arg3 + 856u));
    store<U64>(arg3, 848, 274877906944ull);
    store<U32>(arg3, 844, (arg3 + 812u));
    store<U32>(arg3, 800, (arg3 + 544u));
    store<U8>(arg3, 540, 0u);
    store<U8>(arg3, 536, 0u);
    store<U8>(arg3, 532, 0u);
    store<U8>(arg3, 524, 0u);
    store<U32>(arg3, 508, 4u);
    store<U64>(arg3, 804, 274877906944ull);
    store<U16>(arg3, 932, 0u);
    store<U64>(arg3, 940, 18446744069414584320ull);
    store<U8>(arg3, 948, 0u);
    store<U32>(arg3, 936, 4u);
    store<U8>(arg3, 968, 0u);
    store<U8>(arg3, 964, 0u);
    store<U8>(arg3, 960, 0u);
    store<U8>(arg3, 952, 0u);
    store<U8>(arg3, 972, 0u);
    indirect583(arg2, (arg3 + 56u));
    if (!load<U8>(arg3, 968)) goto done42;
    arg2 = load<U32>(arg3, 964);
    if (arg2 == 4294967295u) goto done42;
    releasepathid(arg2);
    store<U32>(arg3, 964, 4294967295u);
done42:;
    if (!load<U8>(arg3, 960)) goto done43;
    arg2 = load<U32>(arg3, 952);
    if (!arg2) goto done43;
    value3 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (value3 - 1u));
    if (value3 != 1u) goto done43;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done43:;
    if (!(U32(load<U8>(arg3, 928)) & 1u)) goto done44;
    arg2 = load<U32>(arg3, 920);
    if (!arg2) goto done44;
    freeblock(arg2);
done44:;
    if (!(U32(load<U8>(arg3, 852)) & 1u)) goto done45;
    arg2 = load<U32>(arg3, 844);
    if (!arg2) goto done45;
    freeblock(arg2);
done45:;
    if (!(U32(load<U8>(arg3, 808)) & 1u)) goto done46;
    arg2 = load<U32>(arg3, 800);
    if (!arg2) goto done46;
    freeblock(arg2);
done46:;
    if (!load<U8>(arg3, 540)) goto done47;
    arg2 = load<U32>(arg3, 536);
    if (arg2 == 4294967295u) goto done47;
    releasepathid(arg2);
    store<U32>(arg3, 536, 4294967295u);
done47:;
    if (!load<U8>(arg3, 532)) goto done48;
    arg2 = load<U32>(arg3, 524);
    if (!arg2) goto done48;
    value3 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (value3 - 1u));
    if (value3 != 1u) goto done48;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done48:;
    if (!(U32(load<U8>(arg3, 500)) & 1u)) goto done49;
    arg2 = load<U32>(arg3, 492);
    if (!arg2) goto done49;
    freeblock(arg2);
done49:;
    if (!(U32(load<U8>(arg3, 424)) & 1u)) goto done50;
    arg2 = load<U32>(arg3, 416);
    if (!arg2) goto done50;
    freeblock(arg2);
done50:;
    if (!(U32(load<U8>(arg3, 380)) & 1u)) goto done51;
    arg2 = load<U32>(arg3, 372);
    if (!arg2) goto done51;
    freeblock(arg2);
done51:;
    store<U64>(arg1, 4, 0ull);
    store<U32>(arg1, 0, value4);
    store<U8>(arg1, 48, 1u);
    store<U8>(arg1, 44, 5u);
    store<U64>(arg1, 12, 0ull);
    store<U8>(arg1, 20, 0u);
    store<U8>(arg1, 40, 1u);
    goto done3;
done7:;
    if (comparebytes(value4, 396597u, 6u)) goto done2;
    value4 = load<U32>(arg2, 0);
    store<U64>((arg3 + 64u), 0u, 0ull);
    store<U16>(arg3, 521, 0u);
    store<U64>(arg3, 496, 137438953472ull);
    store<U32>(arg3, 492, (arg3 + 428u));
    store<U64>(arg3, 420, 274877906944ull);
    store<U32>(arg3, 416, (arg3 + 384u));
    store<U32>(arg3, 372, (arg3 + 116u));
    store<U64>(arg3, 72, 4575657221408423936ull);
    store<U64>(arg3, 376, 274877906944ull);
    store<U8>(arg3, 520, 0u);
    store<U16>(arg3, 504, 0u);
    store<U64>(arg3, 512, 18446744069414584320ull);
    store<U64>(arg3, 56, 0ull);
    store<U64>(arg3, 108, 4575657222490554368ull);
    store<U8>(arg3, 104, 0u);
    store<U64>(arg3, 96, 1065353216ull);
    store<U8>(arg3, 92, 0u);
    store<U8>(arg3, 84, 0u);
    store<U8>(arg3, 80, 1u);
    store<U16>(arg3, 949, 0u);
    store<U64>(arg3, 924, 137438953472ull);
    store<U32>(arg3, 920, (arg3 + 856u));
    store<U64>(arg3, 848, 274877906944ull);
    store<U32>(arg3, 844, (arg3 + 812u));
    store<U32>(arg3, 800, (arg3 + 544u));
    store<U8>(arg3, 540, 0u);
    store<U8>(arg3, 536, 0u);
    store<U8>(arg3, 532, 0u);
    store<U8>(arg3, 524, 0u);
    store<U32>(arg3, 508, 4u);
    store<U64>(arg3, 804, 274877906944ull);
    store<U16>(arg3, 932, 0u);
    store<U64>(arg3, 940, 18446744069414584320ull);
    store<U8>(arg3, 948, 0u);
    store<U32>(arg3, 936, 4u);
    store<U8>(arg3, 968, 0u);
    store<U8>(arg3, 964, 0u);
    store<U8>(arg3, 960, 0u);
    store<U8>(arg3, 952, 0u);
    store<U8>(arg3, 972, 0u);
    indirect583(arg2, (arg3 + 56u));
    if (!load<U8>(arg3, 968)) goto done52;
    arg2 = load<U32>(arg3, 964);
    if (arg2 == 4294967295u) goto done52;
    releasepathid(arg2);
    store<U32>(arg3, 964, 4294967295u);
done52:;
    if (!load<U8>(arg3, 960)) goto done53;
    arg2 = load<U32>(arg3, 952);
    if (!arg2) goto done53;
    value3 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (value3 - 1u));
    if (value3 != 1u) goto done53;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done53:;
    if (!(U32(load<U8>(arg3, 928)) & 1u)) goto done54;
    arg2 = load<U32>(arg3, 920);
    if (!arg2) goto done54;
    freeblock(arg2);
done54:;
    if (!(U32(load<U8>(arg3, 852)) & 1u)) goto done55;
    arg2 = load<U32>(arg3, 844);
    if (!arg2) goto done55;
    freeblock(arg2);
done55:;
    if (!(U32(load<U8>(arg3, 808)) & 1u)) goto done56;
    arg2 = load<U32>(arg3, 800);
    if (!arg2) goto done56;
    freeblock(arg2);
done56:;
    if (!load<U8>(arg3, 540)) goto done57;
    arg2 = load<U32>(arg3, 536);
    if (arg2 == 4294967295u) goto done57;
    releasepathid(arg2);
    store<U32>(arg3, 536, 4294967295u);
done57:;
    if (!load<U8>(arg3, 532)) goto done58;
    arg2 = load<U32>(arg3, 524);
    if (!arg2) goto done58;
    value3 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (value3 - 1u));
    if (value3 != 1u) goto done58;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done58:;
    if (!(U32(load<U8>(arg3, 500)) & 1u)) goto done59;
    arg2 = load<U32>(arg3, 492);
    if (!arg2) goto done59;
    freeblock(arg2);
done59:;
    if (!(U32(load<U8>(arg3, 424)) & 1u)) goto done60;
    arg2 = load<U32>(arg3, 416);
    if (!arg2) goto done60;
    freeblock(arg2);
done60:;
    if (!(U32(load<U8>(arg3, 380)) & 1u)) goto done61;
    arg2 = load<U32>(arg3, 372);
    if (!arg2) goto done61;
    freeblock(arg2);
done61:;
    store<U64>(arg1, 4, 0ull);
    store<U32>(arg1, 0, value4);
    store<U8>(arg1, 48, 1u);
    store<U8>(arg1, 44, 6u);
    store<U64>(arg1, 9, 0ull);
    store<U8>(arg1, 36, 1u);
    goto done3;
done6:;
    if (comparebytes(value4, 394519u, 7u)) goto done2;
    value4 = load<U32>(arg2, 0);
    store<U64>((arg3 + 64u), 0u, 0ull);
    store<U16>(arg3, 521, 0u);
    store<U64>(arg3, 496, 137438953472ull);
    store<U32>(arg3, 492, (arg3 + 428u));
    store<U64>(arg3, 420, 274877906944ull);
    store<U32>(arg3, 416, (arg3 + 384u));
    store<U32>(arg3, 372, (arg3 + 116u));
    store<U64>(arg3, 72, 4575657221408423936ull);
    store<U64>(arg3, 376, 274877906944ull);
    store<U8>(arg3, 520, 0u);
    store<U16>(arg3, 504, 0u);
    store<U64>(arg3, 512, 18446744069414584320ull);
    store<U64>(arg3, 56, 0ull);
    store<U64>(arg3, 108, 4575657222490554368ull);
    store<U8>(arg3, 104, 0u);
    store<U64>(arg3, 96, 1065353216ull);
    store<U8>(arg3, 92, 0u);
    store<U8>(arg3, 84, 0u);
    store<U8>(arg3, 80, 1u);
    store<U16>(arg3, 949, 0u);
    store<U64>(arg3, 924, 137438953472ull);
    store<U32>(arg3, 920, (arg3 + 856u));
    store<U64>(arg3, 848, 274877906944ull);
    store<U32>(arg3, 844, (arg3 + 812u));
    store<U32>(arg3, 800, (arg3 + 544u));
    store<U8>(arg3, 540, 0u);
    store<U8>(arg3, 536, 0u);
    store<U8>(arg3, 532, 0u);
    store<U8>(arg3, 524, 0u);
    store<U32>(arg3, 508, 4u);
    store<U64>(arg3, 804, 274877906944ull);
    store<U16>(arg3, 932, 0u);
    store<U64>(arg3, 940, 18446744069414584320ull);
    store<U8>(arg3, 948, 0u);
    store<U32>(arg3, 936, 4u);
    store<U8>(arg3, 968, 0u);
    store<U8>(arg3, 964, 0u);
    store<U8>(arg3, 960, 0u);
    store<U8>(arg3, 952, 0u);
    store<U8>(arg3, 972, 0u);
    indirect583(arg2, (arg3 + 56u));
    if (!load<U8>(arg3, 968)) goto done62;
    arg2 = load<U32>(arg3, 964);
    if (arg2 == 4294967295u) goto done62;
    releasepathid(arg2);
    store<U32>(arg3, 964, 4294967295u);
done62:;
    if (!load<U8>(arg3, 960)) goto done63;
    arg2 = load<U32>(arg3, 952);
    if (!arg2) goto done63;
    value3 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (value3 - 1u));
    if (value3 != 1u) goto done63;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done63:;
    if (!(U32(load<U8>(arg3, 928)) & 1u)) goto done64;
    arg2 = load<U32>(arg3, 920);
    if (!arg2) goto done64;
    freeblock(arg2);
done64:;
    if (!(U32(load<U8>(arg3, 852)) & 1u)) goto done65;
    arg2 = load<U32>(arg3, 844);
    if (!arg2) goto done65;
    freeblock(arg2);
done65:;
    if (!(U32(load<U8>(arg3, 808)) & 1u)) goto done66;
    arg2 = load<U32>(arg3, 800);
    if (!arg2) goto done66;
    freeblock(arg2);
done66:;
    if (!load<U8>(arg3, 540)) goto done67;
    arg2 = load<U32>(arg3, 536);
    if (arg2 == 4294967295u) goto done67;
    releasepathid(arg2);
    store<U32>(arg3, 536, 4294967295u);
done67:;
    if (!load<U8>(arg3, 532)) goto done68;
    arg2 = load<U32>(arg3, 524);
    if (!arg2) goto done68;
    value3 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (value3 - 1u));
    if (value3 != 1u) goto done68;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done68:;
    if (!(U32(load<U8>(arg3, 500)) & 1u)) goto done69;
    arg2 = load<U32>(arg3, 492);
    if (!arg2) goto done69;
    freeblock(arg2);
done69:;
    if (!(U32(load<U8>(arg3, 424)) & 1u)) goto done70;
    arg2 = load<U32>(arg3, 416);
    if (!arg2) goto done70;
    freeblock(arg2);
done70:;
    if (!(U32(load<U8>(arg3, 380)) & 1u)) goto done71;
    arg2 = load<U32>(arg3, 372);
    if (!arg2) goto done71;
    freeblock(arg2);
done71:;
    store<U64>(arg1, 4, 0ull);
    store<U32>(arg1, 0, value4);
    store<U8>(arg1, 48, 1u);
    store<U8>(arg1, 44, 7u);
    store<U64>(arg1, 12, 0ull);
    store<U8>(arg1, 20, 0u);
    store<U8>(arg1, 40, 1u);
    goto done3;
done5:;
    if (comparebytes(value4, 395181u, 4u)) goto done2;
    store<U64>(arg3, 20, 0ull);
    store<U8>(arg3, 48, 0u);
    store<U64>(arg3, 12, 0ull);
    store<U32>(arg3, 8, load<U32>(arg2, 0));
    store<U64>((arg3 + 64u), 0u, 0ull);
    store<U16>(arg3, 521, 0u);
    store<U64>(arg3, 496, 137438953472ull);
    store<U32>(arg3, 492, (arg3 + 428u));
    store<U64>(arg3, 420, 274877906944ull);
    store<U32>(arg3, 416, (arg3 + 384u));
    store<U32>(arg3, 372, (arg3 + 116u));
    store<U64>(arg3, 72, 4575657221408423936ull);
    store<U64>(arg3, 376, 274877906944ull);
    store<U8>(arg3, 520, 0u);
    store<U16>(arg3, 504, 0u);
    store<U64>(arg3, 512, 18446744069414584320ull);
    store<U64>(arg3, 56, 0ull);
    store<U64>(arg3, 108, 4575657222490554368ull);
    store<U8>(arg3, 104, 0u);
    store<U64>(arg3, 96, 1065353216ull);
    store<U8>(arg3, 92, 0u);
    store<U8>(arg3, 84, 0u);
    store<U8>(arg3, 80, 1u);
    store<U16>(arg3, 949, 0u);
    store<U64>(arg3, 924, 137438953472ull);
    store<U32>(arg3, 920, (arg3 + 856u));
    store<U64>(arg3, 848, 274877906944ull);
    store<U32>(arg3, 844, (arg3 + 812u));
    store<U32>(arg3, 800, (arg3 + 544u));
    store<U8>(arg3, 540, 0u);
    store<U8>(arg3, 536, 0u);
    store<U8>(arg3, 532, 0u);
    value4 = arg3 + 524u;
    store<U8>(value4, 0, 0u);
    store<U32>(arg3, 508, 4u);
    store<U64>(arg3, 804, 274877906944ull);
    store<U16>(arg3, 932, 0u);
    store<U64>(arg3, 940, 18446744069414584320ull);
    store<U8>(arg3, 948, 0u);
    store<U32>(arg3, 936, 4u);
    store<U8>(arg3, 968, 0u);
    store<U8>(arg3, 964, 0u);
    store<U8>(arg3, 960, 0u);
    value3 = arg3 + 952u;
    store<U8>(value3, 0, 0u);
    store<U8>(arg3, 972, 0u);
    indirect583(arg2, (arg3 + 56u));
    if (!load<U8>(arg3, 968)) goto done72;
    arg2 = load<U32>(arg3, 964);
    if (arg2 == 4294967295u) goto done72;
    releasepathid(arg2);
    store<U32>(arg3, 964, 4294967295u);
done72:;
    if (load<U8>(arg3, 960)) {
        owners555(value3);
    }
    if (!(U32(load<U8>(arg3, 928)) & 1u)) goto done74;
    arg2 = load<U32>(arg3, 920);
    if (!arg2) goto done74;
    freeblock(arg2);
done74:;
    if (!(U32(load<U8>(arg3, 852)) & 1u)) goto done75;
    arg2 = load<U32>(arg3, 844);
    if (!arg2) goto done75;
    freeblock(arg2);
done75:;
    if (!(U32(load<U8>(arg3, 808)) & 1u)) goto done76;
    arg2 = load<U32>(arg3, 800);
    if (!arg2) goto done76;
    freeblock(arg2);
done76:;
    if (!load<U8>(arg3, 540)) goto done77;
    arg2 = load<U32>(arg3, 536);
    if (arg2 == 4294967295u) goto done77;
    releasepathid(arg2);
    store<U32>(arg3, 536, 4294967295u);
done77:;
    if (load<U8>(arg3, 532)) {
        owners555(value4);
    }
    if (!(U32(load<U8>(arg3, 500)) & 1u)) goto done79;
    arg2 = load<U32>(arg3, 492);
    if (!arg2) goto done79;
    freeblock(arg2);
done79:;
    if (!(U32(load<U8>(arg3, 424)) & 1u)) goto done80;
    arg2 = load<U32>(arg3, 416);
    if (!arg2) goto done80;
    freeblock(arg2);
done80:;
    if (!(U32(load<U8>(arg3, 380)) & 1u)) goto done81;
    arg2 = load<U32>(arg3, 372);
    if (!arg2) goto done81;
    freeblock(arg2);
done81:;
    arg2 = load<U8>(arg3, 48);
    if (arg2 == 1u) goto done82;
    if (arg2 == 255u) goto done82;
    word0 = arg3 + 56u;
    word1 = arg3 + 28u;
    word2 = load<U32>(((arg2 << 2) + 4554180u), 0u);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
done82:;
    store<U64>(arg1, 0, load<U64>(arg3, 8));
    store<U32>(arg1, 16, load<U32>(arg3, 24));
    store<U64>(arg1, 8, load<U64>(arg3, 16));
    store<U8>(arg1, 48, 1u);
    store<U8>(arg1, 44, 8u);
    store<U8>(arg1, 40, 1u);
    store<U8>(arg1, 20, 0u);
    goto done3;
done4:;
    if (U32(load<U8>(value4, 0)) != 103u) goto done2;
    value4 = load<U32>(arg2, 0);
    value3 = newblock(24u);
    store<U8>(value3, 20, 1u);
    store<U64>((arg3 + 64u), 0u, 0ull);
    store<U64>(arg3, 80, 0ull);
    store<U64>(arg3, 56, 0ull);
    store<U64>(arg3, 72, 1065353216ull);
    indirect1431(arg2, (arg3 + 56u));
    freeblock(load<U32>(arg3, 84));
    store<U8>(arg1, 48, 1u);
    store<U8>(arg1, 44, 4u);
    store<U32>(arg1, 16, value3);
    store<U8>(arg1, 12, 0u);
    store<U8>(arg1, 4, 0u);
    store<U32>(arg1, 0, value4);
done3:;
    clientmem::popframe(arg3, 976);
    return;
done2:;
    store<U8>(arg1, 48, 0u);
    store<U8>(arg1, 0, 0u);
    word1 = load<U32>(value3, 12);
    wide1 = load<U64>(word1, 0);
    store<U64>(arg3, 0, U64(__builtin_rotateleft64(wide1, 32ull)));
    browserhooks436(377009u, arg3);
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 3624
void indirect3624(U32 input) {
    U32 word0, word1;
    input = load<U32>(input, 12);
    if (input) {
        word0 = input;
        word1 = load<U32>(input, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
}

// 原函式 3626
void indirect3626(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    store<U32>(input, 0, 4553068u);
    value1 = load<U32>(input, 8);
    value2 = load<U32>(value1, 4) - 1u;
    store<U32>(value1, 4, value2);
    if (value2 == 4294967295u) {
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(input, 0, 4552996u);
    value1 = load<U32>(input, 4);
    if (value1) {
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    freeblock(input);
}

// 原函式 3627
U32 indirect3627(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    store<U32>(input, 0, 4553068u);
    value1 = load<U32>(input, 8);
    value2 = load<U32>(value1, 4) - 1u;
    store<U32>(value1, 4, value2);
    if (value2 == 4294967295u) {
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(input, 0, 4552996u);
    value1 = load<U32>(input, 4);
    if (value1) {
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    return input;
}

// 原函式 3629
void indirect3629(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, word0, word1;
    store<U32>(input, 0, 4553092u);
    value2 = input + 8u;
    value1 = load<U32>(input, 40);
    if (!value1) goto done2;
    value3 = load<U32>(value1, 4);
    store<U32>(value1, 4, (value3 - 1u));
    if (value3) goto done2;
    word0 = value1;
    word1 = load<U32>(value1, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(value1);
done2:;
    value1 = load<U32>(value2, 0);
    value2 = load<U32>(value1, 4) - 1u;
    store<U32>(value1, 4, value2);
    if (value2 == 4294967295u) {
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(input, 0, 4552996u);
    value1 = load<U32>(input, 4);
    if (value1) {
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    freeblock(input);
}

// 原函式 3630
U32 indirect3630(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, word0, word1;
    store<U32>(input, 0, 4553092u);
    value2 = input + 8u;
    value1 = load<U32>(input, 40);
    if (!value1) goto done2;
    value3 = load<U32>(value1, 4);
    store<U32>(value1, 4, (value3 - 1u));
    if (value3) goto done2;
    word0 = value1;
    word1 = load<U32>(value1, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(value1);
done2:;
    value1 = load<U32>(value2, 0);
    value2 = load<U32>(value1, 4) - 1u;
    store<U32>(value1, 4, value2);
    if (value2 == 4294967295u) {
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(input, 0, 4552996u);
    value1 = load<U32>(input, 4);
    if (value1) {
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    return input;
}

// 原函式 3631
void indirect3631(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, word0, word1;
    U32 word2, word3;
    word0 = load<U32>(arg2, 16);
    value3 = (word0 + (load<U32>(arg1, 20) * 12u)) - 12u;
    if (!load<U8>(value3, 8)) goto done2;
    word0 = load<U32>(value3, 4);
    value4 = word0 - load<U32>(value3, 0);
    word0 = value4;
    word1 = load<U32>(arg2, 12);
    value2 = load<U32>(arg2, 8);
    word2 = value2;
    if (S32(word0) > S32((word1 - word2))) goto done2;
    if (!(S32(value4) <= 0)) {
        value2 = 0u;
        do {
            value5 = load<U32>(arg1, 12);
            word1 = load<U32>(value3, 0) + value2;
            word1 = load<S8>(word1, 0);
            word2 = load<U32>(value5, 0);
            word2 = load<U32>(word2, 20);
            word0 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value5, word1);
            value5 = load<U32>(arg1, 12);
            word1 = value5;
            word2 = load<U32>(arg2, 8) + value2;
            word2 = load<S8>(word2, 0);
            word3 = load<U32>(value5, 0);
            word3 = load<U32>(word3, 20);
            if (word0 != reinterpret_cast<U32(*)(U32, U32)>(word3)(word1, word2)) goto done2;
            ++value2;
            word1 = value2;
        } while (value4 != word1);
        goto done4;
    done4:;
        value2 = load<U32>(arg2, 8);
    }
    store<U32>(arg2, 0, 4294966302u);
    store<U32>(arg2, 8, (value2 + value4));
    store<U32>(arg2, 40, load<U32>(arg1, 4));
    return;
done2:;
    store<U32>(arg2, 0, 4294966303u);
    store<U32>(arg2, 40, 0u);
}

// 原函式 3632
void indirect3632(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    store<U32>(input, 0, 4553212u);
    value1 = load<U32>(input, 8);
    value2 = load<U32>(value1, 4) - 1u;
    store<U32>(value1, 4, value2);
    if (value2 == 4294967295u) {
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(input, 0, 4552996u);
    value1 = load<U32>(input, 4);
    if (value1) {
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    freeblock(input);
}

// 原函式 3633
U32 indirect3633(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    store<U32>(input, 0, 4553212u);
    value1 = load<U32>(input, 8);
    value2 = load<U32>(value1, 4) - 1u;
    store<U32>(value1, 4, value2);
    if (value2 == 4294967295u) {
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(input, 0, 4552996u);
    value1 = load<U32>(input, 4);
    if (value1) {
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    return input;
}

// 原函式 3635
void indirect3635(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    store<U32>(input, 0, 4553236u);
    value1 = load<U32>(input, 8);
    value2 = load<U32>(value1, 4) - 1u;
    store<U32>(value1, 4, value2);
    if (value2 == 4294967295u) {
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(input, 0, 4552996u);
    value1 = load<U32>(input, 4);
    if (value1) {
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    freeblock(input);
}

// 原函式 3636
U32 indirect3636(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    store<U32>(input, 0, 4553236u);
    value1 = load<U32>(input, 8);
    value2 = load<U32>(value1, 4) - 1u;
    store<U32>(value1, 4, value2);
    if (value2 == 4294967295u) {
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(input, 0, 4552996u);
    value1 = load<U32>(input, 4);
    if (value1) {
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    return input;
}

// 原函式 3639
void indirect3639(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, word0;
    U32 word1, word2, word3, word4;
    value2 = stackptr + 4294967232u;
    stackptr = value2;
    value3 = load<U32>(arg2, 8);
    word0 = value3;
    value4 = load<U32>(arg2, 12);
    word1 = value4;
    if (!(word0 != word1)) goto branch9;
    value11 = 1u;
    if (!load<U8>(arg1, 91)) goto done3;
    if ((value3 + 1u) == value4) goto done3;
    value5 = load<U8>(value3, 0);
    store<U8>(value2, 24, value5);
    value3 = load<U8>(value3, 1);
    store<U8>(value2, 25, value3);
    if (load<U8>(arg1, 89)) {
        value4 = load<U32>(arg1, 12);
        word3 = load<U32>(value4, 0);
        word3 = load<U32>(word3, 20);
        word1 = reinterpret_cast<U32(*)(U32, U32)>(word3)(value4, U32(S32((value5 << 24)) >> (24 & 31)));
        store<U8>(value2, 24, word1);
        value5 = load<U32>(arg1, 12);
        word3 = load<U32>(value5, 0);
        word3 = load<U32>(word3, 20);
        word1 = reinterpret_cast<U32(*)(U32, U32)>(word3)(value5, U32(S32((value3 << 24)) >> (24 & 31)));
        store<U8>(value2, 25, word1);
    }
    store<U32>(value2, 16, 0u);
    store<U64>(value2, 8, 0ull);
    store<U8>(value2, 50, 0u);
    store<U16>(value2, 48, U32(load<U16>(value2, 24)));
    store<U8>(value2, 59, 2u);
    strings1984((value2 + 32u), (value2 + 48u));
    store<U32>(value2, 16, load<U32>(value2, 40));
    store<U64>(value2, 8, load<U64>(value2, 32));
    word0 = load<U32>(value2, 12);
    value5 = load<S8>(value2, 19);
    word1 = value5;
    if (U32(S32(value5) < 0) ? word0 : (word1 & 255u)) goto done12;
    word0 = load<U32>(value2, 52);
    value3 = load<U8>(value2, 59);
    word1 = value3;
    value3 = S32((value3 << 24)) >> (24 & 31);
    value4 = U32(S32(value3) < 0) ? word0 : word1;
    word0 = value4;
    if (word0 > 2u) goto done12;
    word0 = value2 + 32u;
    value6 = load<U32>(arg1, 16);
    word1 = value6;
    word2 = load<U32>(value2, 48);
    value3 = U32(S32(value3) < 0) ? word2 : (value2 + 48u);
    word2 = value3;
    word3 = value3 + value4;
    word4 = load<U32>(value6, 0);
    word4 = load<U32>(word4, 16);
    reinterpret_cast<void(*)(U32, U32, U32, U32)>(word4)(word0, word1, word2, word3);
    if (S32(value5) < 0) {
        freeblock(load<U32>(value2, 8));
    }
    store<U32>(value2, 16, load<U32>(value2, 40));
    store<U64>(value2, 8, load<U64>(value2, 32));
    word0 = load<U32>(value2, 12);
    value5 = load<S8>(value2, 19);
    switch (U32(U32(U32(S32(value5) < 0) ? word0 : (value5 & 255u)) - 1u)) {
        case 0: goto done15;
        case 1: goto done14;
        case 2: goto done14;
        case 3: goto done14;
        case 4: goto done14;
        case 5: goto done14;
        case 6: goto done14;
        case 7: goto done14;
        case 8: goto done14;
        case 9: goto done14;
        case 10: goto done14;
        case 11: goto done15;
        default: goto done14;
    }
done15:;
    value4 = load<U8>(value2, 59);
    value3 = U32(S32((value4 << 24)) >> (24 & 31));
    if (S32(value5) >= 0) {
        if (S32(value3) >= 0) {
            store<U32>(value2, 16, load<U32>(value2, 56));
            store<U64>(value2, 8, load<U64>(value2, 48));
            goto done11;
        }
        word1 = load<U32>(value2, 48);
        word2 = load<U32>(value2, 52);
        word0 = assigninlinetext((value2 + 8u), word1, word2);
        goto done12;
    }
    word1 = load<U32>(value2, 48);
    value5 = S32(value3) < 0;
    word2 = load<U32>(value2, 52);
    word0 = assignheaptext((value2 + 8u), (value5 ? word1 : (value2 + 48u)), (value5 ? word2 : value4));
    goto done12;
done14:;
    if (S32(value5) < 0) {
        store<U8>(load<U32>(value2, 8), 0u, 0u);
        store<U32>(value2, 12, 0u);
        goto done12;
    }
    store<U8>(value2, 19, 0u);
    store<U8>(value2, 8, 0u);
done12:;
    textview{value2, 48}.release();
done11:;
    word0 = load<U32>(value2, 12);
    value5 = load<U8>(value2, 19);
    word1 = value5;
    value5 = S32((value5 << 24)) >> (24 & 31);
    value3 = U32(U32(S32(value5) < 0) ? word0 : word1);
    if (S32(value5) < 0) {
        freeblock(load<U32>(value2, 8));
    }
    if (value3) {
        value3 = load<U32>(arg1, 60);
        word0 = value3;
        value5 = load<U32>(arg1, 56);
        word1 = value5;
        if (word0 != word1) {
            value4 = 1u;
            value3 = S32((value3 - value5)) >> (1 & 31);
            value3 = U32(U32(value3 > 1u) ? value3 : 1u);
            value6 = U32(load<U8>(value2, 24));
            value8 = U32(load<U8>(value2, 25));
            do {
                value9 = value5 + (value7 << 1);
                word0 = value9;
                if (U32(load<U8>(word0, 0)) == value6) {
                    if (value8 == U32(load<U8>(value9, 1))) goto done5;
                }
                ++value7;
                word0 = value7;
            } while (word0 != value3);
        }
        value5 = 0u;
        if (!load<U8>(arg1, 90)) goto done6;
        word0 = load<U32>(arg1, 44);
        if (word0 == load<U32>(arg1, 48)) goto done6;
        value8 = 0u;
        store<U8>(value2, 50, 0u);
        store<U16>(value2, 48, U32(load<U16>(value2, 24)));
        store<U8>(value2, 59, 2u);
        word0 = value2 + 32u;
        value5 = load<U32>(arg1, 16);
        word1 = value5;
        value3 = value2 + 48u;
        word2 = value3;
        word3 = value3 | 2u;
        word4 = load<U32>(value5, 0);
        word4 = load<U32>(word4, 16);
        reinterpret_cast<void(*)(U32, U32, U32, U32)>(word4)(word0, word1, word2, word3);
        textview{value2, 48}.release();
        value4 = U32(load<S8>(value2, 43));
        value5 = load<U32>(arg1, 48);
        value7 = load<U32>(arg1, 44);
        value6 = sdiv<S32>((value5 - value7), 24u);
        if (value5 != value7) {
            value14 = U32(U32(value6 > 1u) ? value6 : 1u);
            word0 = load<U32>(value2, 36);
            value3 = S32(value4) < 0;
            value5 = value3 ? word0 : (value4 & 255u);
            word0 = load<U32>(value2, 32);
            value10 = value3 ? word0 : (value2 + 32u);
            value8 = 1u;
            value9 = 0u;
            do {
                value3 = value7 + (value9 * 24u);
                word0 = load<U32>(value3, 4);
                value11 = load<U8>(value3, 11);
                value13 = S32(S8(value11)) < 0;
                value11 = value13 ? word0 : value11;
                value12 = U32(value5 > value11) ? value11 : value5;
                if (value12) {
                    word1 = load<U32>(value3, 0);
                    value13 = comparebytes(value10, (value13 ? word1 : value3), value12);
                    if (value13) goto done29;
                }
                if (!(value5 >= value11)) {
                    goto done27;
                done29:;
                    if (S32(value13) < 0) goto done27;
                }
                word1 = load<U32>(value3, 16);
                value11 = load<U8>(value3, 23);
                value13 = S32(S8(value11)) < 0;
                value11 = value13 ? word1 : value11;
                value12 = U32(value5 < value11) ? value5 : value11;
                if (value12) {
                    value3 = value3 + 12u;
                    word0 = load<U32>(value3, 0);
                    value3 = comparebytes((value13 ? word0 : value3), value10, value12);
                    if (value3) goto done31;
                }
                if (value5 > value11) goto done27;
                goto done8;
            done31:;
                if (S32(value3) >= 0) goto done8;
            done27:;
                ++value9;
                value8 = U32(value9 < value6);
            } while (value9 != value14);
        }
        value6 = 0u;
        word0 = 0u;
        goto done7;
    }
    value5 = 0u;
    goto done3;
branch9:;
    value4 = U32(load<U8>(arg1, 88));
    goto done2;
done8:;
    value6 = 5u;
    word0 = 1u;
done7:;
    value5 = word0;
    if (S32(value4) < 0) {
        freeblock(load<U32>(value2, 32));
    }
    if ((value8 & 1u)) goto done4;
done6:;
    word0 = load<U32>(arg1, 68);
    if (word0 == load<U32>(arg1, 72)) {
        value3 = value5;
        goto done34;
    }
    value3 = value2 + 24u;
    browserhooks1982((value2 + 48u), (arg1 + 8u), value3, (value3 | 2u));
    value3 = load<U32>(arg1, 72);
    value12 = load<U32>(arg1, 68);
    value14 = sdiv<S32>((value3 - value12), 12u);
    value11 = U32(load<S8>(value2, 59));
    if (value3 != value12) {
        value10 = 0u;
        word0 = load<U32>(value2, 52);
        value4 = value11 & 255u;
        value3 = S32(value11) < 0;
        value13 = value3 ? word0 : value4;
        value8 = 1u;
        value16 = U32(U32(value14 > 1u) ? value14 : 1u);
        if (value3) {
            word0 = load<U32>(value2, 48);
            value7 = value3 ? word0 : (value2 + 48u);
            do {
                value4 = value12 + (value10 * 12u);
                word0 = load<U32>(value4, 4);
                value3 = load<U8>(value4, 11);
                word1 = value3;
                value9 = S32(S8(value3)) < 0;
                word2 = value9;
                if ((word2 ? word0 : word1) == value13) {
                    value3 = 1u;
                    value6 = 5u;
                    if (!value13) goto done38;
                    word1 = load<U32>(value4, 0);
                    if (!(comparebytes(value7, (value9 ? word1 : value4), value13))) goto done38;
                }
                ++value10;
                value8 = U32(value10 < value14);
            } while (value10 != value16);
            goto done39;
        }
        do {
            value3 = value12 + (value10 * 12u);
            word1 = load<U32>(value3, 4);
            value6 = load<U8>(value3, 11);
            word2 = value6;
            value6 = S32(S8(value6)) < 0;
            word3 = value6;
            if (value13 != (word3 ? word1 : word2)) goto done44;
            if (!value11) {
                value3 = 1u;
                if (!value8) goto done34;
                value4 = 1u;
                value11 = 2u;
                goto done2;
            }
            word0 = load<U32>(value3, 0);
            value7 = value6 ? word0 : value3;
            value9 = value2 + 48u;
            value6 = value4;
            do {
                word0 = load<U8>(value9, 0);
                if (word0 != U32(load<U8>(value7, 0))) goto done44;
                value3 = 1u;
                ++value7;
                ++value9;
                --value6;
            } while (value6);
            value6 = 5u;
            goto done38;
        done44:;
            ++value10;
            value8 = U32(value10 < value14);
        } while (value10 != value16);
    done39:;
        value6 = 0u;
        value3 = value5;
    done38:;
        if (S32(value11) >= 0) goto done36;
        freeblock(load<U32>(value2, 48));
        value5 = value3;
        if (!value8) goto done34;
        goto done4;
    }
    if (S32(value11) >= 0) {
        value3 = value5;
        goto done34;
    }
    freeblock(load<U32>(value2, 48));
    value3 = value5;
    goto done34;
done36:;
    value5 = value3;
    if (value8) goto done4;
done34:;
    value5 = load<U8>(value2, 24);
    value6 = S32((value5 << 24)) >> (24 & 31);
    word0 = value6;
    if (S32(word0) >= 0) {
        word0 = load<U32>(arg1, 12);
        value7 = load<U32>(word0, 8);
        value8 = load<U32>((value7 + (value5 << 2)), 0u);
        word0 = value8;
        value5 = load<U32>(arg1, 80);
        word1 = value5;
        if (!(word0 & word1)) {
            if (value6 != 95u) goto done51;
            if (!(value5 & 1024u)) goto done51;
        }
        value9 = load<U8>(value2, 25);
        value10 = S32((value9 << 24)) >> (24 & 31);
        word0 = value10;
        if (S32(word0) < 0) goto done51;
        value4 = 1u;
        if (((load<U32>((value7 + (value9 << 2)), 0u)) & value5)) goto done5;
        if (!(value5 & 1024u)) goto done51;
        if (value10 == 95u) goto done5;
    done51:;
        value7 = load<U32>(arg1, 84);
        word1 = value7;
        if ((value8 & word1)) goto done48;
        if (value6 != 95u) goto done49;
        if ((value7 & 1024u)) goto done48;
        goto done49;
    }
    value7 = load<U32>(arg1, 84);
done49:;
    value4 = 1u;
    value5 = load<U8>(value2, 25);
    value6 = S32((value5 << 24)) >> (24 & 31);
    word0 = value6;
    if (S32(word0) < 0) goto done5;
    word0 = load<U32>(arg1, 12);
    word0 = load<U32>(word0, 8) + (value5 << 2);
    if ((load<U32>(word0, 0) & value7)) goto done48;
    if (value6 != 95u) goto done5;
    if (!(value7 & 1024u)) goto done5;
done48:;
    value4 = value3;
done5:;
    value11 = 2u;
    goto done2;
done4:;
    if (value6) {
        value4 = value5;
        value11 = 2u;
        goto done2;
    }
    value11 = 2u;
done3:;
    word1 = load<U32>(arg2, 8);
    value8 = load<U8>(word1, 0);
    store<U8>(value2, 8, value8);
    if (load<U8>(arg1, 89)) {
        value3 = load<U32>(arg1, 12);
        word3 = load<U32>(value3, 0);
        word3 = load<U32>(word3, 20);
        value8 = reinterpret_cast<U32(*)(U32, U32)>(word3)(value3, U32(S32((value8 << 24)) >> (24 & 31)));
        store<U8>(value2, 8, value8);
    }
    value6 = load<U32>(arg1, 24);
    word0 = value6;
    value3 = load<U32>(arg1, 20);
    word1 = value3;
    if (word0 != word1) {
        value4 = 1u;
        value6 = value6 - value3;
        value6 = U32(U32(value6 > 1u) ? value6 : 1u);
        value7 = 0u;
        value9 = value8 & 255u;
        do {
            if (value9 == U32(load<U8>((value3 + value7), 0u))) goto done2;
            ++value7;
            word0 = value7;
        } while (word0 != value6);
    }
    value3 = load<U32>(arg1, 84);
    word0 = value3;
    if (!word0) {
        word0 = load<U32>(arg1, 32);
        if (word0 == load<U32>(arg1, 36)) goto done57;
    }
    if (S32(S8(value8)) >= 0) {
        word0 = 1u;
        word1 = load<U32>(arg1, 12);
        word1 = load<U32>(word1, 8) + ((value8 & 255u) << 2);
        if ((load<U32>(word1, 0) & value3)) goto done59;
    }
    word0 = (value3 >> 10) & U32((value8 & 255u) == 95u);
done59:;
    value6 = word0;
    value7 = load<U32>(arg1, 32);
    word0 = value7;
    value3 = load<U32>(arg1, 36);
    word1 = value3;
    if (word0 == word1) goto done61;
    value4 = value8 & 255u;
    do {
        if (U32(load<U8>(value7, 0)) == value4) goto done61;
        ++value7;
        word0 = value7;
    } while (word0 != value3);
    value7 = value3;
done61:;
    value4 = 1u;
    if ((value6 ^ 4294967295u) & U32(value3 == value7)) goto done2;
done57:;
    value6 = load<U32>(arg1, 44);
    word0 = value6;
    value7 = load<U32>(arg1, 48);
    word1 = value7;
    if (word0 == word1) {
        value4 = value5;
        goto done63;
    }
    if (load<U8>(arg1, 90)) {
        store<U8>(value2, 49, 0u);
        store<U8>(value2, 48, value8);
        store<U8>(value2, 59, 1u);
        word0 = value2 + 32u;
        value3 = load<U32>(arg1, 16);
        word1 = value3;
        value4 = value2 + 48u;
        word2 = value4;
        word3 = value4 | 1u;
        word4 = load<U32>(value3, 0);
        word4 = load<U32>(word4, 16);
        reinterpret_cast<void(*)(U32, U32, U32, U32)>(word4)(word0, word1, word2, word3);
        textview{value2, 48}.release();
        value6 = load<U32>(arg1, 44);
        value7 = load<U32>(arg1, 48);
        word0 = load<U8>(value2, 43);
        goto done65;
    }
    store<U8>(value2, 33, 0u);
    store<U8>(value2, 32, value8);
    store<U8>(value2, 43, 1u);
    word0 = 1u;
done65:;
    value10 = word0;
    value14 = sdiv<S32>((value7 - value6), 24u);
    if (value6 == value7) {
        value7 = 0u;
        word0 = value5;
        goto done68;
    }
    word0 = load<U32>(value2, 36);
    value4 = S32(S8(value10)) < 0;
    value3 = value4 ? word0 : value10;
    value16 = U32(U32(value14 > 1u) ? value14 : 1u);
    word0 = load<U32>(value2, 32);
    value13 = value4 ? word0 : (value2 + 32u);
    value7 = 1u;
    value9 = 0u;
    do {
        value4 = value6 + (value9 * 24u);
        word0 = load<U32>(value4, 4);
        value12 = load<U8>(value4, 11);
        value15 = S32(S8(value12)) < 0;
        value12 = value15 ? word0 : value12;
        value17 = U32(value3 > value12) ? value12 : value3;
        if (value17) {
            word1 = load<U32>(value4, 0);
            value15 = comparebytes(value13, (value15 ? word1 : value4), value17);
            if (value15) goto done73;
        }
        if (!(value3 >= value12)) {
            goto done71;
        done73:;
            if (S32(value15) < 0) goto done71;
        }
        word1 = load<U32>(value4, 16);
        value12 = load<U8>(value4, 23);
        value15 = S32(S8(value12)) < 0;
        value12 = value15 ? word1 : value12;
        value17 = U32(value3 < value12) ? value3 : value12;
        if (value17) {
            value4 = value4 + 12u;
            word0 = load<U32>(value4, 0);
            value4 = comparebytes((value15 ? word0 : value4), value13, value17);
            if (value4) goto done76;
        }
        if (value3 > value12) goto done71;
        goto done75;
    done76:;
        if (S32(value4) < 0) goto done71;
    done75:;
        word0 = 1u;
        goto done68;
    done71:;
        ++value9;
        value7 = U32(value9 < value14);
    } while (value9 != value16);
    word0 = value5;
done68:;
    value4 = word0;
    if (S32(S8(value10)) < 0) {
        freeblock(load<U32>(value2, 32));
    }
    if (value7) goto done2;
done63:;
    value5 = value4;
    word0 = load<U32>(arg1, 68);
    if (word0 != load<U32>(arg1, 72)) {
        browserhooks1982((value2 + 48u), (arg1 + 8u), (value2 + 8u), (value2 + 9u));
        value3 = load<U8>(value2, 59);
        value14 = U32(S32((value3 << 24)) >> (24 & 31));
        value4 = load<U32>(arg1, 72);
        value16 = load<U32>(arg1, 68);
        value13 = sdiv<S32>((value4 - value16), 12u);
        if (value4 != value16) {
            value17 = U32(U32(value13 > 1u) ? value13 : 1u);
            word0 = load<U32>(value2, 52);
            value15 = S32(value14) < 0;
            value12 = value15 ? word0 : value3;
            word0 = load<U32>(value2, 48);
            value18 = value15 ? word0 : (value2 + 48u);
            value8 = 1u;
            value10 = 0u;
            do {
                value4 = value16 + (value10 * 12u);
                word1 = load<U32>(value4, 4);
                value6 = load<U8>(value4, 11);
                word2 = value6;
                value6 = S32(S8(value6)) < 0;
                word3 = value6;
                if (value12 != (word3 ? word1 : word2)) goto done86;
                word0 = load<U32>(value4, 0);
                value7 = value6 ? word0 : value4;
                if (!value15) {
                    value9 = value2 + 48u;
                    value6 = value3;
                    if (value14) goto done87;
                    value4 = 1u;
                    if (!value8) goto done80;
                    goto done2;
                }
                value4 = 1u;
                if (!value12) goto done83;
                if (!comparebytes(value18, value7, value12)) goto done83;
                goto done86;
            done87:;
                do {
                    word0 = load<U8>(value9, 0);
                    if (word0 != U32(load<U8>(value7, 0))) goto done86;
                    value4 = 1u;
                    ++value7;
                    ++value9;
                    --value6;
                } while (value6);
                goto done84;
            done86:;
                ++value10;
                value8 = U32(value10 < value13);
            } while (value10 != value17);
            value4 = value5;
        done84:;
            if (!(S32(value14) >= 0)) {
            done83:;
                freeblock(load<U32>(value2, 48));
                if (!value8) goto done80;
                goto done2;
            }
            if (value8) goto done2;
            goto done80;
        }
        if (S32(value14) < 0) {
            freeblock(load<U32>(value2, 48));
        }
        value4 = value5;
    done80:;
        value8 = U32(load<U8>(value2, 8));
    }
    if (S32(S8(value8)) < 0) goto done2;
    value5 = load<U32>(arg1, 80);
    word0 = value5;
    word1 = load<U32>(arg1, 12);
    value3 = value8 & 255u;
    word1 = load<U32>(word1, 8) + (value3 << 2);
    if (!(word0 & load<U32>(word1, 0))) {
        if (!U32(((value5 & 1024u) >> 10) & U32(value3 == 95u))) goto done2;
    }
    value4 = 1u;
done2:;
    word0 = arg2;
    if (U32(load<U8>(arg1, 88)) != (value4 & 255u)) {
        store<U32>(arg2, 0, 4294966301u);
        store<U32>(arg2, 8, (load<U32>(arg2, 8) + value11));
        word1 = load<U32>(arg1, 4);
        goto done92;
    }
    store<U32>(arg2, 0, 4294966303u);
    word1 = 0u;
done92:;
    store<U32>(word0, 40, word1);
    clientmem::popframe(value2, 64);
}

// 原函式 3641
void indirect3641(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    value2 = load<U32>(arg2, 8);
    if (value2 == load<U32>(arg2, 12)) goto done2;
    value3 = load<U32>(arg1, 12);
    word1 = load<S8>(value2, 0);
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 20);
    word0 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value3, word1) & 255u;
    if (word0 != U32(load<U8>(arg1, 20))) goto done2;
    store<U32>(arg2, 0, 4294966301u);
    store<U32>(arg2, 8, (load<U32>(arg2, 8) + 1u));
    store<U32>(arg2, 40, load<U32>(arg1, 4));
    return;
done2:;
    store<U32>(arg2, 0, 4294966303u);
    store<U32>(arg2, 40, 0u);
}

// 原函式 3642
void indirect3642(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    store<U32>(input, 0, 4553140u);
    value1 = load<U32>(input, 8);
    value2 = load<U32>(value1, 4) - 1u;
    store<U32>(value1, 4, value2);
    if (value2 == 4294967295u) {
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(input, 0, 4552996u);
    value1 = load<U32>(input, 4);
    if (value1) {
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    freeblock(input);
}

// 原函式 3643
U32 indirect3643(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    store<U32>(input, 0, 4553140u);
    value1 = load<U32>(input, 8);
    value2 = load<U32>(value1, 4) - 1u;
    store<U32>(value1, 4, value2);
    if (value2 == 4294967295u) {
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(input, 0, 4552996u);
    value1 = load<U32>(input, 4);
    if (value1) {
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    return input;
}

// 原函式 3645
void indirect3645(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    store<U32>(input, 0, 4553164u);
    value1 = load<U32>(input, 8);
    value2 = load<U32>(value1, 4) - 1u;
    store<U32>(value1, 4, value2);
    if (value2 == 4294967295u) {
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(input, 0, 4552996u);
    value1 = load<U32>(input, 4);
    if (value1) {
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    freeblock(input);
}

// 原函式 3646
U32 indirect3646(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    store<U32>(input, 0, 4553164u);
    value1 = load<U32>(input, 8);
    value2 = load<U32>(value1, 4) - 1u;
    store<U32>(value1, 4, value2);
    if (value2 == 4294967295u) {
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(input, 0, 4552996u);
    value1 = load<U32>(input, 4);
    if (value1) {
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    return input;
}

// 原函式 3655
void indirect3655(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 copydest6;
    U32 word0, word1, word2;
    U32 copydest;
    U32 copydest2;
    U32 copydest3;
    U32 copydest4;
    U32 copydest5;
    U32 copydest7;
    U32 copydest8;
    U64 value10 = 0, wide1;
    frame = clientmem::pushframe(976);
    arg3 = load<U32>(arg2, 0);
    value4 = load<U32>(arg3, 20);
    word0 = load<U32>(arg3, 16);
    value10 = load<U64>(word0, 0);
    arg2 = U32(value10);
    value5 = U32((value10 >> (32ull & 63)));
    switch ((value5 - 3u)) {
        case 0: goto done12;
        case 1: goto done13;
        default: goto done10;
    }
done13:;
    if (comparebytes(arg2, 375261u, 4u)) goto done9;
    word0 = 3u;
    goto done11;
done12:;
    if (comparebytes(arg2, 394504u, 3u)) goto done4;
    store<U8>(arg1, 8, 0u);
    store<U8>(arg1, 0, 0u);
    word0 = 2u;
done11:;
    arg2 = word0;
    store<U8>(arg1, 48, 1u);
    store<U8>(arg1, 44, arg2);
    goto done2;
done10:;
    switch ((value5 - 1u)) {
        case 0: goto done5;
        case 1: goto done4;
        case 2: goto done4;
        case 3: goto done4;
        case 4: goto done4;
        case 5: goto done8;
        case 6: goto done14;
        case 7: goto done15;
        default: goto done4;
    }
done15:;
    if (comparebytes(arg2, 395146u, 8u)) goto done4;
    value5 = load<U32>(value4, 0);
    arg2 = load<U32>(value4, 40);
    word0 = arg2;
    value6 = load<U32>(value4, 36);
    value7 = value6 + 1u;
    if (word0 >= value7) {
        arg2 = load<U32>(value4, 44);
        goto done16;
    }
    arg2 = arg2 ? (arg2 << 1) : 16u;
    do {
        arg3 = arg2;
        arg2 = arg3 << 1;
    } while (arg3 < value7);
    value8 = load<U32>(value4, 44);
    arg2 = allocblock((arg3 << 2));
    copydest = copymemory(arg2, value8, (value6 << 2));
    freeblock(value8);
    store<U32>(value4, 44, copydest);
    store<U32>(value4, 40, arg3);
done16:;
    store<U32>((arg2 + (value6 << 2)), 0u, value5);
    store<U32>(value4, 36, value7);
    store<U64>((frame + 64u), 0u, 0ull);
    store<U16>(frame, 521, 0u);
    store<U64>(frame, 496, 137438953472ull);
    store<U32>(frame, 492, (frame + 428u));
    store<U64>(frame, 420, 274877906944ull);
    store<U32>(frame, 416, (frame + 384u));
    store<U32>(frame, 372, (frame + 116u));
    store<U64>(frame, 72, 4575657221408423936ull);
    store<U64>(frame, 376, 274877906944ull);
    store<U8>(frame, 520, 0u);
    store<U16>(frame, 504, 0u);
    store<U64>(frame, 512, 18446744069414584320ull);
    store<U64>(frame, 56, 0ull);
    store<U64>(frame, 108, 4575657222490554368ull);
    store<U8>(frame, 104, 0u);
    store<U64>(frame, 96, 1065353216ull);
    store<U8>(frame, 92, 0u);
    store<U8>(frame, 84, 0u);
    store<U8>(frame, 80, 1u);
    store<U16>(frame, 949, 0u);
    store<U64>(frame, 924, 137438953472ull);
    store<U32>(frame, 920, (frame + 856u));
    store<U64>(frame, 848, 274877906944ull);
    store<U32>(frame, 844, (frame + 812u));
    store<U32>(frame, 800, (frame + 544u));
    store<U8>(frame, 540, 0u);
    store<U8>(frame, 536, 0u);
    store<U8>(frame, 532, 0u);
    store<U8>(frame, 524, 0u);
    store<U32>(frame, 508, 4u);
    store<U64>(frame, 804, 274877906944ull);
    store<U16>(frame, 932, 0u);
    store<U64>(frame, 940, 18446744069414584320ull);
    store<U8>(frame, 948, 0u);
    store<U32>(frame, 936, 4u);
    store<U8>(frame, 968, 0u);
    store<U8>(frame, 964, 0u);
    store<U8>(frame, 960, 0u);
    store<U8>(frame, 952, 0u);
    store<U8>(frame, 972, 0u);
    indirect583(value4, (frame + 56u));
    if (!load<U8>(frame, 968)) goto done19;
    arg2 = load<U32>(frame, 964);
    if (arg2 == 4294967295u) goto done19;
    releasepathid(arg2);
    store<U32>(frame, 964, 4294967295u);
done19:;
    if (!load<U8>(frame, 960)) goto done20;
    arg2 = load<U32>(frame, 952);
    if (!arg2) goto done20;
    arg3 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (arg3 - 1u));
    if (arg3 != 1u) goto done20;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done20:;
    if (!(U32(load<U8>(frame, 928)) & 1u)) goto done21;
    arg2 = load<U32>(frame, 920);
    if (!arg2) goto done21;
    freeblock(arg2);
done21:;
    if (!(U32(load<U8>(frame, 852)) & 1u)) goto done22;
    arg2 = load<U32>(frame, 844);
    if (!arg2) goto done22;
    freeblock(arg2);
done22:;
    if (!(U32(load<U8>(frame, 808)) & 1u)) goto done23;
    arg2 = load<U32>(frame, 800);
    if (!arg2) goto done23;
    freeblock(arg2);
done23:;
    if (!load<U8>(frame, 540)) goto done24;
    arg2 = load<U32>(frame, 536);
    if (arg2 == 4294967295u) goto done24;
    releasepathid(arg2);
    store<U32>(frame, 536, 4294967295u);
done24:;
    if (!load<U8>(frame, 532)) goto done25;
    arg2 = load<U32>(frame, 524);
    if (!arg2) goto done25;
    arg3 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (arg3 - 1u));
    if (arg3 != 1u) goto done25;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done25:;
    if (!(U32(load<U8>(frame, 500)) & 1u)) goto done26;
    arg2 = load<U32>(frame, 492);
    if (!arg2) goto done26;
    freeblock(arg2);
done26:;
    if (!(U32(load<U8>(frame, 424)) & 1u)) goto done27;
    arg2 = load<U32>(frame, 416);
    if (!arg2) goto done27;
    freeblock(arg2);
done27:;
    if (!(U32(load<U8>(frame, 380)) & 1u)) goto done28;
    arg2 = load<U32>(frame, 372);
    if (!arg2) goto done28;
    freeblock(arg2);
done28:;
    store<U8>(arg1, 48, 1u);
    store<U8>(arg1, 44, 10u);
    store<U8>(arg1, 4, 0u);
    store<U32>(arg1, 0, value5);
    store<U8>(arg1, 24, 0u);
    goto done2;
done14:;
    if (comparebytes(arg2, 383566u, 7u)) goto done7;
    value5 = load<U32>(value4, 0);
    arg2 = load<U32>(value4, 40);
    word0 = arg2;
    value6 = load<U32>(value4, 36);
    value7 = value6 + 1u;
    if (word0 >= value7) {
        arg2 = load<U32>(value4, 44);
        goto done29;
    }
    arg2 = arg2 ? (arg2 << 1) : 16u;
    do {
        arg3 = arg2;
        arg2 = arg3 << 1;
    } while (arg3 < value7);
    value8 = load<U32>(value4, 44);
    arg2 = allocblock((arg3 << 2));
    copydest2 = copymemory(arg2, value8, (value6 << 2));
    freeblock(value8);
    store<U32>(value4, 44, copydest2);
    store<U32>(value4, 40, arg3);
done29:;
    store<U32>((arg2 + (value6 << 2)), 0u, value5);
    store<U32>(value4, 36, value7);
    store<U64>((frame + 64u), 0u, 0ull);
    store<U16>(frame, 521, 0u);
    store<U64>(frame, 496, 137438953472ull);
    store<U32>(frame, 492, (frame + 428u));
    store<U64>(frame, 420, 274877906944ull);
    store<U32>(frame, 416, (frame + 384u));
    store<U32>(frame, 372, (frame + 116u));
    store<U64>(frame, 72, 4575657221408423936ull);
    store<U64>(frame, 376, 274877906944ull);
    store<U8>(frame, 520, 0u);
    store<U16>(frame, 504, 0u);
    store<U64>(frame, 512, 18446744069414584320ull);
    store<U64>(frame, 56, 0ull);
    store<U64>(frame, 108, 4575657222490554368ull);
    store<U8>(frame, 104, 0u);
    store<U64>(frame, 96, 1065353216ull);
    store<U8>(frame, 92, 0u);
    store<U8>(frame, 84, 0u);
    store<U8>(frame, 80, 1u);
    store<U16>(frame, 949, 0u);
    store<U64>(frame, 924, 137438953472ull);
    store<U32>(frame, 920, (frame + 856u));
    store<U64>(frame, 848, 274877906944ull);
    store<U32>(frame, 844, (frame + 812u));
    store<U32>(frame, 800, (frame + 544u));
    store<U8>(frame, 540, 0u);
    store<U8>(frame, 536, 0u);
    store<U8>(frame, 532, 0u);
    store<U8>(frame, 524, 0u);
    store<U32>(frame, 508, 4u);
    store<U64>(frame, 804, 274877906944ull);
    store<U16>(frame, 932, 0u);
    store<U64>(frame, 940, 18446744069414584320ull);
    store<U8>(frame, 948, 0u);
    store<U32>(frame, 936, 4u);
    store<U8>(frame, 968, 0u);
    store<U8>(frame, 964, 0u);
    store<U8>(frame, 960, 0u);
    store<U8>(frame, 952, 0u);
    store<U8>(frame, 972, 0u);
    indirect583(value4, (frame + 56u));
    if (!load<U8>(frame, 968)) goto done32;
    arg2 = load<U32>(frame, 964);
    if (arg2 == 4294967295u) goto done32;
    releasepathid(arg2);
    store<U32>(frame, 964, 4294967295u);
done32:;
    if (!load<U8>(frame, 960)) goto done33;
    arg2 = load<U32>(frame, 952);
    if (!arg2) goto done33;
    arg3 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (arg3 - 1u));
    if (arg3 != 1u) goto done33;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done33:;
    if (!(U32(load<U8>(frame, 928)) & 1u)) goto done34;
    arg2 = load<U32>(frame, 920);
    if (!arg2) goto done34;
    freeblock(arg2);
done34:;
    if (!(U32(load<U8>(frame, 852)) & 1u)) goto done35;
    arg2 = load<U32>(frame, 844);
    if (!arg2) goto done35;
    freeblock(arg2);
done35:;
    if (!(U32(load<U8>(frame, 808)) & 1u)) goto done36;
    arg2 = load<U32>(frame, 800);
    if (!arg2) goto done36;
    freeblock(arg2);
done36:;
    if (!load<U8>(frame, 540)) goto done37;
    arg2 = load<U32>(frame, 536);
    if (arg2 == 4294967295u) goto done37;
    releasepathid(arg2);
    store<U32>(frame, 536, 4294967295u);
done37:;
    if (!load<U8>(frame, 532)) goto done38;
    arg2 = load<U32>(frame, 524);
    if (!arg2) goto done38;
    arg3 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (arg3 - 1u));
    if (arg3 != 1u) goto done38;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done38:;
    if (!(U32(load<U8>(frame, 500)) & 1u)) goto done39;
    arg2 = load<U32>(frame, 492);
    if (!arg2) goto done39;
    freeblock(arg2);
done39:;
    if (!(U32(load<U8>(frame, 424)) & 1u)) goto done40;
    arg2 = load<U32>(frame, 416);
    if (!arg2) goto done40;
    freeblock(arg2);
done40:;
    if (!(U32(load<U8>(frame, 380)) & 1u)) goto done41;
    arg2 = load<U32>(frame, 372);
    if (!arg2) goto done41;
    freeblock(arg2);
done41:;
    store<U8>(arg1, 48, 1u);
    store<U8>(arg1, 44, 11u);
    store<U8>(arg1, 4, 0u);
    store<U32>(arg1, 0, value5);
    store<U8>(arg1, 24, 0u);
    goto done2;
done9:;
    if (!comparebytes(arg2, 388473u, 4u)) goto done3;
    if (comparebytes(arg2, 371564u, 4u)) goto done6;
    value5 = load<U32>(value4, 0);
    arg2 = load<U32>(value4, 40);
    word0 = arg2;
    value6 = load<U32>(value4, 36);
    value7 = value6 + 1u;
    if (word0 >= value7) {
        arg2 = load<U32>(value4, 44);
        goto done42;
    }
    arg2 = arg2 ? (arg2 << 1) : 16u;
    do {
        arg3 = arg2;
        arg2 = arg3 << 1;
    } while (arg3 < value7);
    value8 = load<U32>(value4, 44);
    arg2 = allocblock((arg3 << 2));
    copydest3 = copymemory(arg2, value8, (value6 << 2));
    freeblock(value8);
    store<U32>(value4, 44, copydest3);
    store<U32>(value4, 40, arg3);
done42:;
    store<U32>((arg2 + (value6 << 2)), 0u, value5);
    store<U32>(value4, 36, value7);
    store<U64>((frame + 64u), 0u, 0ull);
    store<U16>(frame, 521, 0u);
    store<U64>(frame, 496, 137438953472ull);
    store<U32>(frame, 492, (frame + 428u));
    store<U64>(frame, 420, 274877906944ull);
    store<U32>(frame, 416, (frame + 384u));
    store<U32>(frame, 372, (frame + 116u));
    store<U64>(frame, 72, 4575657221408423936ull);
    store<U64>(frame, 376, 274877906944ull);
    store<U8>(frame, 520, 0u);
    store<U16>(frame, 504, 0u);
    store<U64>(frame, 512, 18446744069414584320ull);
    store<U64>(frame, 56, 0ull);
    store<U64>(frame, 108, 4575657222490554368ull);
    store<U8>(frame, 104, 0u);
    store<U64>(frame, 96, 1065353216ull);
    store<U8>(frame, 92, 0u);
    store<U8>(frame, 84, 0u);
    store<U8>(frame, 80, 1u);
    store<U16>(frame, 949, 0u);
    store<U64>(frame, 924, 137438953472ull);
    store<U32>(frame, 920, (frame + 856u));
    store<U64>(frame, 848, 274877906944ull);
    store<U32>(frame, 844, (frame + 812u));
    store<U32>(frame, 800, (frame + 544u));
    store<U8>(frame, 540, 0u);
    store<U8>(frame, 536, 0u);
    store<U8>(frame, 532, 0u);
    store<U8>(frame, 524, 0u);
    store<U32>(frame, 508, 4u);
    store<U64>(frame, 804, 274877906944ull);
    store<U16>(frame, 932, 0u);
    store<U64>(frame, 940, 18446744069414584320ull);
    store<U8>(frame, 948, 0u);
    store<U32>(frame, 936, 4u);
    store<U8>(frame, 968, 0u);
    store<U8>(frame, 964, 0u);
    store<U8>(frame, 960, 0u);
    store<U8>(frame, 952, 0u);
    store<U8>(frame, 972, 0u);
    indirect583(value4, (frame + 56u));
    if (!load<U8>(frame, 968)) goto done45;
    arg2 = load<U32>(frame, 964);
    if (arg2 == 4294967295u) goto done45;
    releasepathid(arg2);
    store<U32>(frame, 964, 4294967295u);
done45:;
    if (!load<U8>(frame, 960)) goto done46;
    arg2 = load<U32>(frame, 952);
    if (!arg2) goto done46;
    arg3 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (arg3 - 1u));
    if (arg3 != 1u) goto done46;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done46:;
    if (!(U32(load<U8>(frame, 928)) & 1u)) goto done47;
    arg2 = load<U32>(frame, 920);
    if (!arg2) goto done47;
    freeblock(arg2);
done47:;
    if (!(U32(load<U8>(frame, 852)) & 1u)) goto done48;
    arg2 = load<U32>(frame, 844);
    if (!arg2) goto done48;
    freeblock(arg2);
done48:;
    if (!(U32(load<U8>(frame, 808)) & 1u)) goto done49;
    arg2 = load<U32>(frame, 800);
    if (!arg2) goto done49;
    freeblock(arg2);
done49:;
    if (!load<U8>(frame, 540)) goto done50;
    arg2 = load<U32>(frame, 536);
    if (arg2 == 4294967295u) goto done50;
    releasepathid(arg2);
    store<U32>(frame, 536, 4294967295u);
done50:;
    if (!load<U8>(frame, 532)) goto done51;
    arg2 = load<U32>(frame, 524);
    if (!arg2) goto done51;
    arg3 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (arg3 - 1u));
    if (arg3 != 1u) goto done51;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done51:;
    if (!(U32(load<U8>(frame, 500)) & 1u)) goto done52;
    arg2 = load<U32>(frame, 492);
    if (!arg2) goto done52;
    freeblock(arg2);
done52:;
    if (!(U32(load<U8>(frame, 424)) & 1u)) goto done53;
    arg2 = load<U32>(frame, 416);
    if (!arg2) goto done53;
    freeblock(arg2);
done53:;
    if (!(U32(load<U8>(frame, 380)) & 1u)) goto done54;
    arg2 = load<U32>(frame, 372);
    if (!arg2) goto done54;
    freeblock(arg2);
done54:;
    store<U32>(arg1, 0, value5);
    store<U64>(arg1, 4, 0ull);
    store<U8>(arg1, 48, 1u);
    store<U8>(arg1, 44, 5u);
    store<U8>(arg1, 40, 0u);
    store<U64>(arg1, 12, 0ull);
    store<U8>(arg1, 20, 0u);
    goto done2;
done8:;
    if (comparebytes(arg2, 396597u, 6u)) goto done4;
    value5 = load<U32>(value4, 0);
    arg2 = load<U32>(value4, 40);
    word0 = arg2;
    value6 = load<U32>(value4, 36);
    value7 = value6 + 1u;
    if (word0 >= value7) {
        arg2 = load<U32>(value4, 44);
        goto done55;
    }
    arg2 = arg2 ? (arg2 << 1) : 16u;
    do {
        arg3 = arg2;
        arg2 = arg3 << 1;
    } while (arg3 < value7);
    value8 = load<U32>(value4, 44);
    arg2 = allocblock((arg3 << 2));
    copydest4 = copymemory(arg2, value8, (value6 << 2));
    freeblock(value8);
    store<U32>(value4, 44, copydest4);
    store<U32>(value4, 40, arg3);
done55:;
    store<U32>((arg2 + (value6 << 2)), 0u, value5);
    store<U32>(value4, 36, value7);
    store<U64>((frame + 64u), 0u, 0ull);
    store<U16>(frame, 521, 0u);
    store<U64>(frame, 496, 137438953472ull);
    store<U32>(frame, 492, (frame + 428u));
    store<U64>(frame, 420, 274877906944ull);
    store<U32>(frame, 416, (frame + 384u));
    store<U32>(frame, 372, (frame + 116u));
    store<U64>(frame, 72, 4575657221408423936ull);
    store<U64>(frame, 376, 274877906944ull);
    store<U8>(frame, 520, 0u);
    store<U16>(frame, 504, 0u);
    store<U64>(frame, 512, 18446744069414584320ull);
    store<U64>(frame, 56, 0ull);
    store<U64>(frame, 108, 4575657222490554368ull);
    store<U8>(frame, 104, 0u);
    store<U64>(frame, 96, 1065353216ull);
    store<U8>(frame, 92, 0u);
    store<U8>(frame, 84, 0u);
    store<U8>(frame, 80, 1u);
    store<U16>(frame, 949, 0u);
    store<U64>(frame, 924, 137438953472ull);
    store<U32>(frame, 920, (frame + 856u));
    store<U64>(frame, 848, 274877906944ull);
    store<U32>(frame, 844, (frame + 812u));
    store<U32>(frame, 800, (frame + 544u));
    store<U8>(frame, 540, 0u);
    store<U8>(frame, 536, 0u);
    store<U8>(frame, 532, 0u);
    store<U8>(frame, 524, 0u);
    store<U32>(frame, 508, 4u);
    store<U64>(frame, 804, 274877906944ull);
    store<U16>(frame, 932, 0u);
    store<U64>(frame, 940, 18446744069414584320ull);
    store<U8>(frame, 948, 0u);
    store<U32>(frame, 936, 4u);
    store<U8>(frame, 968, 0u);
    store<U8>(frame, 964, 0u);
    store<U8>(frame, 960, 0u);
    store<U8>(frame, 952, 0u);
    store<U8>(frame, 972, 0u);
    indirect583(value4, (frame + 56u));
    if (!load<U8>(frame, 968)) goto done58;
    arg2 = load<U32>(frame, 964);
    if (arg2 == 4294967295u) goto done58;
    releasepathid(arg2);
    store<U32>(frame, 964, 4294967295u);
done58:;
    if (!load<U8>(frame, 960)) goto done59;
    arg2 = load<U32>(frame, 952);
    if (!arg2) goto done59;
    arg3 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (arg3 - 1u));
    if (arg3 != 1u) goto done59;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done59:;
    if (!(U32(load<U8>(frame, 928)) & 1u)) goto done60;
    arg2 = load<U32>(frame, 920);
    if (!arg2) goto done60;
    freeblock(arg2);
done60:;
    if (!(U32(load<U8>(frame, 852)) & 1u)) goto done61;
    arg2 = load<U32>(frame, 844);
    if (!arg2) goto done61;
    freeblock(arg2);
done61:;
    if (!(U32(load<U8>(frame, 808)) & 1u)) goto done62;
    arg2 = load<U32>(frame, 800);
    if (!arg2) goto done62;
    freeblock(arg2);
done62:;
    if (!load<U8>(frame, 540)) goto done63;
    arg2 = load<U32>(frame, 536);
    if (arg2 == 4294967295u) goto done63;
    releasepathid(arg2);
    store<U32>(frame, 536, 4294967295u);
done63:;
    if (!load<U8>(frame, 532)) goto done64;
    arg2 = load<U32>(frame, 524);
    if (!arg2) goto done64;
    arg3 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (arg3 - 1u));
    if (arg3 != 1u) goto done64;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done64:;
    if (!(U32(load<U8>(frame, 500)) & 1u)) goto done65;
    arg2 = load<U32>(frame, 492);
    if (!arg2) goto done65;
    freeblock(arg2);
done65:;
    if (!(U32(load<U8>(frame, 424)) & 1u)) goto done66;
    arg2 = load<U32>(frame, 416);
    if (!arg2) goto done66;
    freeblock(arg2);
done66:;
    if (!(U32(load<U8>(frame, 380)) & 1u)) goto done67;
    arg2 = load<U32>(frame, 372);
    if (!arg2) goto done67;
    freeblock(arg2);
done67:;
    store<U32>(arg1, 0, value5);
    store<U64>(arg1, 4, 0ull);
    store<U8>(arg1, 48, 1u);
    store<U8>(arg1, 44, 6u);
    store<U8>(arg1, 36, 0u);
    store<U64>(arg1, 9, 0ull);
    goto done2;
done7:;
    if (comparebytes(arg2, 394519u, 7u)) goto done4;
    value5 = load<U32>(value4, 0);
    arg2 = load<U32>(value4, 40);
    word0 = arg2;
    value6 = load<U32>(value4, 36);
    value7 = value6 + 1u;
    if (word0 >= value7) {
        arg2 = load<U32>(value4, 44);
        goto done68;
    }
    arg2 = arg2 ? (arg2 << 1) : 16u;
    do {
        arg3 = arg2;
        arg2 = arg3 << 1;
    } while (arg3 < value7);
    value8 = load<U32>(value4, 44);
    arg2 = allocblock((arg3 << 2));
    copydest5 = copymemory(arg2, value8, (value6 << 2));
    freeblock(value8);
    store<U32>(value4, 44, copydest5);
    store<U32>(value4, 40, arg3);
done68:;
    store<U32>((arg2 + (value6 << 2)), 0u, value5);
    store<U32>(value4, 36, value7);
    store<U64>((frame + 64u), 0u, 0ull);
    store<U16>(frame, 521, 0u);
    store<U64>(frame, 496, 137438953472ull);
    store<U32>(frame, 492, (frame + 428u));
    store<U64>(frame, 420, 274877906944ull);
    store<U32>(frame, 416, (frame + 384u));
    store<U32>(frame, 372, (frame + 116u));
    store<U64>(frame, 72, 4575657221408423936ull);
    store<U64>(frame, 376, 274877906944ull);
    store<U8>(frame, 520, 0u);
    store<U16>(frame, 504, 0u);
    store<U64>(frame, 512, 18446744069414584320ull);
    store<U64>(frame, 56, 0ull);
    store<U64>(frame, 108, 4575657222490554368ull);
    store<U8>(frame, 104, 0u);
    store<U64>(frame, 96, 1065353216ull);
    store<U8>(frame, 92, 0u);
    store<U8>(frame, 84, 0u);
    store<U8>(frame, 80, 1u);
    store<U16>(frame, 949, 0u);
    store<U64>(frame, 924, 137438953472ull);
    store<U32>(frame, 920, (frame + 856u));
    store<U64>(frame, 848, 274877906944ull);
    store<U32>(frame, 844, (frame + 812u));
    store<U32>(frame, 800, (frame + 544u));
    store<U8>(frame, 540, 0u);
    store<U8>(frame, 536, 0u);
    store<U8>(frame, 532, 0u);
    store<U8>(frame, 524, 0u);
    store<U32>(frame, 508, 4u);
    store<U64>(frame, 804, 274877906944ull);
    store<U16>(frame, 932, 0u);
    store<U64>(frame, 940, 18446744069414584320ull);
    store<U8>(frame, 948, 0u);
    store<U32>(frame, 936, 4u);
    store<U8>(frame, 968, 0u);
    store<U8>(frame, 964, 0u);
    store<U8>(frame, 960, 0u);
    store<U8>(frame, 952, 0u);
    store<U8>(frame, 972, 0u);
    indirect583(value4, (frame + 56u));
    if (!load<U8>(frame, 968)) goto done71;
    arg2 = load<U32>(frame, 964);
    if (arg2 == 4294967295u) goto done71;
    releasepathid(arg2);
    store<U32>(frame, 964, 4294967295u);
done71:;
    if (!load<U8>(frame, 960)) goto done72;
    arg2 = load<U32>(frame, 952);
    if (!arg2) goto done72;
    arg3 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (arg3 - 1u));
    if (arg3 != 1u) goto done72;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done72:;
    if (!(U32(load<U8>(frame, 928)) & 1u)) goto done73;
    arg2 = load<U32>(frame, 920);
    if (!arg2) goto done73;
    freeblock(arg2);
done73:;
    if (!(U32(load<U8>(frame, 852)) & 1u)) goto done74;
    arg2 = load<U32>(frame, 844);
    if (!arg2) goto done74;
    freeblock(arg2);
done74:;
    if (!(U32(load<U8>(frame, 808)) & 1u)) goto done75;
    arg2 = load<U32>(frame, 800);
    if (!arg2) goto done75;
    freeblock(arg2);
done75:;
    if (!load<U8>(frame, 540)) goto done76;
    arg2 = load<U32>(frame, 536);
    if (arg2 == 4294967295u) goto done76;
    releasepathid(arg2);
    store<U32>(frame, 536, 4294967295u);
done76:;
    if (!load<U8>(frame, 532)) goto done77;
    arg2 = load<U32>(frame, 524);
    if (!arg2) goto done77;
    arg3 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (arg3 - 1u));
    if (arg3 != 1u) goto done77;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done77:;
    if (!(U32(load<U8>(frame, 500)) & 1u)) goto done78;
    arg2 = load<U32>(frame, 492);
    if (!arg2) goto done78;
    freeblock(arg2);
done78:;
    if (!(U32(load<U8>(frame, 424)) & 1u)) goto done79;
    arg2 = load<U32>(frame, 416);
    if (!arg2) goto done79;
    freeblock(arg2);
done79:;
    if (!(U32(load<U8>(frame, 380)) & 1u)) goto done80;
    arg2 = load<U32>(frame, 372);
    if (!arg2) goto done80;
    freeblock(arg2);
done80:;
    store<U32>(arg1, 0, value5);
    store<U64>(arg1, 4, 0ull);
    store<U8>(arg1, 48, 1u);
    store<U8>(arg1, 44, 7u);
    store<U8>(arg1, 40, 0u);
    store<U64>(arg1, 12, 0ull);
    store<U8>(arg1, 20, 0u);
    goto done2;
done6:;
    if (comparebytes(arg2, 395181u, 4u)) goto done4;
    store<U64>(frame, 20, 0ull);
    store<U8>(frame, 48, 0u);
    store<U64>(frame, 12, 0ull);
    store<U32>(frame, 8, load<U32>(value4, 0));
    arg2 = load<U32>(value4, 40);
    word0 = arg2;
    value5 = load<U32>(value4, 36);
    value6 = value5 + 1u;
    if (word0 >= value6) {
        arg2 = load<U32>(value4, 44);
        goto done81;
    }
    arg2 = arg2 ? (arg2 << 1) : 16u;
    do {
        arg3 = arg2;
        arg2 = arg3 << 1;
    } while (arg3 < value6);
    value7 = load<U32>(value4, 44);
    arg2 = allocblock((arg3 << 2));
    copydest6 = copymemory(arg2, value7, (value5 << 2));
    freeblock(value7);
    store<U32>(value4, 44, copydest6);
    store<U32>(value4, 40, arg3);
done81:;
    store<U32>((arg2 + (value5 << 2)), 0u, load<U32>(frame, 8));
    store<U32>(value4, 36, value6);
    store<U64>((frame + 64u), 0u, 0ull);
    store<U16>(frame, 521, 0u);
    store<U64>(frame, 496, 137438953472ull);
    store<U32>(frame, 492, (frame + 428u));
    store<U64>(frame, 420, 274877906944ull);
    store<U32>(frame, 416, (frame + 384u));
    store<U32>(frame, 372, (frame + 116u));
    store<U64>(frame, 72, 4575657221408423936ull);
    store<U64>(frame, 376, 274877906944ull);
    store<U8>(frame, 520, 0u);
    store<U16>(frame, 504, 0u);
    store<U64>(frame, 512, 18446744069414584320ull);
    store<U64>(frame, 56, 0ull);
    store<U64>(frame, 108, 4575657222490554368ull);
    store<U8>(frame, 104, 0u);
    store<U64>(frame, 96, 1065353216ull);
    store<U8>(frame, 92, 0u);
    store<U8>(frame, 84, 0u);
    store<U8>(frame, 80, 1u);
    store<U16>(frame, 949, 0u);
    store<U64>(frame, 924, 137438953472ull);
    store<U32>(frame, 920, (frame + 856u));
    store<U64>(frame, 848, 274877906944ull);
    store<U32>(frame, 844, (frame + 812u));
    store<U32>(frame, 800, (frame + 544u));
    store<U8>(frame, 540, 0u);
    store<U8>(frame, 536, 0u);
    store<U8>(frame, 532, 0u);
    arg2 = frame + 524u;
    store<U8>(arg2, 0, 0u);
    store<U32>(frame, 508, 4u);
    store<U64>(frame, 804, 274877906944ull);
    store<U16>(frame, 932, 0u);
    store<U64>(frame, 940, 18446744069414584320ull);
    store<U8>(frame, 948, 0u);
    store<U32>(frame, 936, 4u);
    store<U8>(frame, 968, 0u);
    store<U8>(frame, 964, 0u);
    store<U8>(frame, 960, 0u);
    arg3 = frame + 952u;
    store<U8>(arg3, 0, 0u);
    store<U8>(frame, 972, 0u);
    indirect583(value4, (frame + 56u));
    if (!load<U8>(frame, 968)) goto done84;
    value4 = load<U32>(frame, 964);
    if (value4 == 4294967295u) goto done84;
    releasepathid(value4);
    store<U32>(frame, 964, 4294967295u);
done84:;
    if (load<U8>(frame, 960)) {
        owners555(arg3);
    }
    if (!(U32(load<U8>(frame, 928)) & 1u)) goto done86;
    arg3 = load<U32>(frame, 920);
    if (!arg3) goto done86;
    freeblock(arg3);
done86:;
    if (!(U32(load<U8>(frame, 852)) & 1u)) goto done87;
    arg3 = load<U32>(frame, 844);
    if (!arg3) goto done87;
    freeblock(arg3);
done87:;
    if (!(U32(load<U8>(frame, 808)) & 1u)) goto done88;
    arg3 = load<U32>(frame, 800);
    if (!arg3) goto done88;
    freeblock(arg3);
done88:;
    if (!load<U8>(frame, 540)) goto done89;
    arg3 = load<U32>(frame, 536);
    if (arg3 == 4294967295u) goto done89;
    releasepathid(arg3);
    store<U32>(frame, 536, 4294967295u);
done89:;
    if (load<U8>(frame, 532)) {
        owners555(arg2);
    }
    if (!(U32(load<U8>(frame, 500)) & 1u)) goto done91;
    arg2 = load<U32>(frame, 492);
    if (!arg2) goto done91;
    freeblock(arg2);
done91:;
    if (!(U32(load<U8>(frame, 424)) & 1u)) goto done92;
    arg2 = load<U32>(frame, 416);
    if (!arg2) goto done92;
    freeblock(arg2);
done92:;
    if (!(U32(load<U8>(frame, 380)) & 1u)) goto done93;
    arg2 = load<U32>(frame, 372);
    if (!arg2) goto done93;
    freeblock(arg2);
done93:;
    arg2 = load<U8>(frame, 48);
    if (!arg2) goto done94;
    if (arg2 == 255u) goto done94;
    word0 = frame + 56u;
    word1 = frame + 28u;
    word2 = load<U32>(((arg2 << 2) + 4554180u), 0u);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
done94:;
    store<U64>(arg1, 0, load<U64>(frame, 8));
    store<U32>(arg1, 16, load<U32>(frame, 24));
    store<U64>(arg1, 8, load<U64>(frame, 16));
    store<U8>(arg1, 48, 1u);
    store<U8>(arg1, 44, 8u);
    store<U8>(arg1, 40, 0u);
    store<U8>(arg1, 20, 0u);
    goto done2;
done5:;
    if (U32(load<U8>(arg2, 0)) != 103u) goto done4;
    value5 = load<U32>(value4, 0);
    arg2 = load<U32>(value4, 40);
    word0 = arg2;
    value6 = load<U32>(value4, 36);
    value7 = value6 + 1u;
    if (word0 >= value7) {
        arg2 = load<U32>(value4, 44);
        goto done95;
    }
    arg2 = arg2 ? (arg2 << 1) : 16u;
    do {
        arg3 = arg2;
        arg2 = arg3 << 1;
    } while (arg3 < value7);
    value8 = load<U32>(value4, 44);
    arg2 = allocblock((arg3 << 2));
    copydest7 = copymemory(arg2, value8, (value6 << 2));
    freeblock(value8);
    store<U32>(value4, 44, copydest7);
    store<U32>(value4, 40, arg3);
done95:;
    store<U32>((arg2 + (value6 << 2)), 0u, value5);
    store<U32>(value4, 36, value7);
    arg2 = newblock(24u);
    store<U8>(arg2, 20, 0u);
    store<U64>((frame + 64u), 0u, 0ull);
    store<U64>(frame, 80, 0ull);
    store<U64>(frame, 56, 0ull);
    store<U64>(frame, 72, 1065353216ull);
    indirect1431(value4, (frame + 56u));
    freeblock(load<U32>(frame, 84));
    store<U8>(arg1, 48, 1u);
    store<U8>(arg1, 44, 4u);
    store<U32>(arg1, 16, arg2);
    store<U8>(arg1, 12, 0u);
    store<U8>(arg1, 4, 0u);
    store<U32>(arg1, 0, value5);
    goto done2;
done4:;
    store<U8>(arg1, 48, 0u);
    store<U8>(arg1, 0, 0u);
    word1 = load<U32>(arg3, 16);
    wide1 = load<U64>(word1, 0);
    store<U64>(frame, 0, U64(__builtin_rotateleft64(wide1, 32ull)));
    browserhooks436(377009u, frame);
    __builtin_trap();
done3:;
    value5 = load<U32>(value4, 0);
    arg2 = load<U32>(value4, 40);
    word0 = arg2;
    value6 = load<U32>(value4, 36);
    value7 = value6 + 1u;
    if (word0 >= value7) {
        arg2 = load<U32>(value4, 44);
        goto done98;
    }
    arg2 = arg2 ? (arg2 << 1) : 16u;
    do {
        arg3 = arg2;
        arg2 = arg3 << 1;
    } while (arg3 < value7);
    value8 = load<U32>(value4, 44);
    arg2 = allocblock((arg3 << 2));
    copydest8 = copymemory(arg2, value8, (value6 << 2));
    freeblock(value8);
    store<U32>(value4, 44, copydest8);
    store<U32>(value4, 40, arg3);
done98:;
    store<U32>((arg2 + (value6 << 2)), 0u, value5);
    store<U32>(value4, 36, value7);
    store<U64>((frame + 64u), 0u, 0ull);
    store<U16>(frame, 521, 0u);
    store<U64>(frame, 496, 137438953472ull);
    store<U32>(frame, 492, (frame + 428u));
    store<U64>(frame, 420, 274877906944ull);
    store<U32>(frame, 416, (frame + 384u));
    store<U32>(frame, 372, (frame + 116u));
    store<U64>(frame, 72, 4575657221408423936ull);
    store<U64>(frame, 376, 274877906944ull);
    store<U8>(frame, 520, 0u);
    store<U16>(frame, 504, 0u);
    store<U64>(frame, 512, 18446744069414584320ull);
    store<U64>(frame, 56, 0ull);
    store<U64>(frame, 108, 4575657222490554368ull);
    store<U8>(frame, 104, 0u);
    store<U64>(frame, 96, 1065353216ull);
    store<U8>(frame, 92, 0u);
    store<U8>(frame, 84, 0u);
    store<U8>(frame, 80, 1u);
    store<U16>(frame, 949, 0u);
    store<U64>(frame, 924, 137438953472ull);
    store<U32>(frame, 920, (frame + 856u));
    store<U64>(frame, 848, 274877906944ull);
    store<U32>(frame, 844, (frame + 812u));
    store<U32>(frame, 800, (frame + 544u));
    store<U8>(frame, 540, 0u);
    store<U8>(frame, 536, 0u);
    store<U8>(frame, 532, 0u);
    store<U8>(frame, 524, 0u);
    store<U32>(frame, 508, 4u);
    store<U64>(frame, 804, 274877906944ull);
    store<U16>(frame, 932, 0u);
    store<U64>(frame, 940, 18446744069414584320ull);
    store<U8>(frame, 948, 0u);
    store<U32>(frame, 936, 4u);
    store<U8>(frame, 968, 0u);
    store<U8>(frame, 964, 0u);
    store<U8>(frame, 960, 0u);
    store<U8>(frame, 952, 0u);
    store<U8>(frame, 972, 0u);
    indirect583(value4, (frame + 56u));
    if (!load<U8>(frame, 968)) goto done101;
    arg2 = load<U32>(frame, 964);
    if (arg2 == 4294967295u) goto done101;
    releasepathid(arg2);
    store<U32>(frame, 964, 4294967295u);
done101:;
    if (!load<U8>(frame, 960)) goto done102;
    arg2 = load<U32>(frame, 952);
    if (!arg2) goto done102;
    arg3 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (arg3 - 1u));
    if (arg3 != 1u) goto done102;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done102:;
    if (!(U32(load<U8>(frame, 928)) & 1u)) goto done103;
    arg2 = load<U32>(frame, 920);
    if (!arg2) goto done103;
    freeblock(arg2);
done103:;
    if (!(U32(load<U8>(frame, 852)) & 1u)) goto done104;
    arg2 = load<U32>(frame, 844);
    if (!arg2) goto done104;
    freeblock(arg2);
done104:;
    if (!(U32(load<U8>(frame, 808)) & 1u)) goto done105;
    arg2 = load<U32>(frame, 800);
    if (!arg2) goto done105;
    freeblock(arg2);
done105:;
    if (!load<U8>(frame, 540)) goto done106;
    arg2 = load<U32>(frame, 536);
    if (arg2 == 4294967295u) goto done106;
    releasepathid(arg2);
    store<U32>(frame, 536, 4294967295u);
done106:;
    if (!load<U8>(frame, 532)) goto done107;
    arg2 = load<U32>(frame, 524);
    if (!arg2) goto done107;
    arg3 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (arg3 - 1u));
    if (arg3 != 1u) goto done107;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done107:;
    if (!(U32(load<U8>(frame, 500)) & 1u)) goto done108;
    arg2 = load<U32>(frame, 492);
    if (!arg2) goto done108;
    freeblock(arg2);
done108:;
    if (!(U32(load<U8>(frame, 424)) & 1u)) goto done109;
    arg2 = load<U32>(frame, 416);
    if (!arg2) goto done109;
    freeblock(arg2);
done109:;
    if (!(U32(load<U8>(frame, 380)) & 1u)) goto done110;
    arg2 = load<U32>(frame, 372);
    if (!arg2) goto done110;
    freeblock(arg2);
done110:;
    store<U8>(arg1, 48, 1u);
    store<U8>(arg1, 44, 9u);
    store<U8>(arg1, 4, 0u);
    store<U32>(arg1, 0, value5);
    store<U8>(arg1, 24, 0u);
done2:;
    clientmem::popframe(frame, 976);
}

// 原函式 3656
U32 indirect3656(U32 input) {
    U32 value1 = 0, word0, word1;
    store<U32>(input, 0, 4552996u);
    value1 = load<U32>(input, 4);
    if (value1) {
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    return input;
}

// 原函式 3659
U32 indirect3659(U32 input) {
    U32 value1 = 0, word0, word1;
    store<U32>(input, 0, 4553380u);
    value1 = load<U32>(input, 8);
    if (value1) {
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(input, 0, 4552996u);
    value1 = load<U32>(input, 4);
    if (value1) {
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    return input;
}

// 原函式 3663
void indirect3663(U32 input) {
    U32 value1 = 0, word0, word1;
    input = load<U32>(5989532u, 0);
    if (!input) goto done2;
    value1 = load<U32>(input, 4);
    store<U32>(input, 4, (value1 - 1u));
    if (value1) goto done2;
    word0 = input;
    word1 = load<U32>(input, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(input);
done2:;
    input = load<U32>(5989500u, 0);
    value1 = load<U32>(input, 4) - 1u;
    store<U32>(input, 4, value1);
    if (value1 == 4294967295u) {
        word0 = input;
        word1 = load<U32>(input, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
}

// 原函式 3674
void indirect3674(U32 arg1, U32 arg2) {
    U32 scratch2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 copydest;
    U32 worldactive3;
    U32 worldbase2;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, scratch19 = 0;
    U32 value20 = 0, value21 = 0, value22 = 0, value23 = 0, value25 = 0;
    U32 allocatedblock;
    U32 value26 = 0, value27 = 0, value28 = 0, value29 = 0, value30 = 0, word0;
    U32 word1, word2, word3, word6;
    U32 worldactive2;
    U32 worldactive4;
    F32 value31 = 0, value32 = 0, value33 = 0, value34 = 0, value35 = 0, value36 = 0;
    F32 value37 = 0, value38 = 0, value39 = 0, value40 = 0, value41 = 0, value42 = 0;
    F32 maximum2;
    F32 value43 = 0, value44 = 0, value45 = 0, value46 = 0, value47 = 0, value48 = 0;
    F32 value49 = 0, value50 = 0, value51 = 0, value52 = 0, value53 = 0, real0;
    F32 maximum;
    F32 real1, real2, real3, real4, real5, real6;
    F64 value54 = 0, decimal0, decimal1, decimal2;
    F64 time_ms;
    F64 time_ms2;
    F64 time_ms3;
    F64 time_ms4;
    frame = clientmem::pushframe(720);
    buffers2012((frame + 272u), (arg1 + 8u), arg2);
    value42 = load<F32>((arg1 + 1424u), 0u);
    value8 = load<U32>(arg2, 24);
    store<U64>(frame, 40, load<U64>(value8, 16));
    store<U64>(frame, 32, load<U64>(value8, 8));
    store<U64>(frame, 24, load<U64>(value8, 0));
    value32 = load<F32>((arg1 + 1468u), 0u);
    value34 = load<F32>(arg2, 28);
    real0 = value34;
    scratch2 = load<U32>((arg1 + 1420u), 0u);
    switch ((scratch2 - 1u)) {
        case 0: goto done5;
        case 1: goto done4;
        default: goto done6;
    }
done6:;
    value33 = load<F32>(arg1, 1464);
    real1 = 0.0f;
    goto done3;
done5:;
    value33 = load<F32>(arg1, 1464);
    real1 = (value42 * 0.5f) - (value33 * 0.5f);
    goto done3;
done4:;
    value33 = load<F32>(arg1, 1464);
    real1 = value42 - value33;
done3:;
    value31 = real1;
    value36 = real1 + load<F32>(arg2, 44);
    real1 = value36;
    value35 = load<F32>(arg1, 1448);
    real3 = value35;
    if (real0 > (real1 + (U32(value33 < value35) ? value33 : real3))) goto done2;
    if ((value34 + load<F32>(arg2, 36)) < value36) goto done2;
    value34 = load<F32>(arg2, 32);
    real0 = value34;
    value33 = load<F32>(arg2, 48) + 0.0f;
    real1 = value33;
    value36 = load<F32>((arg1 + 1452u), 0u);
    real3 = value36;
    if (real0 > (real1 + (U32(value32 < value36) ? value32 : real3))) goto done2;
    if ((value34 + load<F32>(arg2, 40)) < value33) goto done2;
    store<U8>(value8, 48, 1u);
    value33 = load<F32>(value8, 16);
    value32 = load<F32>(value8, 0);
    value36 = load<F32>(value8, 8);
    value35 = value36 * 0.0f;
    store<F32>(value8, 16, (value33 + ((value32 * value31) + value35)));
    value38 = load<F32>(value8, 20);
    value37 = value38 * 0.0f;
    value34 = load<F32>(value8, 4);
    value39 = load<F32>(value8, 12);
    store<F32>(value8, 12, (value37 + ((value34 * 0.0f) + value39)));
    value33 = value33 * 0.0f;
    store<F32>(value8, 8, (value33 + (value36 + (value32 * 0.0f))));
    store<F32>(value8, 0, (value33 + (value32 + value35)));
    value32 = value39 * 0.0f;
    store<F32>(value8, 20, (value38 + ((value34 * value31) + value32)));
    store<F32>(value8, 4, (value37 + (value34 + value32)));
    scratch2 = load<U32>(arg2, 24);
    store<U8>(scratch2, 48, 1u);
    value35 = load<F32>(scratch2, 16);
    value32 = load<F32>(scratch2, 8);
    value34 = load<F32>(scratch2, 0);
    store<F32>(scratch2, 16, (value35 + ((value32 * -0.0f) - (value34 * value31))));
    value38 = load<F32>(scratch2, 20);
    value37 = value38 * 0.0f;
    value33 = load<F32>(scratch2, 4);
    value36 = load<F32>(scratch2, 12);
    store<F32>(scratch2, 12, (value37 + ((value33 * 0.0f) + value36)));
    value35 = value35 * 0.0f;
    store<F32>(scratch2, 8, (value35 + (value32 + (value34 * 0.0f))));
    store<F32>(scratch2, 0, (value35 + (value34 + (value32 * 0.0f))));
    store<F32>(scratch2, 20, (value38 + ((value36 * -0.0f) - (value33 * value31))));
    store<F32>(scratch2, 4, (value37 + (value33 + (value36 * 0.0f))));
    scratch2 = load<U32>(arg1, 1420);
    value32 = load<F32>(arg1, 1468);
done2:;
    value4 = arg1 + 1488u;
    value38 = value32 + 0.0f;
    switch ((scratch2 - 1u)) {
        case 0: goto done9;
        case 1: goto done8;
        default: goto done10;
    }
done10:;
    value33 = load<F32>(arg1, 1504);
    real0 = 0.0f;
    goto done7;
done9:;
    value33 = load<F32>(arg1, 1504);
    real0 = (value42 * 0.5f) - (value33 * 0.5f);
    goto done7;
done8:;
    value33 = load<F32>(arg1, 1504);
    real0 = value42 - value33;
done7:;
    value46 = real0;
    store<U32>(frame, 312, load<U32>(arg2, 40));
    store<U64>(frame, 304, load<U64>(arg2, 32));
    store<U64>(frame, 296, load<U64>(arg2, 24));
    store<U64>(frame, 288, load<U64>(arg2, 16));
    store<U64>(frame, 280, load<U64>(arg2, 8));
    store<U64>(frame, 272, load<U64>(arg2, 0));
    value36 = load<F32>(arg2, 44);
    value35 = load<F32>(arg2, 48);
    value5 = load<U32>(arg2, 60);
    store<U64>(frame, 280, load<U64>(value4, 8));
    store<U64>(frame, 272, load<U64>(value4, 0));
    value31 = load<F32>((arg1 + 1492u), 0u);
    value32 = load<F32>((arg1 + 1508u), 0u);
    value34 = load<F32>(arg1, 1488);
    store<U32>(frame, 200, load<U32>(frame, 312));
    store<U64>(frame, 192, load<U64>(frame, 304));
    store<U64>(frame, 184, load<U64>(frame, 296));
    store<U64>(frame, 176, load<U64>(frame, 288));
    store<U64>(frame, 168, load<U64>(frame, 280));
    store<U32>(frame, 220, value5);
    value35 = value38 + value35;
    store<F32>(frame, 208, value35);
    value37 = value46 + value36;
    store<F32>(frame, 204, value37);
    store<U64>(frame, 160, load<U64>(frame, 272));
    value31 = U32(value31 > value32) ? value32 : value31;
    store<F32>(frame, 216, value31);
    value34 = U32(value33 < value34) ? value33 : value34;
    store<F32>(frame, 212, value34);
    value39 = load<F32>(frame, 188);
    if (value39 > (value37 + value34)) goto done11;
    value45 = value39 + load<F32>(frame, 196);
    if (value45 < value37) goto done11;
    value40 = load<F32>(frame, 192);
    real0 = value40;
    if (real0 > (value35 + value31)) goto done11;
    value44 = value40 + load<F32>(frame, 200);
    if (value44 < value35) goto done11;
    scratch2 = load<U32>(arg2, 24);
    store<U8>(scratch2, 48, 1u);
    value41 = load<F32>(scratch2, 16);
    value31 = load<F32>(scratch2, 0);
    value34 = load<F32>(scratch2, 8);
    store<F32>(scratch2, 16, (value41 + ((value31 * value46) + (value38 * value34))));
    value32 = 0.0f;
    value43 = load<F32>(scratch2, 20);
    value47 = value43 * 0.0f;
    value33 = load<F32>(scratch2, 4);
    value36 = load<F32>(scratch2, 12);
    store<F32>(scratch2, 12, (value47 + ((value33 * 0.0f) + value36)));
    value41 = value41 * 0.0f;
    store<F32>(scratch2, 8, (value41 + (value34 + (value31 * 0.0f))));
    store<F32>(scratch2, 0, (value41 + (value31 + (value34 * 0.0f))));
    store<F32>(scratch2, 20, (value43 + ((value33 * value46) + (value38 * value36))));
    store<F32>(scratch2, 4, (value47 + (value33 + (value36 * 0.0f))));
    recordwriters2011((frame + 272u), (arg1 + 16u), (frame + 160u));
    value4 = load<U32>(frame, 184);
    store<U64>((frame + 64u), 0u, load<U64>(value4, 16));
    store<U64>(frame, 56, load<U64>(value4, 8));
    store<U64>(frame, 48, load<U64>(value4, 0));
    value36 = load<F32>(arg1, 780);
    scratch2 = load<U32>(arg1, 772);
    switch ((scratch2 - 1u)) {
        case 0: goto done14;
        case 1: goto done13;
        default: goto done15;
    }
done15:;
    value34 = load<F32>(arg1, 820);
    goto done12;
done14:;
    value34 = load<F32>(arg1, 820);
    value32 = (value36 * 0.5f) - (value34 * 0.5f);
    goto done12;
done13:;
    value34 = load<F32>(arg1, 820);
    value32 = value36 - value34;
done12:;
    value33 = value37 + 0.0f;
    real1 = value33;
    value31 = load<F32>(arg1, 816);
    real2 = value31;
    value41 = load<F32>(arg1, 800);
    real3 = value41;
    if (value39 > (real1 + (U32(value31 < value41) ? real2 : real3))) goto done16;
    if (value33 > value45) goto done16;
    value33 = value32 + value35;
    real1 = value33;
    value41 = load<F32>(arg1, 804);
    real3 = value41;
    if (value40 > (real1 + (U32(value34 < value41) ? value34 : real3))) goto done16;
    if (value33 > value44) goto done16;
    store<U8>(value4, 48, 1u);
    value34 = load<F32>(value4, 16);
    value33 = load<F32>(value4, 0);
    value41 = value33 * 0.0f;
    value31 = load<F32>(value4, 8);
    value43 = value34 + (value41 + (value32 * value31));
    value47 = value34 * 0.0f;
    value34 = value47 + (value33 + (value31 * 0.0f));
    value31 = value47 + (value41 + value31);
    store<F32>(value4, 16, (value43 + ((value34 * -0.0f) - (value31 * value32))));
    value43 = value43 * 0.0f;
    store<F32>(value4, 8, (value43 + ((value34 * 0.0f) + value31)));
    value41 = load<F32>(value4, 20);
    value47 = load<F32>(value4, 4);
    value48 = value47 * 0.0f;
    value33 = load<F32>(value4, 12);
    value50 = value41 + (value48 + (value32 * value33));
    value49 = value50 * 0.0f;
    value51 = value41 * 0.0f;
    value41 = value51 + (value47 + (value33 * 0.0f));
    value33 = value51 + (value48 + value33);
    store<F32>(value4, 4, (value49 + (value41 + (value33 * 0.0f))));
    store<F32>(value4, 0, (value43 + (value34 + (value31 * 0.0f))));
    store<F32>(value4, 20, (value50 + ((value41 * -0.0f) - (value33 * value32))));
    store<F32>(value4, 12, (value49 + ((value41 * 0.0f) + value33)));
    scratch2 = load<U32>(arg1, 772);
    value31 = load<F32>(arg1, 816);
done16:;
    value31 = value31 + 0.0f;
    switch ((scratch2 - 1u)) {
        case 0: goto done19;
        case 1: goto done18;
        default: goto done20;
    }
done20:;
    value34 = load<F32>(arg1, 860);
    real0 = 0.0f;
    goto done17;
done19:;
    value34 = load<F32>(arg1, 860);
    real0 = (value36 * 0.5f) - (value34 * 0.5f);
    goto done17;
done18:;
    value34 = load<F32>(arg1, 860);
    real0 = value36 - value34;
done17:;
    value32 = real0;
    value37 = value31 + value37;
    real1 = value37;
    value33 = load<F32>(arg1, 856);
    real2 = value33;
    value41 = load<F32>(arg1, 840);
    real3 = value41;
    if (value39 > (real1 + (U32(value33 < value41) ? real2 : real3))) goto done21;
    if (value37 > value45) goto done21;
    value35 = value32 + value35;
    real1 = value35;
    value37 = load<F32>(arg1, 844);
    real3 = value37;
    if (value40 > (real1 + (U32(value34 < value37) ? value34 : real3))) goto done21;
    if (value35 > value44) goto done21;
    store<U8>(value4, 48, 1u);
    value39 = load<F32>(value4, 20);
    value40 = value39 * 0.0f;
    value34 = load<F32>(value4, 4);
    value33 = load<F32>(value4, 12);
    store<F32>(value4, 12, (value40 + ((value34 * 0.0f) + value33)));
    value45 = load<F32>(value4, 16);
    value44 = value45 * 0.0f;
    value35 = load<F32>(value4, 0);
    value37 = load<F32>(value4, 8);
    store<F32>(value4, 8, (value44 + ((value35 * 0.0f) + value37)));
    store<F32>(value4, 20, (value39 + ((value34 * value31) + (value32 * value33))));
    store<F32>(value4, 16, (value45 + ((value35 * value31) + (value32 * value37))));
    store<F32>(value4, 4, (value40 + (value34 + (value33 * 0.0f))));
    store<F32>(value4, 0, (value44 + (value35 + (value37 * 0.0f))));
    scratch2 = arg1 + 20u;
    localization2010(scratch2);
    store<U64>(frame, 288, load<U64>(value4, 16));
    store<U64>(frame, 280, load<U64>(value4, 8));
    store<U64>(frame, 272, load<U64>(value4, 0));
    store<U8>(value4, 48, 1u);
    value34 = load<F32>(value4, 16);
    value33 = value34 * 0.0f;
    value35 = load<F32>(value4, 0);
    value37 = load<F32>(value4, 8);
    value39 = value37 * 0.0f;
    store<F32>(value4, 0, (value33 + (value35 + value39)));
    real1 = value33;
    value33 = value35 * 0.0f;
    store<F32>(value4, 8, (real1 + (value37 + value33)));
    store<F32>(value4, 16, (value34 + (value33 + value39)));
    value34 = load<F32>(value4, 20);
    value33 = value34 * 0.0f;
    value35 = load<F32>(value4, 4);
    value37 = load<F32>(value4, 12);
    value39 = value37 * 0.0f;
    store<F32>(value4, 4, (value33 + (value35 + value39)));
    real1 = value33;
    value33 = value35 * 0.0f;
    store<F32>(value4, 12, (real1 + (value37 + value33)));
    store<F32>(value4, 20, (value34 + (value33 + value39)));
    paths401(scratch2, value4);
    store<U64>(value4, 16, load<U64>(frame, 288));
    store<U64>(value4, 8, load<U64>(frame, 280));
    store<U64>(value4, 0, load<U64>(frame, 272));
    store<U8>(value4, 48, 1u);
    value39 = load<F32>(value4, 20);
    value34 = load<F32>(value4, 4);
    value37 = -value31;
    value33 = load<F32>(value4, 12);
    store<F32>(value4, 20, (value39 + ((value34 * value37) - (value33 * value32))));
    value40 = load<F32>(value4, 16);
    value35 = load<F32>(value4, 0);
    real2 = value35 * value37;
    value37 = load<F32>(value4, 8);
    store<F32>(value4, 16, (value40 + (real2 - (value37 * value32))));
    value32 = value39 * 0.0f;
    store<F32>(value4, 12, (value32 + (value33 + (value34 * 0.0f))));
    value39 = value40 * 0.0f;
    store<F32>(value4, 8, (value39 + (value37 + (value35 * 0.0f))));
    store<F32>(value4, 4, (value32 + (value34 + (value33 * 0.0f))));
    store<F32>(value4, 0, (value39 + (value35 + (value37 * 0.0f))));
    scratch2 = load<U32>(arg1, 772);
    value33 = load<F32>(arg1, 856);
done21:;
    value34 = value31 + value33;
    switch ((scratch2 - 1u)) {
        case 0: goto done24;
        case 1: goto done23;
        default: goto done25;
    }
done25:;
    value32 = load<F32>(arg1, 900);
    real0 = 0.0f;
    goto done22;
done24:;
    value32 = load<F32>(arg1, 900);
    real0 = (value36 * 0.5f) - (value32 * 0.5f);
    goto done22;
done23:;
    value32 = load<F32>(arg1, 900);
    real0 = value36 - value32;
done22:;
    value33 = real0;
    value35 = load<F32>(frame, 208);
    value37 = load<F32>(frame, 192);
    value45 = value37 + load<F32>(frame, 200);
    value44 = load<F32>(frame, 188);
    value41 = value44 + load<F32>(frame, 196);
    value47 = load<F32>(frame, 204);
    value39 = value34 + value47;
    real1 = value39;
    value31 = load<F32>(arg1, 896);
    real2 = value31;
    value40 = load<F32>(arg1, 880);
    real3 = value40;
    if (value44 > (real1 + (U32(value31 < value40) ? real2 : real3))) goto done26;
    if (value39 > value41) goto done26;
    value39 = value33 + value35;
    real1 = value39;
    value40 = load<F32>(arg1, 884);
    real3 = value40;
    if (value37 > (real1 + (U32(value32 < value40) ? value32 : real3))) goto done26;
    if (value39 > value45) goto done26;
    scratch2 = load<U32>(frame, 184);
    store<U8>(scratch2, 48, 1u);
    value39 = load<F32>(scratch2, 16);
    value31 = load<F32>(scratch2, 0);
    value32 = load<F32>(scratch2, 8);
    value40 = value39 + ((value31 * value34) + (value33 * value32));
    value43 = value39 * 0.0f;
    value39 = value43 + (value31 + (value32 * 0.0f));
    value48 = -value34;
    value31 = value43 + ((value31 * 0.0f) + value32);
    store<F32>(scratch2, 16, (value40 + ((value39 * value48) - (value31 * value33))));
    value50 = value40 * 0.0f;
    store<F32>(scratch2, 8, (value50 + ((value39 * 0.0f) + value31)));
    value43 = load<F32>(scratch2, 20);
    value32 = load<F32>(scratch2, 4);
    value40 = load<F32>(scratch2, 12);
    value49 = value43 + ((value32 * value34) + (value33 * value40));
    value51 = value49 * 0.0f;
    value52 = value43 * 0.0f;
    value43 = value52 + (value32 + (value40 * 0.0f));
    value32 = value52 + ((value32 * 0.0f) + value40);
    store<F32>(scratch2, 4, (value51 + (value43 + (value32 * 0.0f))));
    store<F32>(scratch2, 0, (value50 + (value39 + (value31 * 0.0f))));
    store<F32>(scratch2, 20, (value49 + ((value43 * value48) - (value32 * value33))));
    store<F32>(scratch2, 12, (value51 + ((value43 * 0.0f) + value32)));
    scratch2 = load<U32>(arg1, 772);
    value31 = load<F32>(arg1, 896);
done26:;
    value40 = value34 + value31;
    switch ((scratch2 - 1u)) {
        case 0: goto done29;
        case 1: goto done28;
        default: goto done30;
    }
done30:;
    value31 = load<F32>(arg1, 940);
    real0 = 0.0f;
    goto done27;
done29:;
    value31 = load<F32>(arg1, 940);
    real0 = (value36 * 0.5f) - (value31 * 0.5f);
    goto done27;
done28:;
    value31 = load<F32>(arg1, 940);
    real0 = value36 - value31;
done27:;
    value39 = real0;
    value32 = value40 + value47;
    real1 = value32;
    value34 = load<F32>(arg1, 936);
    real2 = value34;
    value33 = load<F32>(arg1, 920);
    real3 = value33;
    if (value44 > (real1 + (U32(value33 > value34) ? real2 : real3))) goto done31;
    if (value32 > value41) goto done31;
    value32 = value39 + value35;
    real1 = value32;
    value34 = load<F32>(arg1, 924);
    real3 = value34;
    if (value37 > (real1 + (U32(value31 < value34) ? value31 : real3))) goto done31;
    if (value32 > value45) goto done31;
    scratch2 = load<U32>(frame, 184);
    store<U8>(scratch2, 48, 1u);
    value36 = load<F32>(scratch2, 16);
    value31 = load<F32>(scratch2, 0);
    value32 = load<F32>(scratch2, 8);
    store<F32>(scratch2, 16, (value36 + ((value31 * value40) + (value39 * value32))));
    value35 = load<F32>(scratch2, 20);
    value37 = value35 * 0.0f;
    value34 = load<F32>(scratch2, 4);
    value33 = load<F32>(scratch2, 12);
    store<F32>(scratch2, 12, (value37 + ((value34 * 0.0f) + value33)));
    value36 = value36 * 0.0f;
    store<F32>(scratch2, 8, (value36 + (value32 + (value31 * 0.0f))));
    store<F32>(scratch2, 0, (value36 + (value31 + (value32 * 0.0f))));
    store<F32>(scratch2, 20, (value35 + ((value34 * value40) + (value39 * value33))));
    store<F32>(scratch2, 4, (value37 + (value34 + (value33 * 0.0f))));
    value37 = load<F32>(arg1, 764);
    value45 = load<F32>(arg1, 760);
    if (load<U8>(5440140u, 0)) {
        if (!load<U32>(5440016u, 0)) goto done34;
    }
    if (load<U8>(5774600u, 0)) goto done33;
    if (load<U8>(5774552u, 0)) goto done33;
    if (load<U8>(5774670u, 0)) goto done33;
done34:;
    word0 = load<U32>(arg1, 528);
    if (word0 != load<U32>(5438104u, 0)) goto done32;
    if (load<U8>(arg1, 520)) goto done33;
    if (!load<U32>(arg1, 592)) goto done32;
done33:;
    value5 = 0u;
    if (!load<U8>(6303256u, 0)) goto done38;
    time_ms = clockms();
    if (!(time_ms < load<F64>(6303248u, 0))) {
        if (!load<U8>(6303256u, 0)) goto done38;
        store<U8>(6303256u, 0, 0u);
    done38:;
        if (!load<U8>(clientmem::worldactive, 0)) goto done36;
        if (!load<U32>(5440920u, 0)) goto done36;
        word0 = load<U32>(5440928u, 0);
        value6 = load<U32>(word0, 0);
        word0 = value6;
        if (!word0) goto done36;
        value5 = (U32(load<U8>(value6, 164)) & 2u) >> 1;
        goto done36;
    }
    value5 = U32(U32(load<U8>(6303240u, 0)) != 0u);
done36:;
    owners1501((value5 ^ 1u));
done32:;
    value6 = arg1 + 80u;
    value5 = 0u;
    if (!load<U8>(6303256u, 0)) goto done41;
    time_ms2 = clockms();
    if (!(time_ms2 < load<F64>(6303248u, 0))) {
        if (!load<U8>(6303256u, 0)) goto done41;
        store<U8>(6303256u, 0, 0u);
    done41:;
        if (!load<U8>(clientmem::worldactive, 0)) goto done39;
        if (!load<U32>(5440920u, 0)) goto done39;
        word0 = load<U32>(5440928u, 0);
        value10 = load<U32>(word0, 0);
        word0 = value10;
        if (!word0) goto done39;
        value5 = (U32(load<U8>(value10, 164)) & 2u) >> 1;
        goto done39;
    }
    value5 = U32(U32(load<U8>(6303240u, 0)) != 0u);
done39:;
    store<U8>(frame, 22, 41u);
    store<U8>(frame, 274, 41u);
    store<U16>(frame, 272, 53533u);
    store<U16>(frame, 20, 53533u);
    owners470(scratch2, value6, (frame + 20u), 6.0f, 6.0f, 0.0f, 0.0f, value45, value37, 1u, value5);
    value31 = load<F32>(arg1, 756);
    real0 = value31;
    value32 = value37 * 0.550000011920929f;
    real1 = value32;
    if (real0 != real1) {
        store<F32>(arg1, 756, value32);
        if (load<U8>(arg1, 716)) {
            store<U8>(arg1, 716, 0u);
        }
        if (load<U8>(arg1, 728)) {
            store<U8>(arg1, 728, 0u);
        }
        value31 = value32;
    }
    store<U64>(frame, 288, load<U64>(scratch2, 16));
    store<U64>(frame, 280, load<U64>(scratch2, 8));
    store<U64>(frame, 272, load<U64>(scratch2, 0));
    store<U8>(scratch2, 48, 1u);
    value35 = load<F32>(scratch2, 16);
    value33 = value35 * 0.0f;
    value32 = load<F32>(scratch2, 0);
    value34 = load<F32>(scratch2, 8);
    store<F32>(scratch2, 0, (value33 + (value32 + (value34 * 0.0f))));
    store<F32>(scratch2, 8, (value33 + (value34 + (value32 * 0.0f))));
    value44 = load<F32>(scratch2, 20);
    value41 = value44 * 0.0f;
    value33 = load<F32>(scratch2, 4);
    value36 = load<F32>(scratch2, 12);
    store<F32>(scratch2, 4, (value41 + (value33 + (value36 * 0.0f))));
    store<F32>(scratch2, 12, (value41 + (value36 + (value33 * 0.0f))));
    real1 = value35;
    value35 = F32((F64(value37) * 0.22));
    real2 = value32 * value35;
    value32 = value37 * 0.5f;
    value31 = F32((F64(value32) + ((F64((F32((F64(value31) * -1.4))))) * 0.5)));
    store<F32>(scratch2, 16, (real1 + (real2 + (value34 * value31))));
    store<F32>(scratch2, 20, (value44 + ((value33 * value35) + (value36 * value31))));
    paths401((arg1 + 712u), scratch2);
    store<U64>(scratch2, 16, load<U64>(frame, 288));
    store<U64>(scratch2, 8, load<U64>(frame, 280));
    store<U64>(scratch2, 0, load<U64>(frame, 272));
    store<U8>(scratch2, 48, 1u);
    savecanvas(load<U32>(scratch2, 228));
    copydest = copymemory(((frame + 272u) | 4u), scratch2, 184u);
    store<U8>(scratch2, 48, 1u);
    value31 = load<F32>(scratch2, 20);
    value34 = load<F32>(scratch2, 4);
    value36 = value45 - value32;
    value35 = load<F32>(scratch2, 12);
    value33 = value31 + ((value34 * value36) + (value32 * value35));
    store<F32>(scratch2, 20, value33);
    value43 = load<F32>(scratch2, 16);
    value44 = load<F32>(scratch2, 0);
    value41 = load<F32>(scratch2, 8);
    value32 = value43 + ((value44 * value36) + (value32 * value41));
    store<F32>(scratch2, 16, value32);
    value47 = value31 * 0.0f;
    value36 = value47 + (value35 + (value34 * 0.0f));
    store<F32>(scratch2, 12, value36);
    value43 = value43 * 0.0f;
    value31 = value43 + (value41 + (value44 * 0.0f));
    store<F32>(scratch2, 8, value31);
    value35 = value47 + (value34 + (value35 * 0.0f));
    store<F32>(scratch2, 4, value35);
    value34 = value43 + (value44 + (value41 * 0.0f));
    store<F32>(scratch2, 0, value34);
    if (U32(load<U8>(scratch2, 56)) != 1u) {
        store<U8>(scratch2, 56, 1u);
        setlinejoin(load<U32>(scratch2, 228), 1u);
        value33 = load<F32>(scratch2, 20);
        value36 = load<F32>(scratch2, 12);
        value35 = load<F32>(scratch2, 4);
        value32 = load<F32>(scratch2, 16);
        value34 = load<F32>(scratch2, 0);
        value31 = load<F32>(scratch2, 8);
    }
    store<U8>(scratch2, 48, 1u);
    value44 = value35 * 0.0f;
    value41 = value36 * 0.0f;
    store<F32>(scratch2, 20, (value33 + (value44 + value41)));
    value43 = value34 * 0.0f;
    value47 = value31 * 0.0f;
    store<F32>(scratch2, 16, (value32 + (value43 + value47)));
    value48 = value33 * 0.0f;
    value33 = value37 * 0.25f;
    store<F32>(scratch2, 12, (value48 + (value44 + (value33 * value36))));
    value32 = value32 * 0.0f;
    store<F32>(scratch2, 8, (value32 + (value43 + (value33 * value31))));
    store<F32>(scratch2, 4, (value48 + ((value35 * value33) + value41)));
    store<F32>(scratch2, 0, (value32 + ((value34 * value33) + value47)));
    store<U8>(frame, 18, 33u);
    store<U8>(frame, 250, 33u);
    store<U16>(frame, 248, 43287u);
    store<U16>(frame, 16, 43287u);
    setfillcolor(scratch2, (frame + 16u));
    value6 = owners382(5635148u);
    word0 = value6;
    if (load<U32>(word0, 0) != 4294967295u) {
        applytransform(scratch2);
        word0 = load<U32>(scratch2, 228);
        word1 = load<U32>(value6, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(5635536u, 0)));
    }
    value6 = owners382(5635580u);
    word0 = value6;
    if (load<U32>(word0, 0) != 4294967295u) {
        applytransform(scratch2);
        word0 = load<U32>(scratch2, 228);
        word1 = load<U32>(value6, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(5635968u, 0)));
    }
    scratch2 = copymemory(scratch2, copydest, 178u);
    beginpath(load<U32>(scratch2, 228));
    restorecanvas(load<U32>(scratch2, 228));
    if (!(U32(load<U8>(6243840u, 0)) & 1u)) {
        paths451();
        store<U8>(6243840u, 0, 1u);
    }
    if (!load<U8>(6241332u, 0)) goto done49;
    value5 = load<U32>(6241340u, 0);
    word0 = value5;
    word1 = load<U32>(value5, 0);
    word1 = load<U32>(word1, 48);
    if (!reinterpret_cast<U32(*)(U32)>(word1)(word0)) goto done49;
    store<F32>(frame, 284, value37);
    store<F32>(frame, 280, value45);
    store<U64>(frame, 272, 0ull);
    paths763(scratch2, (frame + 272u));
done49:;
    store<U8>(scratch2, 48, 1u);
    value36 = load<F32>(scratch2, 20);
    value31 = load<F32>(scratch2, 4);
    value33 = -value40;
    value32 = load<F32>(scratch2, 12);
    store<F32>(scratch2, 20, (value36 + ((value31 * value33) - (value32 * value39))));
    value35 = load<F32>(scratch2, 16);
    value34 = load<F32>(scratch2, 0);
    real2 = value34 * value33;
    value33 = load<F32>(scratch2, 8);
    store<F32>(scratch2, 16, (value35 + (real2 - (value33 * value39))));
    value36 = value36 * 0.0f;
    store<F32>(scratch2, 12, (value36 + (value32 + (value31 * 0.0f))));
    value35 = value35 * 0.0f;
    store<F32>(scratch2, 8, (value35 + (value33 + (value34 * 0.0f))));
    store<F32>(scratch2, 4, (value36 + (value31 + (value32 * 0.0f))));
    store<F32>(scratch2, 0, (value35 + (value34 + (value33 * 0.0f))));
done31:;
    store<U64>(value4, 0, load<U64>(frame, 48));
    store<U64>(value4, 16, (load<U64>((frame + 64u), 0u)));
    store<U64>(value4, 8, load<U64>(frame, 56));
    store<U8>(value4, 48, 1u);
    scratch2 = load<U32>(arg2, 24);
    store<U8>(scratch2, 48, 1u);
    value36 = load<F32>(scratch2, 16);
    value31 = load<F32>(scratch2, 0);
    value35 = -value46;
    value32 = load<F32>(scratch2, 8);
    store<F32>(scratch2, 16, (value36 + ((value31 * value35) - (value32 * value38))));
    value37 = load<F32>(scratch2, 20);
    value39 = value37 * 0.0f;
    value34 = load<F32>(scratch2, 4);
    value33 = load<F32>(scratch2, 12);
    store<F32>(scratch2, 12, (value39 + ((value34 * 0.0f) + value33)));
    value36 = value36 * 0.0f;
    store<F32>(scratch2, 8, (value36 + (value32 + (value31 * 0.0f))));
    store<F32>(scratch2, 0, (value36 + (value31 + (value32 * 0.0f))));
    store<F32>(scratch2, 20, (value37 + ((value34 * value35) - (value33 * value38))));
    store<F32>(scratch2, 4, (value39 + (value34 + (value33 * 0.0f))));
    scratch2 = load<U32>(arg1, 1420);
    value32 = load<F32>(arg1, 1508);
done11:;
    value32 = value38 + value32;
    value34 = load<F32>((arg1 + 1548u), 0u);
    value36 = load<F32>(arg2, 28);
    real0 = value36;
    switch ((scratch2 - 1u)) {
        case 0: goto done53;
        case 1: goto done52;
        default: goto done54;
    }
done54:;
    value31 = load<F32>(arg1, 1544);
    real1 = 0.0f;
    goto done51;
done53:;
    value31 = load<F32>(arg1, 1544);
    real1 = (value42 * 0.5f) - (value31 * 0.5f);
    goto done51;
done52:;
    value31 = load<F32>(arg1, 1544);
    real1 = value42 - value31;
done51:;
    value33 = real1;
    value35 = real1 + load<F32>(arg2, 44);
    real1 = value35;
    value38 = load<F32>(arg1, 1528);
    real3 = value38;
    if (real0 > (real1 + (U32(value31 < value38) ? value31 : real3))) goto done50;
    if ((value36 + load<F32>(arg2, 36)) < value35) goto done50;
    value31 = load<F32>(arg2, 32);
    real0 = value31;
    value36 = value32 + load<F32>(arg2, 48);
    real1 = value36;
    value35 = load<F32>((arg1 + 1532u), 0u);
    real3 = value35;
    if (real0 > (real1 + (U32(value34 < value35) ? value34 : real3))) goto done50;
    if ((value31 + load<F32>(arg2, 40)) < value36) goto done50;
    scratch2 = load<U32>(arg2, 24);
    store<U8>(scratch2, 48, 1u);
    value38 = load<F32>(scratch2, 16);
    value31 = load<F32>(scratch2, 0);
    value34 = load<F32>(scratch2, 8);
    store<F32>(scratch2, 16, (value38 + ((value31 * value33) + (value32 * value34))));
    value37 = load<F32>(scratch2, 20);
    value39 = value37 * 0.0f;
    value36 = load<F32>(scratch2, 4);
    value35 = load<F32>(scratch2, 12);
    store<F32>(scratch2, 12, (value39 + ((value36 * 0.0f) + value35)));
    value38 = value38 * 0.0f;
    store<F32>(scratch2, 8, (value38 + (value34 + (value31 * 0.0f))));
    store<F32>(scratch2, 0, (value38 + (value31 + (value34 * 0.0f))));
    store<F32>(scratch2, 20, (value37 + ((value36 * value33) + (value32 * value35))));
    store<F32>(scratch2, 4, (value39 + (value36 + (value35 * 0.0f))));
    scratch2 = load<U32>(arg2, 24);
    store<U8>(scratch2, 48, 1u);
    value35 = load<F32>(scratch2, 16);
    value31 = load<F32>(scratch2, 0);
    value38 = -value33;
    value34 = load<F32>(scratch2, 8);
    store<F32>(scratch2, 16, (value35 + ((value31 * value38) - (value34 * value32))));
    value37 = load<F32>(scratch2, 20);
    value39 = value37 * 0.0f;
    value33 = load<F32>(scratch2, 4);
    value36 = load<F32>(scratch2, 12);
    store<F32>(scratch2, 12, (value39 + ((value33 * 0.0f) + value36)));
    value35 = value35 * 0.0f;
    store<F32>(scratch2, 8, (value35 + (value34 + (value31 * 0.0f))));
    store<F32>(scratch2, 0, (value35 + (value31 + (value34 * 0.0f))));
    store<F32>(scratch2, 20, (value37 + ((value33 * value38) - (value36 * value32))));
    store<F32>(scratch2, 4, (value39 + (value33 + (value36 * 0.0f))));
    scratch2 = load<U32>(arg1, 1420);
    value34 = load<F32>(arg1, 1548);
done50:;
    value4 = arg1 + 1568u;
    value38 = value32 + value34;
    switch ((scratch2 - 1u)) {
        case 0: goto done57;
        case 1: goto done56;
        default: goto done58;
    }
done58:;
    value34 = load<F32>(arg1, 1584);
    real0 = 0.0f;
    goto done55;
done57:;
    value34 = load<F32>(arg1, 1584);
    real0 = (value42 * 0.5f) - (value34 * 0.5f);
    goto done55;
done56:;
    value34 = load<F32>(arg1, 1584);
    real0 = value42 - value34;
done55:;
    value37 = real0;
    store<U32>(frame, 312, load<U32>(arg2, 40));
    store<U64>(frame, 304, load<U64>(arg2, 32));
    store<U64>(frame, 296, load<U64>(arg2, 24));
    store<U64>(frame, 288, load<U64>(arg2, 16));
    store<U64>(frame, 280, load<U64>(arg2, 8));
    store<U64>(frame, 272, load<U64>(arg2, 0));
    value35 = load<F32>(arg2, 44);
    value36 = load<F32>(arg2, 48);
    value6 = load<U32>(arg2, 60);
    store<U64>(frame, 280, load<U64>(value4, 8));
    store<U64>(frame, 272, load<U64>(value4, 0));
    value31 = load<F32>((arg1 + 1572u), 0u);
    value32 = load<F32>((arg1 + 1588u), 0u);
    value33 = load<F32>(arg1, 1568);
    store<U32>(frame, 88, load<U32>(frame, 312));
    store<U64>(frame, 80, load<U64>(frame, 304));
    store<U64>(frame, 72, load<U64>(frame, 296));
    store<U64>((frame + 64u), 0u, load<U64>(frame, 288));
    store<U64>(frame, 56, load<U64>(frame, 280));
    store<U32>(frame, 108, value6);
    value36 = value38 + value36;
    store<F32>(frame, 96, value36);
    value35 = value37 + value35;
    store<F32>(frame, 92, value35);
    store<U64>(frame, 48, load<U64>(frame, 272));
    value31 = U32(value31 > value32) ? value32 : value31;
    store<F32>(frame, 104, value31);
    value33 = U32(value33 > value34) ? value34 : value33;
    store<F32>(frame, 100, value33);
    value34 = load<F32>(frame, 76);
    real0 = value34;
    if (real0 > (value35 + value33)) goto done59;
    value45 = load<F32>(frame, 84);
    value41 = value34 + value45;
    if (value41 < value35) goto done59;
    value33 = load<F32>(frame, 80);
    real0 = value33;
    if (real0 > (value36 + value31)) goto done59;
    value44 = load<F32>(frame, 88);
    value43 = value33 + value44;
    real0 = value43;
    if (real0 < value36) goto done59;
    scratch2 = load<U32>(arg2, 24);
    store<U8>(scratch2, 48, 1u);
    value40 = load<F32>(scratch2, 16);
    value31 = load<F32>(scratch2, 0);
    value32 = load<F32>(scratch2, 8);
    store<F32>(scratch2, 16, (value40 + ((value31 * value37) + (value38 * value32))));
    value47 = load<F32>(scratch2, 20);
    value48 = value47 * 0.0f;
    value39 = load<F32>(scratch2, 4);
    value46 = load<F32>(scratch2, 12);
    store<F32>(scratch2, 12, (value48 + ((value39 * 0.0f) + value46)));
    value40 = value40 * 0.0f;
    store<F32>(scratch2, 8, (value40 + (value32 + (value31 * 0.0f))));
    store<F32>(scratch2, 0, (value40 + (value31 + (value32 * 0.0f))));
    store<F32>(scratch2, 20, (value47 + ((value39 * value37) + (value38 * value46))));
    store<F32>(scratch2, 4, (value48 + (value39 + (value46 * 0.0f))));
    if (!recordwriters2009()) goto branch60;
    recordwriters2008((frame + 272u), (arg1 + 976u), (frame + 48u));
    value39 = load<F32>(arg1, 1004);
    scratch2 = load<U32>(frame, 72);
    store<U64>(frame, 128, load<U64>(scratch2, 16));
    store<U64>(frame, 120, load<U64>(scratch2, 8));
    store<U64>(frame, 112, load<U64>(scratch2, 0));
    value32 = load<F32>((arg1 + 1048u), 0u);
    value5 = load<U32>(arg1, 1000);
    switch ((value5 - 1u)) {
        case 0: goto done64;
        case 1: goto done63;
        default: goto done65;
    }
done65:;
    value31 = load<F32>(arg1, 1044);
    real0 = 0.0f;
    goto done62;
done64:;
    value31 = load<F32>(arg1, 1044);
    real0 = (value39 * 0.5f) - (value31 * 0.5f);
    goto done62;
done63:;
    value31 = load<F32>(arg1, 1044);
    real0 = value39 - value31;
done62:;
    value46 = real0;
    value35 = real0 + value35;
    real0 = value35;
    value40 = load<F32>(arg1, 1028);
    real2 = value40;
    if ((real0 + (U32(value31 < value40) ? value31 : real2)) < value34) {
        value4 = scratch2;
        goto done61;
    }
    if (value35 > value41) {
        value4 = scratch2;
        goto done61;
    }
    value36 = value36 + 0.0f;
    real0 = value36;
    value31 = load<F32>((arg1 + 1032u), 0u);
    real2 = value31;
    if ((real0 + (U32(value31 > value32) ? value32 : real2)) < value33) {
        value4 = scratch2;
        goto done61;
    }
    value4 = scratch2;
    if (value36 > value43) goto done61;
    value43 = load<F32>((arg1 + 1036u), 0u);
    value47 = load<F32>((arg1 + 1040u), 0u);
    value54 = load<F64>(frame, 64);
    store<U8>(scratch2, 48, 1u);
    value48 = load<F32>(scratch2, 20);
    value50 = value48 * 0.0f;
    value32 = load<F32>(scratch2, 4);
    value49 = load<F32>(scratch2, 12);
    store<F32>(scratch2, 12, (value50 + ((value32 * 0.0f) + value49)));
    value51 = load<F32>(scratch2, 16);
    value52 = value51 * 0.0f;
    value41 = load<F32>(scratch2, 0);
    value53 = load<F32>(scratch2, 8);
    store<F32>(scratch2, 8, (value52 + ((value41 * 0.0f) + value53)));
    real1 = value48;
    value48 = value49 * 0.0f;
    store<F32>(scratch2, 20, (real1 + ((value32 * value46) + value48)));
    value49 = value53 * 0.0f;
    store<F32>(scratch2, 16, (value51 + ((value41 * value46) + value49)));
    store<F32>(scratch2, 4, (value50 + (value32 + value48)));
    store<F32>(scratch2, 0, (value52 + (value41 + value49)));
    value5 = load<U32>(arg1, 988);
    value48 = load<F32>(5636012u, 0);
    maximum = __builtin_wasm_max_f32((value47 + -10.0f), 0.0f);
    store<F32>(frame, 172, maximum);
    maximum2 = __builtin_wasm_max_f32((value31 + -10.0f), 0.0f);
    store<F32>(frame, 164, maximum2);
    value32 = __builtin_wasm_max_f32((value43 + -10.0f), 0.0f);
    value31 = (value48 + 10.0f) * 3.0f;
    store<F32>(frame, 168, (U32(value31 > value32) ? value32 : value31));
    value40 = __builtin_wasm_max_f32((value40 + -10.0f), 0.0f);
    store<F32>(frame, 160, (U32(value31 > value40) ? value40 : value31));
    value4 = frame + 272u;
    word1 = value5;
    value5 = frame + 160u;
    buffers1443(value4, word1, value5);
    value43 = load<F32>(frame, 288);
    value47 = load<F32>(frame, 272);
    value48 = load<F32>(frame, 292);
    value49 = load<F32>(frame, 276);
    store<U32>(frame, 332, value6);
    store<F32>(frame, 312, value44);
    store<F32>(frame, 308, value45);
    store<F32>(frame, 304, value33);
    store<F32>(frame, 300, value34);
    store<U32>(frame, 296, scratch2);
    store<F64>(frame, 288, value54);
    value49 = value49 + 10.0f;
    store<F32>(frame, 328, value49);
    value47 = (U32(value31 > value47) ? value47 : value31) + 10.0f;
    store<F32>(frame, 324, value47);
    store<F32>(frame, 284, (value48 + 10.0f));
    store<F32>(frame, 280, ((U32(value31 > value43) ? value43 : value31) + 10.0f));
    store<F32>(frame, 276, value49);
    store<F32>(frame, 272, value47);
    store<F32>(frame, 316, value35);
    store<F32>(frame, 320, value36);
    recordwriters1217((arg1 + 977u), value4);
    store<U64>(frame, 152, load<U64>(scratch2, 16));
    store<U64>(frame, 144, load<U64>(scratch2, 8));
    store<U64>(frame, 136, load<U64>(scratch2, 0));
    store<U8>(scratch2, 48, 1u);
    value47 = load<F32>(scratch2, 16);
    value48 = value47 * 0.0f;
    value31 = load<F32>(scratch2, 0);
    value43 = load<F32>(scratch2, 8);
    store<F32>(scratch2, 0, (value48 + (value31 + (value43 * 0.0f))));
    store<F32>(scratch2, 8, (value48 + (value43 + (value31 * 0.0f))));
    store<F32>(scratch2, 16, (value47 + ((value31 * 5.0f) + (value43 * 5.0f))));
    value47 = load<F32>(scratch2, 20);
    value48 = value47 * 0.0f;
    value31 = load<F32>(scratch2, 4);
    value43 = load<F32>(scratch2, 12);
    store<F32>(scratch2, 4, (value48 + (value31 + (value43 * 0.0f))));
    store<F32>(scratch2, 12, (value48 + (value43 + (value31 * 0.0f))));
    store<F32>(scratch2, 20, (value47 + ((value31 * 5.0f) + (value43 * 5.0f))));
    value15 = load<U32>(arg1, 988);
    value31 = load<F32>(5636012u, 0);
    store<U32>(frame, 220, value6);
    store<F32>(frame, 208, (value36 + 5.0f));
    store<F32>(frame, 204, (value35 + 5.0f));
    store<F32>(frame, 200, value44);
    store<F32>(frame, 196, value45);
    store<F32>(frame, 192, value33);
    store<F32>(frame, 188, value34);
    store<U32>(frame, 184, scratch2);
    store<F64>(frame, 176, value54);
    store<F32>(frame, 216, maximum2);
    store<F32>(frame, 172, maximum);
    store<F32>(frame, 164, maximum2);
    value31 = (value31 + 10.0f) * 3.0f;
    value34 = U32(value31 > value40) ? value40 : value31;
    store<F32>(frame, 212, value34);
    store<F32>(frame, 168, (U32(value31 > value32) ? value32 : value31));
    store<F32>(frame, 160, value34);
    buffers1443(value4, value15, value5);
    value4 = load<U8>(value15, 12588);
    if (!value4) goto branch69;
    value13 = value15 + 12592u;
    value25 = value13 + (value4 * 12u);
    value17 = value15 + 11920u;
    value26 = value15 + 8u;
    value18 = frame + 712u;
    value4 = 0u;
    value36 = 0.0f;
repeat70:;
    value35 = 0.0f;
    switch ((load<U32>(value15, 11916) - 1u)) {
        case 0: goto done73;
        case 1: goto done72;
        default: goto done71;
    }
done73:;
    real0 = load<F32>(value17, 0) * 0.5f;
    value35 = real0 - (load<F32>(value13, 4) * 0.5f);
    goto done71;
done72:;
    real0 = load<F32>(value17, 0);
    value35 = real0 - load<F32>(value13, 4);
done71:;
    value6 = load<U8>(value13, 1);
    word0 = value6;
    if (!(word0 > value4)) goto branch74;
    value34 = 0.0f;
repeat75:;
    value5 = value17 + (value4 * 40u);
    value20 = value5;
    word0 = value20;
    switch ((load<U32>(value15, 11912) - 1u)) {
        case 0: goto done78;
        case 1: goto done77;
        default: goto done79;
    }
done79:;
    value33 = load<F32>(value5, 44);
    real0 = 0.0f;
    goto done76;
done78:;
    real0 = load<F32>(value13, 8);
    value33 = load<F32>(value5, 44);
    real0 = (real0 - value33) * 0.5f;
    goto done76;
done77:;
    real0 = load<F32>(value13, 8);
    value33 = load<F32>(value5, 44);
    real0 = real0 - value33;
done76:;
    value45 = real0;
    value44 = load<F32>(frame, 188);
    real0 = value44;
    value31 = value35 + value34;
    value41 = value31 + load<F32>(frame, 204);
    real1 = value41;
    value32 = load<F32>(value20, 40);
    real2 = value32;
    value40 = load<F32>(value5, 24);
    real3 = value40;
    if (real0 > (real1 + (U32(value32 < value40) ? real2 : real3))) goto done80;
    if ((value44 + load<F32>(frame, 196)) < value41) goto done80;
    value44 = load<F32>(frame, 192);
    real0 = value44;
    value41 = value36 + load<F32>(frame, 208);
    real1 = value41;
    value43 = load<F32>(value5, 28);
    real3 = value43;
    if (real0 > (real1 + (U32(value33 < value43) ? value33 : real3))) goto done80;
    if ((value44 + load<F32>(frame, 200)) < value41) goto done80;
    value7 = load<U32>(frame, 184);
    store<U64>(frame, 240, load<U64>(scratch2, 16));
    store<U64>(frame, 232, load<U64>(scratch2, 8));
    store<U64>(frame, 224, load<U64>(scratch2, 0));
    store<U8>(scratch2, 48, 1u);
    value44 = load<F32>(scratch2, 16);
    value41 = value44 * 0.0f;
    value32 = load<F32>(scratch2, 0);
    value33 = load<F32>(scratch2, 8);
    store<F32>(scratch2, 0, (value41 + (value32 + (value33 * 0.0f))));
    store<F32>(scratch2, 8, (value41 + (value33 + (value32 * 0.0f))));
    value45 = value36 + value45;
    store<F32>(scratch2, 16, (value44 + ((value32 * value31) + (value33 * value45))));
    value44 = load<F32>(scratch2, 20);
    value41 = value44 * 0.0f;
    value32 = load<F32>(scratch2, 4);
    value33 = load<F32>(scratch2, 12);
    store<F32>(scratch2, 4, (value41 + (value32 + (value33 * 0.0f))));
    store<F32>(scratch2, 12, (value41 + (value33 + (value32 * 0.0f))));
    store<F32>(scratch2, 20, (value44 + ((value32 * value31) + (value45 * value33))));
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done83;
    worldactive2 = load<U8>(clientmem::worldactive, 0);
    value6 = worldactive2 ? clientmem::worldbase : 0u;
    word0 = value6;
    if (!load<U8>(word0, 12)) goto done83;
    value9 = value26 + (value21 * 744u);
    value5 = load<U32>(value9, 0);
    if (load<U8>(5661296u, 0)) {
        decimal0 = load<F64>(5661288u, 0);
        word1 = load<U32>(value6, 1396);
        if (decimal0 > load<F64>(word1, 536)) goto done85;
    }
    recordwriters480();
    if (value5 > 4u) goto done83;
    if (((U32(load<U8>(5661164u, 0)) >> (value5 & 31)) & 1u)) goto done84;
    if (value5) goto done83;
    recordwriters480();
    if ((U32(load<U8>(5661164u, 0)) & 1u)) goto done84;
    recordwriters480();
    if ((U32(load<U8>(5661164u, 0)) & 2u)) goto done84;
    recordwriters480();
    if ((U32(load<U8>(5661164u, 0)) & 4u)) goto done84;
    recordwriters480();
    if ((U32(load<U8>(5661164u, 0)) & 8u)) goto done84;
    recordwriters480();
    if ((U32(load<U8>(5661164u, 0)) & 16u)) goto done84;
    recordwriters480();
    goto done83;
done85:;
    if (value5 != 4u) goto done83;
done84:;
    store<U64>(frame, 264, load<U64>(value7, 16));
    store<U64>(frame, 256, load<U64>(value7, 8));
    store<U64>(frame, 248, load<U64>(value7, 0));
    store<U8>(value7, 48, 1u);
    value33 = load<F32>(value7, 16);
    value45 = value33 * 0.0f;
    value31 = load<F32>(value7, 0);
    value32 = load<F32>(value7, 8);
    store<F32>(value7, 0, (value45 + (value31 + (value32 * 0.0f))));
    store<F32>(value7, 8, (value45 + (value32 + (value31 * 0.0f))));
    store<F32>(value7, 16, (value33 + ((value31 * 5.0f) + (value32 * 5.0f))));
    value33 = load<F32>(value7, 20);
    value45 = value33 * 0.0f;
    value31 = load<F32>(value7, 4);
    value32 = load<F32>(value7, 12);
    store<F32>(value7, 4, (value45 + (value31 + (value32 * 0.0f))));
    store<F32>(value7, 12, (value45 + (value32 + (value31 * 0.0f))));
    store<F32>(value7, 20, (value33 + ((value31 * 5.0f) + (value32 * 5.0f))));
    value5 = load<U32>(value9, 672);
    recordwriters480();
    recordwriters480();
    store<U32>(frame, 708, 1103101952u);
    value31 = load<F32>(5636012u, 0);
    store<F32>(frame, 704, value31);
    value5 = value5 * 24u;
    store<U8>(value18, 2, U32(load<U8>((value5 + 6474382u), 0u)));
    store<U16>(value18, 0, U32(load<U16>((value5 + 6474380u), 0u)));
    store<U8>(frame, 715, 0u);
    value22 = value9 + 40u;
    value33 = __builtin_wasm_max_f32((value40 + -10.0f), 0.0f);
    if (!load<U8>(5662554u, 0)) goto done89;
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done89;
    value6 = load<U8>(clientmem::worldactive, 0);
    word2 = value6;
    if (!(load<U8>((word2 ? clientmem::worldbase : 0u), 12u))) {
    done89:;
        value32 = U32(value31 < 0.0f) ? value33 : value31;
        value5 = 0u;
        goto done87;
    }
    value5 = 0u;
    value32 = U32(value31 < 0.0f) ? value33 : value31;
    word1 = load<U32>((value6 ? clientmem::worldbase : 0u), 1396u);
    decimal1 = load<F64>(word1, 536);
    word2 = load<U32>(value9, 680);
    if (!recordreaders2007(5650728u, decimal1, word2)) goto done87;
    value5 = 1u;
    word0 = load<U32>(value9, 488);
    if (word0 != load<U32>(5438104u, 0)) goto done87;
    if (!load<U8>(value9, 480)) {
        if (!load<U32>(value9, 552)) goto done87;
    }
    worldactive3 = U32(load<U8>(clientmem::worldactive, 0));
    value27 = load<U32>(value9, 676);
    store<U32>(frame, 272, value27);
    value11 = worldactive3 ? 5440344u : 8u;
    value6 = 0u;
    scratch19 = clientmem::pushframe(16);
    value14 = newblock(28u);
    store<U64>(value14, 12, 0ull);
    store<U32>(value14, 0, 4429636u);
    store<U64>(value14, 4, 0ull);
    value10 = allocblock(64u);
    store<U32>(value14, 24, value10);
    store<U32>(value14, 20, 64u);
    store<U8>(value10, 0, 75u);
    value5 = load<U32>(frame, 272);
    do {
        value12 = value6;
        value16 = value5 > 127u;
        store<U8>((value12 + (scratch19 + 8u)), 0u, ((value5 & 127u) | (value16 << 7)));
        ++value6;
        value5 = value5 >> 7;
    } while (value16);
    value16 = value12 + 2u;
    if (value12 < 63u) {
        value5 = value10;
        goto done94;
    }
    value5 = 128u;
    do {
        value12 = value5;
        value5 = value12 << 1;
    } while (value12 < value16);
    value5 = allocblock(value12);
    store<U8>(value5, 0, 75u);
    freeblock(value10);
    store<U32>(value14, 24, value5);
    store<U32>(value14, 20, value12);
done94:;
    word0 = copymemory((value5 + 1u), (scratch19 + 8u), value6);
    store<U32>(value14, 16, value16);
    value28 = load<U32>(value11, 1420);
    store<U32>(value11, 1420, (value28 + 1u));
    value5 = load<U32>((value11 + 1412u), 0u);
    word0 = value5;
    value29 = load<U32>(value11, 1408);
    value16 = value29 + 1u;
    if (word0 < value16) {
        value5 = value5 ? (value5 << 1) : 4u;
        do {
            value10 = value5;
            value5 = value10 << 1;
        } while (value10 < value16);
        value23 = load<U32>((value11 + 1416u), 0u);
        allocatedblock = allocblock((value10 << 4));
        value30 = load<U32>(value11, 1408);
        if (value30) {
            value6 = 0u;
            do {
                value5 = value6 << 4;
                value12 = allocatedblock + value5;
                value5 = value5 + value23;
                store<U32>(value12, 0, load<U32>(value5, 0));
                store<U32>(value12, 4, load<U32>(value5, 4));
                store<U32>(value12, 8, load<U32>(value5, 8));
                store<U64>(value5, 4, 0ull);
                store<U8>(value12, 12, U32(load<U8>(value5, 12)));
                ++value6;
                word0 = value6;
            } while (word0 != value30);
        }
        freeblock(value23);
        store<U32>(value11, 1416, allocatedblock);
        store<U32>(value11, 1412, value10);
    }
    value5 = (load<U32>((value11 + 1416u), 0u)) + (value29 << 4);
    store<U32>(value5, 4, (value14 + 12u));
    store<U32>(value5, 0, value28);
    store<U8>(value5, 12, 1u);
    store<U32>(value5, 8, value14);
    store<U32>(value11, 1408, value16);
    clientmem::popframe(scratch19, 16);
    value5 = 1u;
    time_ms3 = clockms();
    store<U8>(6303200u, 0, 1u);
    store<U32>(6303192u, 0, value27);
    store<F64>(6303184u, 0, (time_ms3 + 2000.0));
done87:;
    value6 = frame + 272u;
    owners418(value6, value7, 0.0f, 0.0f, value32, 24.0f);
    store<U8>(value9, 668, value5);
    owners426(value22, value6);
    if (!load<U8>(frame, 700)) goto done101;
    value6 = load<U32>(frame, 696);
    word0 = value6;
    if (word0 == 4294967295u) goto done101;
    releasepathid(value6);
    store<U32>(frame, 696, 4294967295u);
done101:;
    if (!load<U8>(frame, 692)) goto done102;
    value6 = load<U32>(frame, 684);
    word0 = value6;
    if (!word0) goto done102;
    value10 = load<U32>(value6, 0);
    store<U32>(value6, 0, (value10 - 1u));
    if (value10 != 1u) goto done102;
    indirect371((value6 + 4u));
    freeblock(value6);
done102:;
    if (!(U32(load<U8>(frame, 660)) & 1u)) goto done103;
    value6 = load<U32>(frame, 652);
    word0 = value6;
    if (!word0) goto done103;
    freeblock(value6);
done103:;
    if (!(U32(load<U8>(frame, 584)) & 1u)) goto done104;
    value6 = load<U32>(frame, 576);
    word0 = value6;
    if (!word0) goto done104;
    freeblock(value6);
done104:;
    if (!(U32(load<U8>(frame, 540)) & 1u)) goto done105;
    value6 = load<U32>(frame, 532);
    word0 = value6;
    if (!word0) goto done105;
    freeblock(value6);
done105:;
    value5 = value5 ? value18 : 444512u;
    store<U16>(frame, 272, U32(load<U16>(value5, 0)));
    store<U8>(frame, 274, U32(load<U8>(value5, 2)));
    if (!load<U8>(6303200u, 0)) goto done107;
    time_ms4 = clockms();
    if (!U32(time_ms4 < load<F64>(6303184u, 0))) goto done107;
    word0 = load<U32>(6303192u, 0);
    goto done106;
done107:;
    clientstate::ensurediscovery();
    word0 = 0u;
    if (!clientstate::discoveryactive::get()) goto done106;
    worldactive4 = load<U8>(clientmem::worldactive, 0);
    worldbase2 = worldactive4 ? clientmem::worldbase : 0u;
    word0 = worldbase2;
    if (load<U8>(word0, 12)) {
        value6 = load<U32>(5661168u, 0);
        decimal2 = load<F64>(5661288u, 0);
        word3 = load<U32>(worldbase2, 1396);
        word2 = decimal2 > load<F64>(word3, 536);
        word0 = word2 ? 4u : value6;
        word2 = load<U8>(5661296u, 0);
        word0 = word2 ? word0 : value6;
        goto done106;
    }
    word0 = load<U32>(5661168u, 0);
done106:;
    value5 = word0;
    value6 = load<U32>(value9, 684);
    store<U8>(frame, 14, U32(load<U8>(frame, 274)));
    store<U16>(frame, 12, U32(load<U16>(frame, 272)));
    owners470(value7, value22, (frame + 12u), 4.0f, 4.0f, 0.0f, 0.0f, value32, 24.0f, 0u, U32(value5 == value6));
    recordwriters480();
    recordwriters480();
    value31 = load<F32>(5636012u, 0);
    value5 = value9 + 692u;
    value44 = paths389(value5);
    value41 = load<F32>(value9, 732);
    value32 = load<F32>(value9, 736);
    store<U8>(value7, 48, 1u);
    word0 = value7;
    value43 = load<F32>(value7, 20);
    value47 = value43 * 0.0f;
    value40 = load<F32>(value7, 4);
    value45 = load<F32>(value7, 12);
    value48 = value47 + (value40 + (value45 * 0.0f));
    value50 = value48 * 0.0f;
    value47 = value47 + ((value40 * 0.0f) + value45);
    value49 = value47 * 0.0f;
    real1 = value50 + value49;
    real2 = value43;
    real3 = value40;
    real4 = (U32(value31 < 0.0f) ? value33 : value31) * 0.5f;
    real5 = value44;
    value31 = value32 * value41;
    value31 = value31 + value31;
    real6 = value31;
    if (__builtin_fabsf(real6) < 2147483648.0f) {
        word6 = __builtin_wasm_trunc_s_i32_f32(value31);
        goto done111;
    }
    word6 = 2147483648u;
done111:;
    value33 = real4 - ((real5 + (F32(S32((word6 << 1))))) * 0.5f);
    value40 = ((F32((F64(value32) * -1.4))) * 0.5f) + 12.0f;
    value45 = real2 + ((real3 * value33) + (value40 * value45));
    store<F32>(word0, 20, (real1 + value45));
    value44 = load<F32>(value7, 16);
    value41 = value44 * 0.0f;
    value31 = load<F32>(value7, 0);
    value32 = load<F32>(value7, 8);
    value43 = value41 + (value31 + (value32 * 0.0f));
    value51 = value43 * 0.0f;
    value41 = value41 + ((value31 * 0.0f) + value32);
    value52 = value41 * 0.0f;
    value31 = value44 + ((value31 * value33) + (value32 * value40));
    store<F32>(value7, 16, ((value51 + value52) + value31));
    value32 = value45 * 0.0f;
    store<F32>(value7, 12, (value32 + (value50 + value47)));
    value31 = value31 * 0.0f;
    store<F32>(value7, 8, (value31 + (value51 + value41)));
    store<F32>(value7, 4, (value32 + (value48 + value49)));
    store<F32>(value7, 0, (value31 + (value43 + value52)));
    paths401(value5, value7);
    store<U64>(value7, 16, load<U64>(frame, 264));
    store<U64>(value7, 8, load<U64>(frame, 256));
    store<U64>(value7, 0, load<U64>(frame, 248));
    store<U8>(value7, 48, 1u);
done83:;
    store<U64>(scratch2, 0, load<U64>(frame, 224));
    store<U64>(scratch2, 16, load<U64>(frame, 240));
    store<U64>(scratch2, 8, load<U64>(frame, 232));
    store<U8>(scratch2, 48, 1u);
    value6 = U32(load<U8>(value13, 1));
    value32 = load<F32>(value20, 40);
done80:;
    ++value21;
    value34 = value34 + (value32 + 0.0f);
    ++value4;
    word0 = value4;
    if (word0 < value6) goto repeat75;
branch74:;
    value36 = value36 + load<F32>(value13, 8);
    value13 = value13 + 12u;
    word0 = value13;
    if (word0 != value25) goto repeat70;
branch69:;
    store<U64>(scratch2, 0, load<U64>(frame, 136));
    store<U64>(scratch2, 16, load<U64>(frame, 152));
    store<U64>(scratch2, 8, load<U64>(frame, 144));
    store<U8>(scratch2, 48, 1u);
    value4 = load<U32>(frame, 72);
    store<U8>(value4, 48, 1u);
    value34 = load<F32>(value4, 16);
    value36 = value34 * 0.0f;
    value31 = load<F32>(value4, 0);
    value32 = load<F32>(value4, 8);
    store<F32>(value4, 0, (value36 + (value31 + (value32 * 0.0f))));
    store<F32>(value4, 16, (value34 + ((value32 * -0.0f) - (value31 * value46))));
    value35 = load<F32>(value4, 20);
    value40 = value35 * 0.0f;
    value34 = load<F32>(value4, 4);
    value33 = load<F32>(value4, 12);
    store<F32>(value4, 12, (value40 + ((value34 * 0.0f) + value33)));
    store<F32>(value4, 8, (value36 + (value32 + (value31 * 0.0f))));
    store<F32>(value4, 20, (value35 + ((value33 * -0.0f) - (value34 * value46))));
    store<F32>(value4, 4, (value40 + (value34 + (value33 * 0.0f))));
    value5 = load<U32>(arg1, 1000);
    value32 = load<F32>(arg1, 1048);
done61:;
    value31 = load<F32>(frame, 76);
    real0 = value31;
    switch ((value5 - 1u)) {
        case 0: goto done116;
        case 1: goto done115;
        default: goto done117;
    }
done117:;
    value33 = load<F32>(arg1, 1084);
    real1 = 0.0f;
    goto done114;
done116:;
    value33 = load<F32>(arg1, 1084);
    real1 = (value39 * 0.5f) - (value33 * 0.5f);
    goto done114;
done115:;
    value33 = load<F32>(arg1, 1084);
    real1 = value39 - value33;
done114:;
    value34 = real1;
    value36 = real1 + load<F32>(frame, 92);
    real1 = value36;
    value35 = load<F32>(arg1, 1068);
    real3 = value35;
    if (real0 > (real1 + (U32(value33 < value35) ? value33 : real3))) goto done113;
    if ((value31 + load<F32>(frame, 84)) < value36) goto done113;
    value33 = load<F32>(frame, 80);
    real0 = value33;
    value31 = value32 + 0.0f;
    value32 = value31 + load<F32>(frame, 96);
    real1 = value32;
    value36 = load<F32>((arg1 + 1088u), 0u);
    real2 = value36;
    value35 = load<F32>((arg1 + 1072u), 0u);
    real3 = value35;
    if (real0 > (real1 + (U32(value35 > value36) ? real2 : real3))) goto done113;
    if ((value33 + load<F32>(frame, 88)) < value32) goto done113;
    store<U8>(value4, 48, 1u);
    value36 = load<F32>(value4, 16);
    value32 = load<F32>(value4, 0);
    value33 = load<F32>(value4, 8);
    value35 = value36 + ((value32 * value34) + (value31 * value33));
    value39 = value36 * 0.0f;
    value36 = value39 + (value32 + (value33 * 0.0f));
    value46 = -value34;
    value32 = value39 + ((value32 * 0.0f) + value33);
    store<F32>(value4, 16, (value35 + ((value36 * value46) - (value32 * value31))));
    value39 = value35 * 0.0f;
    store<F32>(value4, 8, (value39 + ((value36 * 0.0f) + value32)));
    value35 = load<F32>(value4, 20);
    value33 = load<F32>(value4, 4);
    real2 = value33 * value34;
    value34 = load<F32>(value4, 12);
    value40 = value35 + (real2 + (value31 * value34));
    value45 = value40 * 0.0f;
    value44 = value35 * 0.0f;
    value35 = value44 + (value33 + (value34 * 0.0f));
    value34 = value44 + ((value33 * 0.0f) + value34);
    store<F32>(value4, 4, (value45 + (value35 + (value34 * 0.0f))));
    store<F32>(value4, 0, (value39 + (value36 + (value32 * 0.0f))));
    store<F32>(value4, 20, (value40 + ((value35 * value46) - (value34 * value31))));
    store<F32>(value4, 12, (value45 + ((value35 * 0.0f) + value34)));
done113:;
    store<U64>(scratch2, 0, load<U64>(frame, 112));
    store<U64>(scratch2, 16, load<U64>(frame, 128));
    store<U64>(scratch2, 8, load<U64>(frame, 120));
    store<U8>(scratch2, 48, 1u);
branch60:;
    scratch2 = load<U32>(arg2, 24);
    store<U8>(scratch2, 48, 1u);
    value36 = load<F32>(scratch2, 16);
    value31 = load<F32>(scratch2, 0);
    value35 = -value37;
    value32 = load<F32>(scratch2, 8);
    store<F32>(scratch2, 16, (value36 + ((value31 * value35) - (value32 * value38))));
    value37 = load<F32>(scratch2, 20);
    value39 = value37 * 0.0f;
    value34 = load<F32>(scratch2, 4);
    value33 = load<F32>(scratch2, 12);
    store<F32>(scratch2, 12, (value39 + ((value34 * 0.0f) + value33)));
    value36 = value36 * 0.0f;
    store<F32>(scratch2, 8, (value36 + (value32 + (value31 * 0.0f))));
    store<F32>(scratch2, 0, (value36 + (value31 + (value32 * 0.0f))));
    store<F32>(scratch2, 20, (value37 + ((value34 * value35) - (value33 * value38))));
    store<F32>(scratch2, 4, (value39 + (value34 + (value33 * 0.0f))));
    scratch2 = load<U32>(arg1, 1420);
    value32 = load<F32>(arg1, 1588);
done59:;
    value32 = value38 + value32;
    value34 = load<F32>((arg1 + 1628u), 0u);
    value36 = load<F32>(arg2, 28);
    real0 = value36;
    switch ((scratch2 - 1u)) {
        case 0: goto done121;
        case 1: goto done120;
        default: goto done122;
    }
done122:;
    value31 = load<F32>(arg1, 1624);
    real1 = 0.0f;
    goto done119;
done121:;
    value31 = load<F32>(arg1, 1624);
    real1 = (value42 * 0.5f) - (value31 * 0.5f);
    goto done119;
done120:;
    value31 = load<F32>(arg1, 1624);
    real1 = value42 - value31;
done119:;
    value33 = real1;
    value35 = real1 + load<F32>(arg2, 44);
    real1 = value35;
    value38 = load<F32>(arg1, 1608);
    real3 = value38;
    if (real0 > (real1 + (U32(value31 < value38) ? value31 : real3))) goto done118;
    value44 = value36 + load<F32>(arg2, 36);
    if (value44 < value35) goto done118;
    value37 = load<F32>(arg2, 32);
    real0 = value37;
    value39 = value32 + load<F32>(arg2, 48);
    real1 = value39;
    value31 = load<F32>((arg1 + 1612u), 0u);
    real3 = value31;
    if (real0 > (real1 + (U32(value31 > value34) ? value34 : real3))) goto done118;
    value41 = value37 + load<F32>(arg2, 40);
    if (value41 < value39) goto done118;
    value43 = load<F32>((arg1 + 1620u), 0u);
    value47 = load<F32>((arg1 + 1616u), 0u);
    scratch2 = load<U32>(arg2, 24);
    store<U8>(scratch2, 48, 1u);
    value48 = load<F32>(scratch2, 16);
    value34 = load<F32>(scratch2, 0);
    value46 = load<F32>(scratch2, 8);
    store<F32>(scratch2, 16, (value48 + ((value34 * value33) + (value32 * value46))));
    value50 = load<F32>(scratch2, 20);
    value49 = value50 * 0.0f;
    value40 = load<F32>(scratch2, 4);
    value45 = load<F32>(scratch2, 12);
    store<F32>(scratch2, 12, (value49 + ((value40 * 0.0f) + value45)));
    value48 = value48 * 0.0f;
    store<F32>(scratch2, 8, (value48 + (value46 + (value34 * 0.0f))));
    store<F32>(scratch2, 0, (value48 + (value34 + (value46 * 0.0f))));
    store<F32>(scratch2, 20, (value50 + ((value40 * value33) + (value32 * value45))));
    store<F32>(scratch2, 4, (value49 + (value40 + (value45 * 0.0f))));
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done125;
    value4 = load<U8>(clientmem::worldactive, 0);
    word2 = value4;
    if (!U32(load<U8>((word2 ? clientmem::worldbase : 0u), 12u))) goto done125;
    if (!load<U8>(5661296u, 0)) goto done125;
    decimal0 = load<F64>(5661288u, 0);
    word1 = load<U32>((value4 ? clientmem::worldbase : 0u), 1396u);
    if (!U32(decimal0 > load<F64>(word1, 536))) goto done125;
    value4 = arg1 + 1116u;
    if (load<U8>((arg1 + 1236u), 0u)) {
        value34 = load<F32>(arg1, 1172);
        goto done126;
    }
    localization1442(value4);
    value34 = paths389(value4);
    store<F32>((arg1 + 1208u), 0u, value43);
    store<F32>((arg1 + 1204u), 0u, value47);
    store<F32>((arg1 + 1200u), 0u, value31);
    store<F32>((arg1 + 1196u), 0u, value38);
    value38 = load<F32>((arg1 + 1160u), 0u);
    value31 = F32((F64(value38) * 1.4));
    store<F32>((arg1 + 1232u), 0u, value31);
    store<F32>((arg1 + 1224u), 0u, value31);
    store<F32>((arg1 + 1216u), 0u, value31);
    value31 = value31 + 0.0f;
    store<F32>((arg1 + 1192u), 0u, value31);
    store<F32>((arg1 + 1184u), 0u, value31);
    store<F32>((arg1 + 1176u), 0u, value31);
    word0 = arg1 + 1228u;
    real1 = value34;
    value31 = value38 * (load<F32>((arg1 + 1156u), 0u));
    value31 = value31 + value31;
    real2 = value31;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value31);
        goto done128;
    }
    word2 = 2147483648u;
done128:;
    value31 = real1 + (F32(S32((word2 << 1))));
    store<F32>(word0, 0, value31);
    store<F32>((arg1 + 1220u), 0u, value31);
    store<F32>((arg1 + 1212u), 0u, value31);
    value34 = U32(value31 > 0.0f) ? value31 : 0.0f;
    store<F32>((arg1 + 1188u), 0u, value34);
    store<F32>((arg1 + 1180u), 0u, value34);
    store<F32>(arg1, 1172, value34);
    if (load<U8>(arg1, 1236)) goto done126;
    store<U8>(arg1, 1236, 1u);
done126:;
    store<U64>(frame, 176, load<U64>(scratch2, 16));
    store<U64>(frame, 168, load<U64>(scratch2, 8));
    store<U64>(frame, 160, load<U64>(scratch2, 0));
    real0 = value36;
    real1 = value35;
    switch (((load<U32>((arg1 + 1168u), 0u)) - 1u)) {
        case 0: goto done133;
        case 1: goto done132;
        default: goto done134;
    }
done134:;
    value31 = load<F32>(arg1, 1212);
    real2 = 0.0f;
    goto done131;
done133:;
    value31 = load<F32>(arg1, 1212);
    real2 = (value34 * 0.5f) - (value31 * 0.5f);
    goto done131;
done132:;
    value31 = load<F32>(arg1, 1212);
    real2 = value34 - value31;
done131:;
    value34 = real2;
    value35 = real1 + real2;
    real1 = value35;
    value38 = load<F32>(arg1, 1196);
    real3 = value38;
    if (real0 > (real1 + (U32(value31 < value38) ? value31 : real3))) goto done130;
    if (value35 > value44) goto done130;
    value31 = value39 + 0.0f;
    real1 = value31;
    value36 = load<F32>((arg1 + 1216u), 0u);
    real2 = value36;
    value35 = load<F32>((arg1 + 1200u), 0u);
    real3 = value35;
    if (value37 > (real1 + (U32(value35 > value36) ? real2 : real3))) goto done130;
    if (value31 > value41) goto done130;
    store<U8>(scratch2, 48, 1u);
    value36 = load<F32>(scratch2, 20);
    value31 = load<F32>(scratch2, 4);
    value35 = load<F32>(scratch2, 12);
    value38 = value35 * 0.0f;
    store<F32>(scratch2, 20, (value36 + ((value31 * value34) + value38)));
    value37 = value36 * 0.0f;
    store<F32>(scratch2, 12, (value37 + (value35 + (value31 * 0.0f))));
    value35 = load<F32>(scratch2, 16);
    value39 = value35 * 0.0f;
    value36 = load<F32>(scratch2, 0);
    value46 = load<F32>(scratch2, 8);
    store<F32>(scratch2, 8, (value39 + ((value36 * 0.0f) + value46)));
    store<F32>(scratch2, 4, (value37 + (value31 + value38)));
    value31 = value46 * 0.0f;
    store<F32>(scratch2, 16, (value35 + ((value36 * value34) + value31)));
    store<F32>(scratch2, 0, (value39 + (value36 + value31)));
    localization1442(value4);
    store<U64>(frame, 288, load<U64>(scratch2, 16));
    store<U64>(frame, 280, load<U64>(scratch2, 8));
    store<U64>(frame, 272, load<U64>(scratch2, 0));
    store<U8>(scratch2, 48, 1u);
    value31 = load<F32>(scratch2, 16);
    value36 = value31 * 0.0f;
    value35 = load<F32>(scratch2, 0);
    value38 = load<F32>(scratch2, 8);
    value37 = value38 * 0.0f;
    store<F32>(scratch2, 0, (value36 + (value35 + value37)));
    real1 = value36;
    value36 = value35 * 0.0f;
    store<F32>(scratch2, 8, (real1 + (value38 + value36)));
    store<F32>(scratch2, 16, (value31 + (value36 + value37)));
    value31 = load<F32>(scratch2, 20);
    value36 = value31 * 0.0f;
    value35 = load<F32>(scratch2, 4);
    value38 = load<F32>(scratch2, 12);
    value37 = value38 * 0.0f;
    store<F32>(scratch2, 4, (value36 + (value35 + value37)));
    real1 = value36;
    value36 = value35 * 0.0f;
    store<F32>(scratch2, 12, (real1 + (value38 + value36)));
    store<F32>(scratch2, 20, (value31 + (value36 + value37)));
    paths401(value4, scratch2);
    store<U64>(scratch2, 16, load<U64>(frame, 288));
    store<U64>(scratch2, 8, load<U64>(frame, 280));
    store<U64>(scratch2, 0, load<U64>(frame, 272));
    store<U8>(scratch2, 48, 1u);
    value37 = load<F32>(scratch2, 20);
    value31 = load<F32>(scratch2, 12);
    value36 = load<F32>(scratch2, 4);
    store<F32>(scratch2, 20, (value37 + ((value31 * -0.0f) - (value36 * value34))));
    value39 = load<F32>(scratch2, 16);
    value35 = load<F32>(scratch2, 8);
    value38 = load<F32>(scratch2, 0);
    store<F32>(scratch2, 16, (value39 + ((value35 * -0.0f) - (value38 * value34))));
    value34 = value37 * 0.0f;
    store<F32>(scratch2, 12, (value34 + (value31 + (value36 * 0.0f))));
    value37 = value39 * 0.0f;
    store<F32>(scratch2, 8, (value37 + (value35 + (value38 * 0.0f))));
    store<F32>(scratch2, 4, (value34 + (value36 + (value31 * 0.0f))));
    store<F32>(scratch2, 0, (value37 + (value38 + (value35 * 0.0f))));
done130:;
    store<U64>(scratch2, 0, load<U64>(frame, 160));
    store<U64>(scratch2, 16, load<U64>(frame, 176));
    store<U64>(scratch2, 8, load<U64>(frame, 168));
    store<U8>(scratch2, 48, 1u);
done125:;
    scratch2 = load<U32>(arg2, 24);
    store<U8>(scratch2, 48, 1u);
    value35 = load<F32>(scratch2, 16);
    value31 = load<F32>(scratch2, 0);
    value38 = -value33;
    value34 = load<F32>(scratch2, 8);
    store<F32>(scratch2, 16, (value35 + ((value31 * value38) - (value34 * value32))));
    value37 = load<F32>(scratch2, 20);
    value39 = value37 * 0.0f;
    value33 = load<F32>(scratch2, 4);
    value36 = load<F32>(scratch2, 12);
    store<F32>(scratch2, 12, (value39 + ((value33 * 0.0f) + value36)));
    value35 = value35 * 0.0f;
    store<F32>(scratch2, 8, (value35 + (value34 + (value31 * 0.0f))));
    store<F32>(scratch2, 0, (value35 + (value31 + (value34 * 0.0f))));
    store<F32>(scratch2, 20, (value37 + ((value33 * value38) - (value36 * value32))));
    store<F32>(scratch2, 4, (value39 + (value33 + (value36 * 0.0f))));
    scratch2 = load<U32>(arg1, 1420);
    value34 = load<F32>(arg1, 1628);
done118:;
    value4 = arg1 + 1648u;
    value34 = value32 + value34;
    switch ((scratch2 - 1u)) {
        case 0: goto done137;
        case 1: goto done136;
        default: goto done138;
    }
done138:;
    value32 = load<F32>(arg1, 1664);
    real0 = 0.0f;
    goto done135;
done137:;
    value32 = load<F32>(arg1, 1664);
    real0 = (value42 * 0.5f) - (value32 * 0.5f);
    goto done135;
done136:;
    value32 = load<F32>(arg1, 1664);
    real0 = value42 - value32;
done135:;
    value33 = real0;
    store<U32>(frame, 200, load<U32>(arg2, 40));
    store<U64>(frame, 192, load<U64>(arg2, 32));
    store<U64>(frame, 184, load<U64>(arg2, 24));
    store<U64>(frame, 176, load<U64>(arg2, 16));
    store<U64>(frame, 168, load<U64>(arg2, 8));
    store<U64>(frame, 160, load<U64>(arg2, 0));
    value38 = load<F32>(arg2, 44);
    value35 = load<F32>(arg2, 48);
    scratch2 = load<U32>(arg2, 60);
    store<U64>(frame, 168, load<U64>(value4, 8));
    store<U64>(frame, 160, load<U64>(value4, 0));
    value31 = load<F32>((arg1 + 1652u), 0u);
    value42 = load<F32>((arg1 + 1668u), 0u);
    value36 = load<F32>(arg1, 1648);
    store<U32>(frame, 312, load<U32>(frame, 200));
    store<U64>(frame, 304, load<U64>(frame, 192));
    store<U64>(frame, 296, load<U64>(frame, 184));
    store<U64>(frame, 288, load<U64>(frame, 176));
    store<U64>(frame, 280, load<U64>(frame, 168));
    store<U32>(frame, 332, scratch2);
    value35 = value34 + value35;
    store<F32>(frame, 320, value35);
    value38 = value33 + value38;
    store<F32>(frame, 316, value38);
    store<U64>(frame, 272, load<U64>(frame, 160));
    value31 = U32(value31 > value42) ? value42 : value31;
    store<F32>(frame, 328, value31);
    value32 = U32(value32 < value36) ? value32 : value36;
    store<F32>(frame, 324, value32);
    value42 = load<F32>(frame, 300);
    real0 = value42;
    if (real0 > (value38 + value32)) goto done139;
    if ((value42 + load<F32>(frame, 308)) < value38) goto done139;
    value32 = load<F32>(frame, 304);
    real0 = value32;
    if (real0 > (value35 + value31)) goto done139;
    if ((value32 + load<F32>(frame, 312)) < value35) goto done139;
    scratch2 = load<U32>(arg2, 24);
    store<U8>(scratch2, 48, 1u);
    value35 = load<F32>(scratch2, 16);
    value31 = load<F32>(scratch2, 0);
    value32 = load<F32>(scratch2, 8);
    store<F32>(scratch2, 16, (value35 + ((value31 * value33) + (value34 * value32))));
    value38 = load<F32>(scratch2, 20);
    value37 = value38 * 0.0f;
    value42 = load<F32>(scratch2, 4);
    value36 = load<F32>(scratch2, 12);
    store<F32>(scratch2, 12, (value37 + ((value42 * 0.0f) + value36)));
    value35 = value35 * 0.0f;
    store<F32>(scratch2, 8, (value35 + (value32 + (value31 * 0.0f))));
    store<F32>(scratch2, 0, (value35 + (value31 + (value32 * 0.0f))));
    store<F32>(scratch2, 20, (value38 + ((value42 * value33) + (value34 * value36))));
    store<F32>(scratch2, 4, (value37 + (value42 + (value36 * 0.0f))));
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done142;
    word0 = load<U32>(5650764u, 0);
    scratch2 = load<U8>(5650771u, 0);
    if (U32(S32(S8(scratch2)) < 0) ? word0 : scratch2) goto done142;
    if (load<U8>(5662361u, 0)) goto done142;
    if (load<U8>(5662362u, 0)) goto done142;
    if (load<U32>(5662388u, 0) > 10u) goto done142;
    scratch2 = clientmem::pushframe(160);
    value4 = arg1 + 1244u;
    word0 = value4;
    if (load<U8>(word0, 164)) goto done143;
    store<U64>((scratch2 + 64u), 0u, 0ull);
    store<U64>(scratch2, 56, 0ull);
    store<U64>(scratch2, 48, 0ull);
    store<U64>(scratch2, 8, load<U64>(frame, 280));
    store<U64>(scratch2, 0, load<U64>(frame, 272));
    store<U32>(scratch2, 44, 4294967295u);
    arg1 = scratch2 + 48u;
    store<U32>(scratch2, 36, arg1);
    store<U32>(scratch2, 32, scratch2);
    store<U32>(scratch2, 28, arg1);
    store<U32>(scratch2, 24, (scratch2 + 44u));
    store<U32>(scratch2, 152, (scratch2 + 24u));
    recordwriters2006((scratch2 + 152u), (value4 + 4u));
    word0 = copymemory((value4 + 60u), arg1, 104u);
    if (load<U8>(value4, 164)) goto done143;
    store<U8>(value4, 164, 1u);
done143:;
    value32 = load<F32>(value4, 60);
    value5 = load<U32>(frame, 296);
    store<U64>(scratch2, 16, load<U64>(value5, 16));
    store<U64>(scratch2, 8, load<U64>(value5, 8));
    store<U64>(scratch2, 0, load<U64>(value5, 0));
    value42 = load<F32>(value4, 104);
    value35 = load<F32>(frame, 300);
    real0 = value35;
    arg1 = load<U32>(value4, 56);
    switch ((arg1 - 1u)) {
        case 0: goto done147;
        case 1: goto done146;
        default: goto done148;
    }
done148:;
    value31 = load<F32>(value4, 100);
    real1 = 0.0f;
    goto done145;
done147:;
    value31 = load<F32>(value4, 100);
    real1 = (value32 * 0.5f) - (value31 * 0.5f);
    goto done145;
done146:;
    value31 = load<F32>(value4, 100);
    real1 = value32 - value31;
done145:;
    value36 = real1;
    value38 = real1 + load<F32>(frame, 316);
    real1 = value38;
    value37 = load<F32>(value4, 84);
    real3 = value37;
    if (real0 > (real1 + (U32(value31 < value37) ? value31 : real3))) goto done144;
    if ((value35 + load<F32>(frame, 308)) < value38) goto done144;
    value31 = load<F32>(frame, 304);
    real0 = value31;
    value35 = load<F32>(value4, 88);
    real1 = U32(value35 > value42) ? value42 : value35;
    value35 = load<F32>(frame, 320) + 0.0f;
    real2 = value35;
    if (real0 > (real1 + real2)) goto done144;
    if ((value31 + load<F32>(frame, 312)) < value35) goto done144;
    store<U8>(value5, 48, 1u);
    value35 = load<F32>(value5, 16);
    value31 = load<F32>(value5, 0);
    value38 = load<F32>(value5, 8);
    value37 = value38 * 0.0f;
    store<F32>(value5, 16, (value35 + ((value31 * value36) + value37)));
    value39 = load<F32>(value5, 20);
    value46 = value39 * 0.0f;
    value42 = load<F32>(value5, 4);
    value40 = load<F32>(value5, 12);
    store<F32>(value5, 12, (value46 + ((value42 * 0.0f) + value40)));
    value35 = value35 * 0.0f;
    store<F32>(value5, 8, (value35 + (value38 + (value31 * 0.0f))));
    store<F32>(value5, 0, (value35 + (value31 + value37)));
    value31 = value40 * 0.0f;
    store<F32>(value5, 20, (value39 + ((value42 * value36) + value31)));
    store<F32>(value5, 4, (value46 + (value42 + value31)));
    arg1 = load<U32>(frame, 296);
    store<U8>(arg1, 48, 1u);
    value37 = load<F32>(arg1, 16);
    value31 = load<F32>(arg1, 8);
    value42 = load<F32>(arg1, 0);
    store<F32>(arg1, 16, (value37 + ((value31 * -0.0f) - (value42 * value36))));
    value39 = load<F32>(arg1, 20);
    value46 = value39 * 0.0f;
    value35 = load<F32>(arg1, 4);
    value38 = load<F32>(arg1, 12);
    store<F32>(arg1, 12, (value46 + ((value35 * 0.0f) + value38)));
    value37 = value37 * 0.0f;
    store<F32>(arg1, 8, (value37 + (value31 + (value42 * 0.0f))));
    store<F32>(arg1, 0, (value37 + (value42 + (value31 * 0.0f))));
    store<F32>(arg1, 20, (value39 + ((value38 * -0.0f) - (value35 * value36))));
    store<F32>(arg1, 4, (value46 + (value35 + (value38 * 0.0f))));
    arg1 = load<U32>(value4, 56);
    value42 = load<F32>(value4, 104);
done144:;
    value36 = load<F32>(frame, 300);
    real0 = value36;
    switch ((arg1 - 1u)) {
        case 0: goto done152;
        case 1: goto done151;
        default: goto done153;
    }
done153:;
    value31 = load<F32>(value4, 140);
    real1 = 0.0f;
    goto done150;
done152:;
    value31 = load<F32>(value4, 140);
    real1 = (value32 * 0.5f) - (value31 * 0.5f);
    goto done150;
done151:;
    value31 = load<F32>(value4, 140);
    real1 = value32 - value31;
done150:;
    value32 = real1;
    value35 = real1 + load<F32>(frame, 316);
    real1 = value35;
    value38 = load<F32>(value4, 124);
    real3 = value38;
    if (real0 > (real1 + (U32(value31 < value38) ? value31 : real3))) goto done149;
    if ((value36 + load<F32>(frame, 308)) < value35) goto done149;
    value36 = load<F32>(frame, 304);
    real0 = value36;
    value31 = load<F32>(value4, 144);
    value35 = load<F32>(value4, 128);
    real1 = U32(value31 < value35) ? value31 : value35;
    value31 = value42 + 0.0f;
    value42 = load<F32>(frame, 320) + value31;
    real2 = value42;
    if (real0 > (real1 + real2)) goto done149;
    if ((value36 + load<F32>(frame, 312)) < value42) goto done149;
    arg1 = load<U32>(frame, 296);
    value46 = load<F32>(arg1, 20);
    value45 = value46 * 0.0f;
    value42 = load<F32>(arg1, 4);
    value36 = load<F32>(arg1, 12);
    value35 = value45 + ((value42 * 0.0f) + value36);
    store<F32>(arg1, 12, value35);
    value40 = load<F32>(arg1, 16);
    value44 = value40 * 0.0f;
    value38 = load<F32>(arg1, 0);
    value37 = load<F32>(arg1, 8);
    value39 = value44 + ((value38 * 0.0f) + value37);
    store<F32>(arg1, 8, value39);
    value46 = value46 + ((value42 * value32) + (value31 * value36));
    store<F32>(arg1, 20, value46);
    value40 = value40 + ((value38 * value32) + (value31 * value37));
    store<F32>(arg1, 16, value40);
    value42 = value45 + (value42 + (value36 * 0.0f));
    store<F32>(arg1, 4, value42);
    value36 = value44 + (value38 + (value37 * 0.0f));
    store<F32>(arg1, 0, value36);
    value6 = scratch2 + 64u;
    store<U64>(value6, 0, load<U64>(arg1, 16));
    store<U64>(scratch2, 56, load<U64>(arg1, 8));
    store<U64>(scratch2, 48, load<U64>(arg1, 0));
    store<U8>(arg1, 48, 1u);
    value38 = value42 * 0.0f;
    value37 = value35 * 0.0f;
    store<F32>(arg1, 20, (value46 + (value38 + value37)));
    value45 = value36 * 0.0f;
    value44 = value39 * 0.0f;
    store<F32>(arg1, 16, (value40 + (value45 + value44)));
    value46 = value46 * 0.0f;
    store<F32>(arg1, 12, (value46 + (value38 + value35)));
    value35 = value40 * 0.0f;
    store<F32>(arg1, 8, (value35 + (value45 + value39)));
    store<F32>(arg1, 4, (value46 + (value42 + value37)));
    store<F32>(arg1, 0, (value35 + (value36 + value44)));
    paths401((value4 + 4u), arg1);
    store<U64>(arg1, 16, load<U64>(value6, 0));
    store<U64>(arg1, 8, load<U64>(scratch2, 56));
    store<U64>(arg1, 0, load<U64>(scratch2, 48));
    store<U8>(arg1, 48, 1u);
    arg1 = load<U32>(frame, 296);
    store<U8>(arg1, 48, 1u);
    value38 = load<F32>(arg1, 16);
    value42 = load<F32>(arg1, 0);
    value37 = -value32;
    value32 = load<F32>(arg1, 8);
    store<F32>(arg1, 16, (value38 + ((value42 * value37) - (value32 * value31))));
    value39 = load<F32>(arg1, 20);
    value46 = value39 * 0.0f;
    value36 = load<F32>(arg1, 4);
    value35 = load<F32>(arg1, 12);
    store<F32>(arg1, 12, (value46 + ((value36 * 0.0f) + value35)));
    value38 = value38 * 0.0f;
    store<F32>(arg1, 8, (value38 + (value32 + (value42 * 0.0f))));
    store<F32>(arg1, 0, (value38 + (value42 + (value32 * 0.0f))));
    store<F32>(arg1, 20, (value39 + ((value36 * value37) - (value35 * value31))));
    store<F32>(arg1, 4, (value46 + (value36 + (value35 * 0.0f))));
done149:;
    store<U64>(value5, 0, load<U64>(scratch2, 0));
    store<U64>(value5, 16, load<U64>(scratch2, 16));
    store<U64>(value5, 8, load<U64>(scratch2, 8));
    store<U8>(value5, 48, 1u);
    clientmem::popframe(scratch2, 160);
done142:;
    arg1 = load<U32>(arg2, 24);
    store<U8>(arg1, 48, 1u);
    value36 = load<F32>(arg1, 16);
    value31 = load<F32>(arg1, 0);
    value35 = -value33;
    value32 = load<F32>(arg1, 8);
    store<F32>(arg1, 16, (value36 + ((value31 * value35) - (value32 * value34))));
    value38 = load<F32>(arg1, 20);
    value37 = value38 * 0.0f;
    value33 = load<F32>(arg1, 4);
    value42 = load<F32>(arg1, 12);
    store<F32>(arg1, 12, (value37 + ((value33 * 0.0f) + value42)));
    value36 = value36 * 0.0f;
    store<F32>(arg1, 8, (value36 + (value32 + (value31 * 0.0f))));
    store<F32>(arg1, 0, (value36 + (value31 + (value32 * 0.0f))));
    store<F32>(arg1, 20, (value38 + ((value33 * value35) - (value42 * value34))));
    store<F32>(arg1, 4, (value37 + (value33 + (value42 * 0.0f))));
done139:;
    store<U64>(value8, 0, load<U64>(frame, 24));
    store<U64>(value8, 16, load<U64>(frame, 40));
    store<U64>(value8, 8, load<U64>(frame, 32));
    store<U8>(value8, 48, 1u);
    clientmem::popframe(frame, 720);
}
