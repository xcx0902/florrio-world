#include "functions.hpp"
#include "renderer/healthbar.hpp"
#include "renderer/worldmob.hpp"
#include "renderer/worldparticles.hpp"

// 原函式 467
void resizetext(U32 text, U32 length) {
    resizetextzeroed(text, length);
}

// 原函式 482
void actions482(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
}

// 原函式 496
void assigncstring(U32 dest, U32 src) {
    assignterminatedtext(dest, src);
}

// 原函式 611
void actions611(U32 input) {
    U32 frame = 0;
    frame = clientmem::pushframe(16);
    if (textequalscstring(input, 384575u) ^ 1u) {
        concatcstringtext(frame, 427518u, input);
        browserhooks413();
        __builtin_trap();
    }
    clientmem::popframe(frame, 16);
}

// 原函式 630
void actions630() {
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 685
void actions685(U32 input) {
    U32 word0;
    word0 = indirect1329(input);
}

// 原函式 691
void actions691(U32 arg1, U32 arg2) {
    U32 word0;
    word0 = zerothreewords(arg1);
}

// 原函式 800
void actions800(U32 input) {
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 877
void actions877(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, word0;
    if (arg3) {
        value4 = arg1 + 8u;
        do {
            arg1 = value4 + ((arg2 + value3) * 9536u);
            word0 = indirect384((arg1 + 8608u));
            word0 = indirect384((arg1 + 7656u));
            word0 = indirect384((arg1 + 6704u));
            word0 = indirect384((arg1 + 5752u));
            word0 = indirect384((arg1 + 4800u));
            word0 = indirect384((arg1 + 3848u));
            word0 = indirect384((arg1 + 2896u));
            word0 = indirect384((arg1 + 1944u));
            word0 = indirect384((arg1 + 992u));
            word0 = indirect384((arg1 + 40u));
            ++value3;
            word0 = value3;
        } while (word0 != arg3);
    }
}

// 原函式 893
void actions893(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, word0;
    if (arg3) {
        value4 = arg1 + 8u;
        do {
            arg1 = value4 + ((arg2 + value3) * 8384u);
            word0 = indirect384((arg1 + 7048u));
            word0 = indirect384((arg1 + 6048u));
            word0 = indirect384((arg1 + 5048u));
            word0 = indirect384((arg1 + 4048u));
            word0 = indirect384((arg1 + 3048u));
            word0 = indirect384((arg1 + 2048u));
            word0 = indirect384((arg1 + 1048u));
            word0 = indirect384((arg1 + 48u));
            ++value3;
            word0 = value3;
        } while (word0 != arg3);
    }
}

// 原函式 1016
void actions1016(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0;
    value2 = values1750(arg1, 1024u);
    if (value2 != 1024u) {
        word0 = strings456((arg1 + value2), arg2, (1024u - value2));
    }
}

// 原函式 1562
void actions1562(U32 arg1, U32 arg2) {
    owners493(arg2, arg1);
    owners493((arg2 + 2u), arg1);
    owners493((arg2 + 4u), arg1);
    owners493((arg2 + 6u), arg1);
    owners493((arg2 + 8u), arg1);
    owners493((arg2 + 10u), arg1);
    owners493((arg2 + 12u), arg1);
    owners493((arg2 + 14u), arg1);
    owners493((arg2 + 16u), arg1);
    owners493((arg2 + 18u), arg1);
    owners493((arg2 + 20u), arg1);
    owners493((arg2 + 22u), arg1);
    owners493((arg2 + 24u), arg1);
    owners493((arg2 + 26u), arg1);
    owners493((arg2 + 28u), arg1);
    owners493((arg2 + 30u), arg1);
    owners493((arg2 + 32u), arg1);
    owners493((arg2 + 34u), arg1);
    owners493((arg2 + 36u), arg1);
    owners493((arg2 + 38u), arg1);
}

// 原函式 1691
void actions1691(U32 arg1, U32 arg2) {
    U32 word0;
    word0 = recordwriters1702(arg1, 1u, 45u);
}

// 原函式 1729
void actions1729(U32 arg1, U32 arg2) {
    localization558(arg1, arg2);
}

// 原函式 1756
void actions1756(U32 arg1, U32 arg2, U32 arg3) {
    U32 word0;
    word0 = indirect1741(arg1, arg2, arg3, 0u, 0u);
}

// 原函式 1834
void actions1834(U32 arg1, U32 arg2, U32 arg3) {
    U32 word0;
    word0 = recordwriters1875(arg3, arg1, arg2);
}

// 原函式 1835
void actions1835(U32 arg1, U32 arg2, U32 arg3) {
    U32 word0;
    word0 = recordwriters1385(arg3, arg1, arg2);
}

// 原函式 1836
void actions1836(U32 arg1, U32 arg2, U32 arg3) {
    U32 word0;
    word0 = recordwriters1375(arg3, arg1, arg2);
}

// 原函式 1837
void actions1837(U32 arg1, U32 arg2, U32 arg3) {
    recordwriters1379(arg3, arg1, arg2);
}

// 原函式 2505
void actions2505(U32 input) {
    U32 word0;
    word0 = indirect2574((input + 12u));
}

// 原函式 2856
void actions2856(U32 arg1, U32 arg2) {
    strings858(arg1, 394568u);
}

// 原函式 2857
void actions2857(U32 arg1, U32 arg2) {
    strings858(arg1, 393705u);
}

// 原函式 2858
void actions2858(U32 arg1, U32 arg2) {
    copyinittext(arg1, (arg2 + 12u));
}

// 原函式 2862
void actions2862(U32 arg1, U32 arg2) {
    recordwriters917(arg1, 4603428u);
}

// 原函式 2863
void actions2863(U32 arg1, U32 arg2) {
    recordwriters917(arg1, 4603408u);
}

// 原函式 2864
void actions2864(U32 arg1, U32 arg2) {
    copyinittext(arg1, (arg2 + 16u));
}

// 原函式 2868
void actions2868(U32 input) {
    U32 word0;
    input = 6580360u;
    do {
        input = releasetextbuffer((input - 12u));
        word0 = input;
    } while (word0 != 6580192u);
}

// 原函式 2869
void actions2869(U32 input) {
    U32 word0;
    input = 6580832u;
    do {
        input = releasetextbuffer((input - 12u));
        word0 = input;
    } while (word0 != 6580544u);
}

// 原函式 2870
void actions2870(U32 input) {
    U32 word0;
    input = 6581176u;
    do {
        input = releasetextbuffer((input - 12u));
        word0 = input;
    } while (word0 != 6581152u);
}

// 原函式 2871
void actions2871(U32 input) {
    U32 word0;
    word0 = releasetextbuffer(6580088u);
}

// 原函式 2874
void actions2874(U32 input) {
    U32 word0;
    word0 = releasetextbuffer(6580056u);
}

// 原函式 2876
void actions2876(U32 input) {
    U32 word0;
    word0 = releasetextbuffer(6580152u);
}

// 原函式 2878
void actions2878(U32 input) {
    U32 word0;
    word0 = releasetextbuffer(6580120u);
}

// 原函式 2883
void actions2883(U32 input) {
    U32 word0;
    input = 6580536u;
    do {
        input = owners536((input - 12u));
        word0 = input;
    } while (word0 != 6580368u);
}

// 原函式 2885
void actions2885(U32 input) {
    U32 word0;
    input = 6581136u;
    do {
        input = owners536((input - 12u));
        word0 = input;
    } while (word0 != 6580848u);
}

// 原函式 2886
void actions2886(U32 input) {
    U32 word0;
    input = 6581208u;
    do {
        input = owners536((input - 12u));
        word0 = input;
    } while (word0 != 6581184u);
}

// 原函式 2887
void actions2887(U32 input) {
    U32 word0;
    word0 = owners536(6580104u);
}

// 原函式 2889
void actions2889(U32 input) {
    U32 word0;
    word0 = owners536(6580072u);
}

// 原函式 2891
void actions2891(U32 input) {
    U32 word0;
    word0 = owners536(6580168u);
}

// 原函式 2893
void actions2893(U32 input) {
    U32 word0;
    word0 = owners536(6580136u);
}

// 原函式 2899
void actions2899(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    copyinittext(arg1, arg6);
}

// 原函式 2971
void actions2971(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 word0;
    word0 = recordwriters1717(arg1, arg3, arg4);
}

// 原函式 2974
void actions2974(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 word0;
    word0 = inittextrange(arg1, arg3, arg4);
}

// 原函式 2980
void actions2980(U32 input) {
    owners1326((input - 8u));
}

// 原函式 3050
void actions3050(U32 arg1, U32 arg2, U32 arg3) {
    sdlerror(399742u, 0u);
}

// 原函式 3178
void actions3178(U32 input) {
    recordwriters1130(input, 4570992u);
}

// 原函式 3179
void actions3179(U32 input) {
    recordwriters1130(input, 4568944u);
}

// 原函式 3180
void actions3180(U32 input) {
    recordwriters1130(input, 4566896u);
}

// 原函式 3181
void actions3181(U32 input) {
    recordwriters1130(input, 4564848u);
}

// 原函式 3280
void actions3280(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    indirect1795(arg4, 6564572u);
}

// 原函式 3281
void actions3281(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    indirect1795(arg4, 6564584u);
}

// 原函式 3327
void actions3327(U32 arg1, U32 arg2) {
    arg1 = arg1 + 8u;
    recordwriters1848(arg2, arg1, arg1);
}

// 原函式 3338
void actions3338(U32 arg1, U32 arg2, F64 arg3) {
    recordwriters1368(arg1, (arg2 + 8u), arg3);
}

// 原函式 3343
void actions3343(U32 arg1, U32 arg2) {
    arg1 = arg1 + 8u;
    recordwriters1850(arg2, arg1, arg1);
}

// 原函式 3353
void actions3353(U32 arg1, U32 arg2) {
    arg1 = arg1 + 8u;
    recordwriters1852(arg2, arg1, arg1);
}

// 原函式 3358
void actions3358(U32 arg1, U32 arg2, F64 arg3) {
    recordwriters1368(arg1, arg2, arg3);
}

// 原函式 3452
void actions3452(U32 input) {
    U32 word0;
    word0 = owners420(6561864u);
}

// 原函式 3500
void actions3500(U32 input) {
    U32 word0;
    word0 = owners370(4649576u);
}

// 原函式 3553
void actions3553(U32 input) {
    U32 word0;
    word0 = owners370(5984072u);
}

// 原函式 3555
void actions3555(U32 input) {
    U32 word0;
    word0 = owners370(5219112u);
}

// 原函式 3557
void actions3557(U32 input) {
    U32 word0;
    word0 = owners370(5218424u);
}

// 原函式 3559
void actions3559(U32 input) {
    U32 word0;
    word0 = owners370(5217736u);
}

// 原函式 3563
void actions3563(U32 input) {
    U32 word0;
    word0 = owners370(5211560u);
}

// 原函式 3570
void actions3570(U32 input) {
    U32 word0;
    word0 = owners370(5209888u);
}

// 原函式 3571
void actions3571(U32 input) {
    U32 word0;
    word0 = owners370(5209248u);
}

// 原函式 3580
void actions3580(U32 input) {
    U32 word0;
    word0 = owners370(5208104u);
    word0 = owners370(5207472u);
    word0 = owners370(5206840u);
    word0 = owners370(5206208u);
    word0 = owners370(5205576u);
    word0 = owners370(5204944u);
    word0 = owners370(5204312u);
    word0 = owners370(5203680u);
    word0 = owners370(5203048u);
    word0 = owners370(5202416u);
    word0 = owners370(5201784u);
    word0 = owners370(5201152u);
    word0 = owners370(5200520u);
    word0 = owners370(5199888u);
    word0 = owners370(5199256u);
    word0 = owners370(5198624u);
    word0 = owners370(5197992u);
    word0 = owners370(5197360u);
    word0 = owners370(5196728u);
    word0 = owners370(5196096u);
}

// 原函式 3587
void actions3587(U32 input) {
    U32 word0;
    word0 = owners370(5473672u);
}

// 原函式 3592
void actions3592(U32 input) {
    U32 word0;
    word0 = owners370(5472912u);
}

// 原函式 3594
void actions3594(U32 input) {
    U32 word0;
    word0 = owners370(5472224u);
}

// 原函式 3596
void actions3596(U32 input) {
    U32 word0;
    word0 = owners370(5471536u);
}

// 原函式 3600
void actions3600(U32 input) {
    U32 word0;
    word0 = owners370(6303304u);
}

// 原函式 3604
void actions3604(U32 input) {
    U32 word0;
    word0 = owners370(5220912u);
}

// 原函式 3609
void actions3609(U32 input) {
    U32 word0;
    word0 = owners370(5219784u);
}

// 原函式 3612
void actions3612(U32 arg1, U32 arg2, U32 arg3) {
    browserhooks1975(arg1, (arg2 + 8u), arg3);
}

// 原函式 3619
void actions3619(U32 arg1, U32 arg2, U32 arg3) {
    recordwriters1977(arg1, (arg2 + 8u), arg3);
}

// 原函式 3666
void actions3666(U32 arg1, U32 arg2, U32 arg3) {
    recordwriters2005(arg1, (arg2 + 8u), arg3);
}

// 原函式 3671
void actions3671(U32 input) {
    U32 word0;
    word0 = browserhooks967(5324600u);
}

// 原函式 3675
void actions3675(U32 arg1, U32 arg2, U32 arg3) {
    buffers2012(arg1, (arg2 + 8u), arg3);
}

// 原函式 3725
void actions3725(U32 input) {
    U32 word0;
    word0 = owners370(6562448u);
}

// 原函式 3732
void actions3732(U32 input) {
    U32 word0;
    word0 = browserhooks398(6490504u);
}

// 原函式 3733
void actions3733(U32 input) {
    U32 word0;
    word0 = owners370(6489600u);
}

// 原函式 3743
void actions3743(U32 arg1, U32 arg2, U32 arg3) {
    recordwriters2100(arg1, (arg2 + 8u), arg3);
}

// 原函式 3751
void actions3751(U32 arg1, U32 arg2, U32 arg3) {
    recordwriters2111(arg1, (arg2 + 8u), arg3);
}

// 原函式 3773
void actions3773(U32 arg1, U32 arg2, U32 arg3) {
    buffers2126(arg1, (arg2 + 8u), arg3);
}

// 原函式 3781
void actions3781(U32 input) {
    indirect2143((input + 12u));
}

// 原函式 3808
void actions3808(U32 arg1, U32 arg2, U32 arg3) {
    buffers2161(arg1, (arg2 + 8u), arg3);
}

// 原函式 3829
void actions3829(U32 input) {
    owners1206(5369728u);
    owners1206(5359048u);
}

// 原函式 3831
void actions3831(U32 input) {
    U32 word0;
    indirect756(5357864u);
    word0 = owners370(5357224u);
    word0 = owners370(5356544u);
}

// 原函式 3832
void actions3832(U32 input) {
    U32 word0;
    indirect757(5355448u);
    word0 = owners370(5354808u);
    word0 = owners370(5354128u);
}

// 原函式 3833
void actions3833(U32 input) {
    U32 word0;
    indirect758(5351080u);
    word0 = owners370(5350440u);
    word0 = owners370(5349760u);
}

// 原函式 3856
void actions3856(U32 arg1, U32 arg2, U32 arg3) {
    buffers2197(arg1, (arg2 + 4u), arg3);
}

// 原函式 3866
void actions3866(U32 input) {
    U32 word0;
    word0 = owners370(5732288u);
}

// 原函式 3870
void actions3870(U32 input) {
    U32 word0;
    word0 = owners370(6235184u);
}

// 原函式 3884
void actions3884(U32 input) {
    U32 word0;
    word0 = owners370(5307968u);
}

// 原函式 3891
void actions3891(U32 input) {
    U32 word0;
    word0 = owners370(5692328u);
}

// 原函式 3893
void actions3893(U32 input) {
    U32 word0;
    word0 = owners370(5691504u);
}

// 原函式 3901
void actions3901(U32 input) {
    U32 word0;
    word0 = browserhooks967(5669072u);
}

// 原函式 3902
void actions3902(U32 input) {
    U32 word0;
    word0 = owners370(4662192u);
}

// 原函式 3905
void actions3905(U32 input) {
    U32 word0;
    word0 = owners370(4661400u);
}

// 原函式 3906
void actions3906(U32 input) {
    indirect1054(4656704u);
}

// 原函式 3911
void actions3911(U32 input) {
    U32 word0;
    word0 = owners370(5702928u);
}

// 原函式 3917
void actions3917(U32 input) {
    U32 word0;
    word0 = owners370(5455752u);
}

// 原函式 3919
void actions3919(U32 input) {
    browserhooks973(5469576u);
}

// 原函式 3923
void actions3923(U32 input) {
    browserhooks973(5457448u);
}

// 原函式 3926
void actions3926(U32 input) {
    U32 word0;
    word0 = owners370(5662560u);
}

// 原函式 3937
void actions3937(U32 input) {
    U32 word0;
    word0 = owners370(6486480u);
}

// 原函式 3964
void actions3964(U32 input) {
    U32 word0;
    word0 = owners370(5776024u);
}

// 原函式 3967
void actions3967(U32 input) {
    U32 word0;
    word0 = owners370(6556024u);
}

// 原函式 3986
void actions3986(U32 input) {
    U32 word0;
    word0 = browserhooks398(5402592u);
    word0 = browserhooks398(5402560u);
    word0 = browserhooks398(5402528u);
    word0 = browserhooks398(5402496u);
    word0 = browserhooks398(5402464u);
    word0 = browserhooks398(5402432u);
    word0 = browserhooks398(5402400u);
    word0 = browserhooks398(5402368u);
}

// 原函式 4006
void actions4006(U32 arg1, U32 arg2, U32 arg3) {
    indirect2267(arg1, (arg2 + 4u), arg3);
}

// 原函式 4007
void actions4007(U32 input) {
    U32 word0;
    word0 = owners370(4648024u);
}

// 原函式 4008
void actions4008(U32 input) {
    U32 word0;
    word0 = owners370(4647248u);
}

// 原函式 4013
void actions4013(U32 input) {
    U32 word0;
    word0 = indirect737(5402628u);
}

// 原函式 4480
void actions4480(U32 input) {
    U32 word0;
    word0 = indirect737(5634544u);
}

// 原函式 5139
void actions5139(U32 input) {
    printline(378196u);
}

// 原函式 5142
void actions5142(U32 input) {
    printline(427399u);
}

// 原函式 5153
void actions5153(U32 arg1, U32 arg2, U32 arg3) {
    recordwriters2295(arg1, (arg2 + 8u), arg3);
}

// 原函式 5168
void actions5168(U32 input) {
    indirect2297(input);
}

// 原函式 5195
void actions5195(U32 input) {
    U32 word0;
    word0 = owners370(6238104u);
}

// 原函式 5197
void actions5197(U32 input) {
    U32 word0;
    word0 = owners370(6237416u);
}

// 原函式 5200
void actions5200(U32 input) {
    U32 word0;
    word0 = owners370(6236672u);
}

// 原函式 5204
void actions5204(U32 arg1, U32 arg2, U32 arg3) {
    recordwriters2305(arg1, (arg2 + 4u), arg3);
}

// 原函式 5217
void actions5217(U32 input) {
    U32 word0;
    word0 = owners370(6262184u);
}

// 原函式 5219
void actions5219(U32 input) {
    U32 word0;
    word0 = owners370(6261496u);
}

// 原函式 5222
void actions5222(U32 input) {
    U32 word0;
    word0 = owners370(6260752u);
}

// 原函式 5226
void actions5226(U32 arg1, U32 arg2, U32 arg3) {
    recordwriters2310(arg1, (arg2 + 4u), arg3);
}

// 原函式 5245
void actions5245(U32 input) {
    U32 word0;
    word0 = owners370(6276384u);
}

// 原函式 5246
void actions5246(U32 input) {
    U32 word0;
    word0 = owners370(6275744u);
}

// 原函式 5250
void actions5250(U32 input) {
    U32 word0;
    word0 = owners370(6273808u);
}

// 原函式 5252
void actions5252(U32 input) {
    U32 word0;
    word0 = owners370(6273120u);
    word0 = owners370(6272488u);
    word0 = owners370(6271856u);
    word0 = owners370(6271224u);
    word0 = owners370(6270592u);
}

// 原函式 5256
void actions5256(U32 input) {
    U32 word0;
    word0 = browserhooks967(6268224u);
}

// 原函式 5257
void actions5257(U32 input) {
    U32 word0;
    word0 = owners370(6267584u);
    word0 = owners370(6266952u);
    word0 = owners370(6266320u);
    word0 = owners370(6265688u);
    word0 = owners370(6265056u);
}

// 原函式 5280
void actions5280(U32 input) {
    U32 word0;
    word0 = owners370(6376912u);
}

// 原函式 5282
void actions5282(U32 input) {
    U32 word0;
    word0 = owners370(6376224u);
}

// 原函式 5285
void actions5285(U32 input) {
    U32 word0;
    word0 = owners370(6375392u);
    word0 = owners370(6374760u);
    word0 = owners370(6374128u);
    word0 = owners370(6373496u);
    word0 = owners370(6372864u);
}

// 原函式 5289
void actions5289(U32 input) {
    indirect780((input + 8u));
}

// 原函式 5290
void actions5290(U32 arg1, U32 arg2) {
    petals2329((arg1 + 8u), arg2);
}

// 原函式 5298
void actions5298(U32 arg1, U32 arg2, U32 arg3) {
    recordwriters2341(arg1, (arg2 + 4u), arg3);
}

// 原函式 5339
void actions5339(U32 input) {
    U32 word0;
    word0 = indirect737(5704536u);
}

// 原函式 5340
void actions5340(U32 input) {
    U32 word0;
    word0 = indirect737(5338616u);
}

// 原函式 5341
void actions5341(U32 input) {
    U32 word0;
    word0 = indirect737(5221800u);
}

// 原函式 5342
void actions5342(U32 input) {
    U32 word0;
    word0 = indirect737(4643600u);
}

// 原函式 5355
void actions5355(U32 input) {
    U32 word0;
    word0 = browserhooks398(6256128u);
    word0 = browserhooks398(6256096u);
    word0 = browserhooks398(6256064u);
    word0 = browserhooks398(6256032u);
    word0 = browserhooks398(6256000u);
    word0 = browserhooks398(6255968u);
    word0 = browserhooks398(6255936u);
    word0 = browserhooks398(6255904u);
    word0 = browserhooks398(6255872u);
    word0 = browserhooks398(6255840u);
}

// 原函式 5360
void actions5360(U32 input) {
    U32 word0;
    word0 = browserhooks398(6553380u);
}

// 原函式 5379
void actions5379(U32 input) {
    U32 word0;
    word0 = browserhooks398(5442784u);
    word0 = browserhooks398(5442752u);
    word0 = browserhooks398(5442720u);
}

// 原函式 5429
void actions5429(U32 input) {
    browserhooks973(5320784u);
}

// 原函式 5430
void actions5430(U32 input) {
    browserhooks973(5319160u);
}

// 原函式 5431
void actions5431(U32 input) {
    browserhooks973(5317472u);
}

// 原函式 5438
void actions5438(U32 input) {
    browserhooks973(5315848u);
}

// 原函式 5439
void actions5439(U32 input) {
    U32 word0;
    word0 = owners370(6259520u);
}

// 原函式 5444
void actions5444(U32 arg1, U32 arg2, U32 arg3) {
    recordwriters2428(arg1, (arg2 + 4u), arg3);
}

// 原函式 5454
void actions5454(U32 input) {
    U32 word0;
    word0 = browserhooks398(5586400u);
    word0 = browserhooks398(5586368u);
    word0 = browserhooks398(5586336u);
    word0 = browserhooks398(5586304u);
    word0 = browserhooks398(5586272u);
    word0 = browserhooks398(5586240u);
    word0 = browserhooks398(5586208u);
    word0 = browserhooks398(5586176u);
    word0 = browserhooks398(5586144u);
    word0 = browserhooks398(5586112u);
    word0 = browserhooks398(5586080u);
    word0 = browserhooks398(5586048u);
    word0 = browserhooks398(5586016u);
    word0 = browserhooks398(5585984u);
    word0 = browserhooks398(5585952u);
    word0 = browserhooks398(5585920u);
    word0 = browserhooks398(5585888u);
    word0 = browserhooks398(5585856u);
    word0 = browserhooks398(5585824u);
    word0 = browserhooks398(5585792u);
    word0 = browserhooks398(5585760u);
    word0 = browserhooks398(5585728u);
    word0 = browserhooks398(5585696u);
    word0 = browserhooks398(5585664u);
    word0 = browserhooks398(5585632u);
    word0 = browserhooks398(5585600u);
    word0 = browserhooks398(5585568u);
    word0 = browserhooks398(5585536u);
    word0 = browserhooks398(5585504u);
    word0 = browserhooks398(5585472u);
    word0 = browserhooks398(5585440u);
    word0 = browserhooks398(5585408u);
    word0 = browserhooks398(5585376u);
    word0 = browserhooks398(5585344u);
    word0 = browserhooks398(5585312u);
    word0 = browserhooks398(5585280u);
    word0 = browserhooks398(5585248u);
    word0 = browserhooks398(5585216u);
    word0 = browserhooks398(5585184u);
    word0 = browserhooks398(5585152u);
    word0 = browserhooks398(5585120u);
    word0 = browserhooks398(5585088u);
    word0 = browserhooks398(5585056u);
    word0 = browserhooks398(5585024u);
    word0 = browserhooks398(5584992u);
    word0 = browserhooks398(5584960u);
    word0 = browserhooks398(5584928u);
    word0 = browserhooks398(5584896u);
    word0 = browserhooks398(5584864u);
    word0 = browserhooks398(5584832u);
    word0 = browserhooks398(5584800u);
    word0 = browserhooks398(5584768u);
    word0 = browserhooks398(5584736u);
    word0 = browserhooks398(5584704u);
    word0 = browserhooks398(5584672u);
    word0 = browserhooks398(5584640u);
    word0 = browserhooks398(5584608u);
    word0 = browserhooks398(5584576u);
    word0 = browserhooks398(5584544u);
    word0 = browserhooks398(5584512u);
    word0 = browserhooks398(5584480u);
    word0 = browserhooks398(5584448u);
    word0 = browserhooks398(5584416u);
    word0 = browserhooks398(5584384u);
    word0 = browserhooks398(5584352u);
    word0 = browserhooks398(5584320u);
    word0 = browserhooks398(5584288u);
    word0 = browserhooks398(5584256u);
    word0 = browserhooks398(5584224u);
    word0 = browserhooks398(5584192u);
    word0 = browserhooks398(5584160u);
    word0 = browserhooks398(5584128u);
    word0 = browserhooks398(5584096u);
    word0 = browserhooks398(5584064u);
    word0 = browserhooks398(5584032u);
    word0 = browserhooks398(5584000u);
    word0 = browserhooks398(5583968u);
    word0 = browserhooks398(5583936u);
    word0 = browserhooks398(5583904u);
    word0 = browserhooks398(5583872u);
    word0 = browserhooks398(5583840u);
    word0 = browserhooks398(5583808u);
    word0 = browserhooks398(5583776u);
    word0 = browserhooks398(5583744u);
    word0 = browserhooks398(5583712u);
}

// 原函式 5455
void actions5455(U32 input) {
    U32 word0;
    word0 = browserhooks398(5583664u);
    word0 = browserhooks398(5583632u);
    word0 = browserhooks398(5583600u);
    word0 = browserhooks398(5583568u);
    word0 = browserhooks398(5583536u);
    word0 = browserhooks398(5583504u);
    word0 = browserhooks398(5583472u);
    word0 = browserhooks398(5583440u);
    word0 = browserhooks398(5583408u);
    word0 = browserhooks398(5583376u);
    word0 = browserhooks398(5583344u);
    word0 = browserhooks398(5583312u);
}

// 原函式 6232
void actions6232(U32 input) {
    U32 word0;
    word0 = browserhooks398(5451984u);
}

// 原函式 7022
void actions7022(U32 input) {
    U32 word0;
    word0 = browserhooks398(5635072u);
    word0 = browserhooks398(5635040u);
    word0 = browserhooks398(5635008u);
    word0 = browserhooks398(5634976u);
    word0 = browserhooks398(5634944u);
    word0 = browserhooks398(5634912u);
    word0 = browserhooks398(5634880u);
    word0 = browserhooks398(5634848u);
    word0 = browserhooks398(5634816u);
    word0 = browserhooks398(5634784u);
    word0 = browserhooks398(5634752u);
    word0 = browserhooks398(5634720u);
}

// 原函式 7024
void actions7024(U32 input) {
    U32 word0;
    word0 = owners370(6369688u);
}

// 原函式 7026
void actions7026(U32 input) {
    U32 word0;
    word0 = owners370(6369000u);
}

// 原函式 7029
void actions7029(U32 input) {
    U32 word0;
    word0 = owners370(6368240u);
    word0 = owners370(6367608u);
    word0 = owners370(6366976u);
    word0 = owners370(6366344u);
    word0 = owners370(6365712u);
}

// 原函式 7034
void actions7034(U32 arg1, U32 arg2, U32 arg3) {
    recordwriters2471(arg1, (arg2 + 4u), arg3);
}

// 原函式 7070
void actions7070(U32 input) {
    U32 word0;
    word0 = browserhooks398(5715820u);
}

// 原函式 7071
void actions7071(U32 input) {
    U32 word0;
    word0 = browserhooks398(5716180u);
}

// 原函式 7073
void actions7073(U32 input) {
    U32 word0;
    word0 = browserhooks398(5716144u);
}

// 原函式 7075
void actions7075(U32 input) {
    U32 word0;
    word0 = browserhooks398(5716108u);
}

// 原函式 7077
void actions7077(U32 input) {
    U32 word0;
    word0 = browserhooks398(5716072u);
}

// 原函式 7079
void actions7079(U32 input) {
    U32 word0;
    word0 = browserhooks398(5716036u);
}

// 原函式 7081
void actions7081(U32 input) {
    U32 word0;
    word0 = browserhooks398(5716000u);
}

// 原函式 7083
void actions7083(U32 input) {
    U32 word0;
    word0 = browserhooks398(5715964u);
}

// 原函式 7085
void actions7085(U32 input) {
    U32 word0;
    word0 = browserhooks398(5715928u);
}

// 原函式 7087
void actions7087(U32 input) {
    U32 word0;
    word0 = browserhooks398(5715892u);
}

// 原函式 7089
void actions7089(U32 input) {
    U32 word0;
    word0 = browserhooks398(5715748u);
}

// 原函式 7091
void actions7091(U32 input) {
    U32 word0;
    word0 = browserhooks398(5715712u);
}

// 原函式 7093
void actions7093(U32 input) {
    U32 word0;
    word0 = browserhooks398(5715676u);
}

// 原函式 7095
void actions7095(U32 input) {
    U32 word0;
    word0 = browserhooks398(5715640u);
}

// 原函式 7096
void actions7096(U32 input) {
    U32 word0;
    word0 = browserhooks398(5715856u);
}

// 原函式 7098
void actions7098(U32 input) {
    U32 word0;
    word0 = browserhooks398(5715784u);
}

// 原函式 7137
void actions7137(U32 arg1, U32 arg2, F32 arg3, U32 arg4, U32 arg5) {
}

// 原函式 7182
void actions7182(U32 input) {
    U32 word0;
    word0 = owners985(5990468u);
}

// 原函式 7188
void actions7188(U32 input) {
    U32 word0;
    word0 = owners985(4655764u);
}

// 原函式 7209
void actions7209(U32 input) {
    U32 word0;
    word0 = owners985(5990360u);
}

// 原函式 7220
void actions7220(U32 input) {
    U32 word0;
    word0 = owners985(4655656u);
}

// 原函式 7272
void actions7272(U32 input) {
    U32 word0;
    word0 = owners370(5983344u);
}
