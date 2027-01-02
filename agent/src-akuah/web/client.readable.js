null;

var k;

k || (k = typeof Module !== "undefined" ? Module : {});

(function(E) {
    function Zb(a, b, c, d) {
        a || (a = this);
        this.parent = a;
        this.Sg = a.Sg;
        this.yi = null;
        this.id = g.em++;
        this.name = b;
        this.mode = c;
        this.Lg = {};
        this.Og = {};
        this.Ci = d;
    }
    function R(a) {
        return "string" != typeof a ? 0 : Aa(a);
    }
    function Gd() {
        window.onbeforeunload = null;
        location.reload(!0);
    }
    function $b(a, b) {
        rb += b;
        10485760 < rb && (rb = 0, ac = new TextDecoder("utf8"));
        return ac.decode(P.subarray(a, a + b));
    }
    function Hd(a, b) {
        function c() {
            return P[a++];
        }
        function d() {
            let F = P[a] | P[a + 1] << 8 | P[a + 2] << 16 | P[a + 3] << 24;
            a += 4;
            return F;
        }
        function e() {
            let F = v.getInt32(a - q, !0);
            a += 4;
            return F;
        }
        function f() {
            let F = v.getFloat32(a - q, !0);
            a += 4;
            return F;
        }
        function h() {
            let F = a;
            for (;0 != P[F]; ) F++;
            let G = $b(a, F - a);
            a = F + 1;
            return G;
        }
        function n(F) {
            let G = a;
            a += F;
            return new Uint8Array(P.buffer, G, F);
        }
        const q = a, t = a + b, v = new DataView(P.buffer, a, b);
        let A = -1;
        for (;!(a >= t); ) {
            let F = c();
            switch (F) {
              case 0:
                let G = d(), I = d(), S = d(), B = c(), M;
                B & 4 ? M = new OffscreenCanvas(I, S) : (M = document.createElement("canvas"), M.width = I, 
                M.height = S);
                const W = M.getContext("2d", {
                    storage: B & 1 ? "discardable" : "persistent",
                    alpha: !!(B & 2),
                    willReadFrequently: !1
                });
                x[G] = W;
                M.oncontextlost = function() {
                    Ya();
                    x[G] == W && bc(G);
                };
                M.oncontextrestored = function() {
                    Ya();
                    x[G] == W && cc(G);
                };
                break;

              case 1:
                let ha = d(), T = x[ha].canvas;
                T.oncontextlost = null;
                T.oncontextrestored = null;
                T.width = 0;
                T.height = 0;
                x[ha] = null;
                break;

              case 2:
                let sb = d(), va = c();
                x[sb].direction = va ? "ltr" : "rtl";
                break;

              case 3:
                x[d()].save();
                break;

              case 4:
                x[d()].restore();
                break;

              case 5:
                x[d()].setTransform(1, 0, 0, 1, 0, 0);
                break;

              case 6:
                let Id = d(), Jd = f(), Kd = f(), Ld = f(), Md = f(), Nd = f(), Od = f();
                x[Id].setTransform(Jd, Kd, Ld, Md, Nd, Od);
                break;

              case 7:
                let Pd = d(), Qd = d(), Rd = d();
                var D = x[Pd].canvas;
                D.width = Qd;
                D.height = Rd;
                break;

              case 8:
                x[d()].fill();
                break;

              case 9:
                x[d()].stroke();
                break;

              case 10:
                let Sd = d(), Td = d(), Ud = c();
                x[Sd].fill(ma[Td], Ud & 1 ? "nonzero" : "evenodd");
                break;

              case 11:
                let Vd = d(), Wd = d();
                x[Vd].stroke(ma[Wd]);
                break;

              case 12:
                x[d()].clip();
                break;

              case 13:
                let Xd = d(), Yd = d();
                x[Xd].clip(ma[Yd]);
                break;

              case 14:
                x[d()].beginPath();
                break;

              case 15:
                x[d()].closePath();
                break;

              case 16:
                let Zd = d(), $d = f(), ae = f(), be = f(), ce = f();
                x[Zd].rect($d, ae, be, ce);
                break;

              case 17:
                let de = d(), dc = x[de], ec = dc.canvas;
                dc.clearRect(0, 0, ec.width, ec.height);
                break;

              case 18:
                let ee = d(), fe = f(), ge = f(), he = f(), ie = f();
                x[ee].clearRect(fe, ge, he, ie);
                break;

              case 19:
                let je = d(), ke = f(), le = f(), me = f(), ne = f();
                x[je].fillRect(ke, le, me, ne);
                break;

              case 20:
                let oe = d(), pe = f(), qe = f(), re = f(), se = f();
                x[oe].strokeRect(pe, qe, re, se);
                break;

              case 21:
                let te = d(), fc = c(), gc = c(), hc = c();
                x[te].fillStyle = String.fromCharCode(35, aa(fc >> 4 & 15), aa(fc & 15), aa(gc >> 4 & 15), aa(gc & 15), aa(hc >> 4 & 15), aa(hc & 15));
                break;

              case 22:
                let ue = d(), ic = c(), jc = c(), kc = c();
                x[ue].strokeStyle = String.fromCharCode(35, aa(ic >> 4 & 15), aa(ic & 15), aa(jc >> 4 & 15), aa(jc & 15), aa(kc >> 4 & 15), aa(kc & 15));
                break;

              case 23:
                let ve = d(), we = d();
                x[ve].fillStyle = ta[we];
                break;

              case 24:
                let xe = d(), ye = d();
                x[xe].strokeStyle = ta[ye];
                break;

              case 25:
                let ze = d(), Ae = f();
                x[ze].globalAlpha = Ae;
                break;

              case 26:
                let Be = d(), Ce = f(), De = f();
                x[Be].moveTo(Ce, De);
                break;

              case 27:
                let Ee = d(), Fe = f(), Ge = f();
                x[Ee].lineTo(Fe, Ge);
                break;

              case 28:
                let He = d(), Ie = f(), Je = f(), Ke = f(), Le = f();
                x[He].quadraticCurveTo(Ie, Je, Ke, Le);
                break;

              case 29:
                let Me = d(), Ne = f(), Oe = f(), Pe = f(), Qe = f(), Re = f(), Se = f();
                x[Me].bezierCurveTo(Ne, Oe, Pe, Qe, Re, Se);
                break;

              case 30:
                let Te = d(), Ue = f(), Ve = f(), We = f(), Xe = f(), Ye = f(), Ze = f(), $e = f(), af = f();
                Ia[0] = Ye;
                Ia[1] = Ze;
                Ia[2] = $e;
                Ia[3] = af;
                x[Te].roundRect(Ue, Ve, We, Xe, Ia);
                break;

              case 31:
                let bf = d(), cf = f(), df = f(), ef = f(), ff = f(), gf = f(), hf = c();
                x[bf].arc(cf, df, ef, ff, gf, !!(hf & 1));
                break;

              case 32:
                let jf = d(), kf = f(), lf = f(), mf = f(), nf = f(), of = f(), pf = f(), qf = f(), rf = c();
                x[jf].ellipse(kf, lf, mf, nf, of, pf, qf, !!(rf & 1));
                break;

              case 33:
                let sf = d(), tf = f();
                x[sf].lineWidth = tf;
                break;

              case 34:
                let uf = d(), vf = d(), wf = f(), xf = f();
                x[uf].drawImage(x[vf].canvas, wf, xf);
                break;

              case 35:
                let yf = d(), zf = d(), Af = f(), Bf = f(), Cf = f(), Df = f();
                x[yf].drawImage(x[zf].canvas, Af, Bf, Cf, Df);
                break;

              case 36:
                let Ef = d(), Ff = d(), Gf = f(), Hf = f(), If = f(), Jf = f(), Kf = f(), Lf = f(), Mf = f(), Nf = f();
                x[Ef].drawImage(x[Ff].canvas, Gf, Hf, If, Jf, Kf, Lf, Mf, Nf);
                break;

              case 37:
                let Of = d(), Pf = d(), Qf = f(), Rf = f();
                x[Of].drawImage(wa[Pf], Qf, Rf);
                break;

              case 38:
                let Sf = d(), Tf = d(), Uf = f(), Vf = f(), Wf = f(), Xf = f();
                x[Sf].drawImage(wa[Tf], Uf, Vf, Wf, Xf);
                break;

              case 39:
                let Yf = d(), Zf = d(), $f = f(), ag = f(), bg = f(), cg = f(), dg = f(), eg = f(), fg = f(), gg = f();
                x[Yf].drawImage(wa[Zf], $f, ag, bg, cg, dg, eg, fg, gg);
                break;

              case 40:
                let hg = d(), ig = f(), jg = f(), kg = h();
                x[hg].fillText(kg, ig, jg);
                break;

              case 41:
                let lg = d(), mg = f(), ng = f(), og = h();
                x[lg].strokeText(og, mg, ng);
                break;

              case 42:
                let pg = d(), qg = f();
                x[pg].font = "700 " + (2048 * qg | 0) / 2048 + "px Game, Microsoft YaHei, sans-serif";
                break;

              case 43:
                let tb = d();
                switch (c()) {
                  default:
                  case 0:
                    x[tb].textAlign = "left";
                    break;

                  case 1:
                    x[tb].textAlign = "center";
                    break;

                  case 2:
                    x[tb].textAlign = "right";
                }
                break;

              case 44:
                let ub = d();
                switch (c()) {
                  case 0:
                    x[ub].lineCap = "butt";
                    break;

                  case 1:
                    x[ub].lineCap = "round";
                    break;

                  case 2:
                    x[ub].lineCap = "square";
                }
                break;

              case 45:
                let vb = d();
                switch (c()) {
                  case 0:
                    x[vb].lineJoin = "miter";
                    break;

                  case 1:
                    x[vb].lineJoin = "round";
                    break;

                  case 2:
                    x[vb].lineJoin = "bevel";
                }
                break;

              case 46:
                let rg = d(), sg = f();
                x[rg].miterLimit = sg;
                break;

              case 47:
                let tg = d(), ug = f(), vg = f();
                wb[0] = ug;
                wb[1] = vg;
                x[tg].setLineDash(wb);
                break;

              case 48:
                let wg = d();
                x[wg].setLineDash(xg);
                break;

              case 49:
                let yg = d(), zg = f();
                x[yg].lineDashOffset = zg;
                break;

              case 50:
                let da = d();
                switch (c()) {
                  case 0:
                    x[da].globalCompositeOperation = "source-over";
                    break;

                  case 1:
                    x[da].globalCompositeOperation = "source-in";
                    break;

                  case 2:
                    x[da].globalCompositeOperation = "source-atop";
                    break;

                  case 3:
                    x[da].globalCompositeOperation = "destination-over";
                    break;

                  case 4:
                    x[da].globalCompositeOperation = "destination-in";
                    break;

                  case 5:
                    x[da].globalCompositeOperation = "destination-out";
                    break;

                  case 6:
                    x[da].globalCompositeOperation = "screen";
                    break;

                  case 7:
                    x[da].globalCompositeOperation = "copy";
                    break;

                  case 8:
                    x[da].globalCompositeOperation = "difference";
                    break;

                  case 9:
                    x[da].globalCompositeOperation = "lighter";
                    break;

                  case 10:
                    x[da].globalCompositeOperation = "multiply";
                    break;

                  case 11:
                    x[da].globalCompositeOperation = "saturation";
                    break;

                  case 12:
                    x[da].globalCompositeOperation = "hue";
                    break;

                  case 13:
                    x[da].globalCompositeOperation = "overlay";
                    break;

                  case 14:
                    x[da].globalCompositeOperation = "darken";
                    break;

                  case 15:
                    x[da].globalCompositeOperation = "hard-light";
                    break;

                  case 16:
                    x[da].globalCompositeOperation = "soft-light";
                }
                break;

              case 51:
                let Ag = d(), lc = d(), mc = d(), Bg = e(), Cg = e(), Dg = a, nc = 4 * lc * mc;
                a += nc;
                x[Ag].putImageData(new ImageData(new Uint8ClampedArray(X.buffer, Dg, nc), lc, mc), Bg, Cg);
                break;

              case 52:
                let Eg = d(), Fg = c();
                x[Eg].imageSmoothingEnabled = !!Fg;
                break;

              case 53:
                let Gg = d(), oc = h(), Hg = c(), pc = document.getElementById(oc);
                if (!pc) throw Error("CanvasAllocFromElement: bad id " + oc);
                x[Gg] = pc.getContext("2d", {
                    alpha: !!Hg,
                    willReadFrequently: !1
                });
                break;

              case 54:
                d();
                let Ig = d(), Jg = d();
                x[Ig].createPattern(x[Jg].canvas, null);
                break;

              case 55:
                d();
                break;

              case 56:
                let Kg = d(), Lg = d(), Mg = f(), Ng = f(), Og = f(), Pg = f();
                ta[Kg] = x[Lg].createLinearGradient(Mg, Ng, Og, Pg);
                break;

              case 57:
                let Qg = d(), Rg = d(), Sg = f(), Tg = f(), Ug = f(), Vg = f(), Wg = f(), Xg = f();
                ta[Qg] = x[Rg].createRadialGradient(Sg, Tg, Ug, Vg, Wg, Xg);
                break;

              case 58:
                let Yg = d(), Zg = d(), $g = f(), ah = f(), bh = f();
                ta[Yg] = x[Zg].createConicGradient($g, ah, bh);
                break;

              case 59:
                let qc = d(), rc = f(), xb = c(), yb = c(), zb = c(), sc = c();
                255 == sc ? ta[qc].addColorStop(rc, String.fromCharCode(35, aa(xb >> 4 & 15), aa(xb & 15), aa(yb >> 4 & 15), aa(yb & 15), aa(zb >> 4 & 15), aa(zb & 15))) : ta[qc].addColorStop(rc, "rgba(" + xb + "," + yb + "," + zb + "," + sc / 255 + ")");
                break;

              case 60:
                ta[d()] = null;
                break;

              case 61:
                ma[d()] = new Path2D;
                break;

              case 62:
                ma[d()] = null;
                break;

              case 63:
                let ch = d(), dh = f(), eh = f();
                ma[ch].moveTo(dh, eh);
                break;

              case 64:
                let fh = d(), gh = f(), hh = f();
                ma[fh].lineTo(gh, hh);
                break;

              case 65:
                let ih = d(), jh = f(), kh = f(), lh = f(), mh = f();
                ma[ih].rect(jh, kh, lh, mh);
                break;

              case 66:
                let nh = d(), oh = f(), ph = f(), qh = f(), rh = f(), sh = f(), th = c();
                ma[nh].arc(oh, ph, qh, rh, sh, !!(th & 1));
                break;

              case 67:
                let uh = d(), vh = f(), wh = f(), xh = f(), yh = f(), zh = f(), Ah = f(), Bh = f(), Ch = c();
                ma[uh].ellipse(vh, wh, xh, yh, zh, Ah, Bh, !!(Ch & 1));
                break;

              case 68:
                let Dh = d(), Eh = f(), Fh = f(), Gh = f(), Hh = f();
                ma[Dh].quadraticCurveTo(Eh, Fh, Gh, Hh);
                break;

              case 69:
                let Ih = d(), Jh = f(), Kh = f(), Lh = f(), Mh = f(), Nh = f(), Oh = f();
                ma[Ih].bezierCurveTo(Jh, Kh, Lh, Mh, Nh, Oh);
                break;

              case 70:
                let Ph = d();
                ma[Ph].closePath();
                break;

              case 71:
                let Ab = d(), Bb = h(), Qh = d(), tc = n(Qh);
                var r = new Image;
                r.onload = function() {
                    Ya();
                    wa[Ab] == r && uc(Ab, r.width, r.height);
                };
                r.onerror = function() {
                    console.error("Failed to load image " + Bb);
                };
                if (0 == Bb.indexOf("static/")) {
                    var H = "application/octet-binary";
                    60 == tc[0] && (H = "image/svg+xml");
                    r.src = window.URL.createObjectURL(new Blob([ tc ], {
                        type: H
                    }));
                } else r.src = Bb;
                wa[Ab] = r;
                break;

              case 72:
                let vc = d(), Za = wa[vc];
                0 == Za.src.indexOf("blob:") && window.URL.revokeObjectURL(Za.src);
                Za.onload = null;
                Za.onerror = null;
                wa[vc] = null;
                break;

              case 73:
                x[d()].beginLayer();
                break;

              case 74:
                x[d()].endLayer();
                break;

              case 75:
                let wc = d(), xc = e(), yc = e(), Rh = d(), Sh = d(), ja = x[wc], Cb = document.createElement("canvas");
                Cb.width = Rh;
                Cb.height = Sh;
                let ea = Cb.getContext("2d");
                ea.direction = ja.direction;
                ea.fillStyle = ja.fillStyle;
                ea.strokeStyle = ja.strokeStyle;
                ea.lineWidth = ja.lineWidth;
                ea.lineCap = ja.lineCap;
                ea.lineJoin = ja.lineJoin;
                ea.miterLimit = ja.miterLimit;
                ea.font = ja.font;
                ea.textAlign = ja.textAlign;
                ea.setLineDash(ja.getLineDash());
                ea.lineDashOffset = ja.lineDashOffset;
                ea.imageSmoothingEnabled = ja.imageSmoothingEnabled;
                let Ba = ja.getTransform();
                ea.setTransform(Ba.a, Ba.b, Ba.c, Ba.d, Ba.e - xc, Ba.f - yc);
                ea.cp6LayerParent = ja;
                ea.cp6LayerX = xc;
                ea.cp6LayerY = yc;
                x[wc] = ea;
                break;

              case 76:
                let zc = d(), xa = x[zc], Ja = xa.cp6LayerParent;
                x[zc] = Ja;
                xa.cp6LayerParent = null;
                Ja.save();
                Ja.setTransform(1, 0, 0, 1, 0, 0);
                Ja.drawImage(xa.canvas, xa.cp6LayerX, xa.cp6LayerY);
                Ja.restore();
                xa.canvas.width = 0;
                xa.canvas.height = 0;
                break;

              default:
                throw Error("Bad cmd " + F + ", last cmd: " + A + ". Data: " + Th(P.slice(Math.max(q, a - 64), t)));
            }
            A = F;
        }
    }
    function Th(a) {
        let b = "";
        for (let c = 0; c < a.length; c++) {
            let d = a[c];
            0 < c && (b += " ");
            b += String.fromCharCode(aa(d >> 4 & 15), aa(d & 15));
        }
        return b;
    }
    function aa(a) {
        switch (a) {
          case 0:
            return 48;

          case 1:
            return 49;

          case 2:
            return 50;

          case 3:
            return 51;

          case 4:
            return 52;

          case 5:
            return 53;

          case 6:
            return 54;

          case 7:
            return 55;

          case 8:
            return 56;

          case 9:
            return 57;

          case 10:
            return 65;

          case 11:
            return 66;

          case 12:
            return 67;

          case 13:
            return 68;

          case 14:
            return 69;

          case 15:
            return 70;

          default:
            return 63;
        }
    }
    function Ac(a, b) {
        $a.font = "700 " + (2048 * b | 0) / 2048 + "px Game, Microsoft YaHei, sans-serif";
        return $a.measureText(a);
    }
    function Uh(a) {
        return k.locateFile ? k.locateFile(a, ya) : ya + a;
    }
    function Ca(a, b, c) {
        var d = b + c;
        for (c = b; a[c] && !(c >= d); ) ++c;
        if (16 < c - b && a.buffer && Bc) return Bc.decode(a.subarray(b, c));
        for (d = ""; b < c; ) {
            var e = a[b++];
            if (e & 128) {
                var f = a[b++] & 63;
                if (192 == (e & 224)) d += String.fromCharCode((e & 31) << 6 | f); else {
                    var h = a[b++] & 63;
                    e = 224 == (e & 240) ? (e & 15) << 12 | f << 6 | h : (e & 7) << 18 | f << 12 | h << 6 | a[b++] & 63;
                    65536 > e ? d += String.fromCharCode(e) : (e -= 65536, d += String.fromCharCode(55296 | e >> 10, 56320 | e & 1023));
                }
            } else d += String.fromCharCode(e);
        }
        return d;
    }
    function y(a, b) {
        return a ? Ca(P, a, b) : "";
    }
    function Ka(a, b, c, d) {
        if (!(0 < d)) return 0;
        var e = c;
        d = c + d - 1;
        for (var f = 0; f < a.length; ++f) {
            var h = a.charCodeAt(f);
            if (55296 <= h && 57343 >= h) {
                var n = a.charCodeAt(++f);
                h = 65536 + ((h & 1023) << 10) | n & 1023;
            }
            if (127 >= h) {
                if (c >= d) break;
                b[c++] = h;
            } else {
                if (2047 >= h) {
                    if (c + 1 >= d) break;
                    b[c++] = 192 | h >> 6;
                } else {
                    if (65535 >= h) {
                        if (c + 2 >= d) break;
                        b[c++] = 224 | h >> 12;
                    } else {
                        if (c + 3 >= d) break;
                        b[c++] = 240 | h >> 18;
                        b[c++] = 128 | h >> 12 & 63;
                    }
                    b[c++] = 128 | h >> 6 & 63;
                }
                b[c++] = 128 | h & 63;
            }
        }
        b[c] = 0;
        return c - e;
    }
    function Q(a, b, c) {
        return Ka(a, P, b, c);
    }
    function La(a) {
        for (var b = 0, c = 0; c < a.length; ++c) {
            var d = a.charCodeAt(c);
            127 >= d ? b++ : 2047 >= d ? b += 2 : 55296 <= d && 57343 >= d ? (b += 4, ++c) : b += 3;
        }
        return b;
    }
    function ab() {
        za++;
        k.monitorRunDependencies && k.monitorRunDependencies(za);
    }
    function Da() {
        za--;
        k.monitorRunDependencies && k.monitorRunDependencies(za);
        if (0 == za && (null !== Db && (clearInterval(Db), Db = null), Ma)) {
            var a = Ma;
            Ma = null;
            a();
        }
    }
    function ka(a) {
        if (k.onAbort) k.onAbort(a);
        a = "Aborted(" + a + ")";
        ia(a);
        Ea = !0;
        bb = 1;
        throw new WebAssembly.RuntimeError(a + ". Build with -sASSERTIONS for more info.");
    }
    function Cc(a) {
        return a.startsWith("data:application/octet-stream;base64,");
    }
    function Dc(a) {
        try {
            if (a == oa && Na) return new Uint8Array(Na);
            if (Ec) return Ec(a);
            throw "both async and sync fetching of the wasm failed";
        } catch (b) {
            ka(b);
        }
    }
    function Vh() {
        return Na || "function" != typeof fetch ? Promise.resolve().then(function() {
            return Dc(oa);
        }) : fetch(oa, {
            credentials: "same-origin"
        }).then(function(a) {
            if (!a.ok) throw "failed to load wasm binary file at '" + oa + "'";
            return a.arrayBuffer();
        }).catch(function() {
            return Dc(oa);
        });
    }
    function Fc(a) {
        this.name = "ExitStatus";
        this.message = "Program terminated with exit(" + a + ")";
        this.status = a;
    }
    function Wh(a, b, c) {
        a.addEventListener(b, c, {
            once: !0
        });
    }
    function Xh(a, b) {
        b || (b = [ document, document.getElementById("canvas") ]);
        [ "keydown", "mousedown", "touchstart" ].forEach(function(c) {
            b.forEach(function(d) {
                d && Wh(d, c, () => {
                    "suspended" === a.state && a.resume();
                });
            });
        });
    }
    function cb(a) {
        for (;0 < a.length; ) a.shift()(k);
    }
    function Gc(a) {
        var b = Hc();
        a = a();
        Ic(b);
        return a;
    }
    function Y(a) {
        var b = db[a];
        b || (a >= db.length && (db.length = a + 1), db[a] = b = Jc.get(a));
        return b;
    }
    function Eb(a, b, c) {
        a.includes("j") ? (a = k["dynCall_" + a], b = c && c.length ? a.apply(null, [ b ].concat(c)) : a.call(null, b)) : b = Y(b).apply(null, c);
        return b;
    }
    function Kc(a) {
        if (a instanceof Fc || "unwind" == a) return bb;
        Fb(1, a);
    }
    function Lc(a, b, c = "i8") {
        c.endsWith("*") && (c = "*");
        switch (c) {
          case "i1":
            X[a >> 0] = b;
            break;

          case "i8":
            X[a >> 0] = b;
            break;

          case "i16":
            Fa[a >> 1] = b;
            break;

          case "i32":
            m[a >> 2] = b;
            break;

          case "i64":
            Z = [ b >>> 0, (J = b, 1 <= +Math.abs(J) ? 0 < J ? (Math.min(+Math.floor(J / 4294967296), 4294967295) | 0) >>> 0 : ~~+Math.ceil((J - +(~~J >>> 0)) / 4294967296) >>> 0 : 0) ];
            m[a >> 2] = Z[0];
            m[a + 4 >> 2] = Z[1];
            break;

          case "float":
            L[a >> 2] = b;
            break;

          case "double":
            la[a >> 3] = b;
            break;

          case "*":
            C[a >> 2] = b;
            break;

          default:
            ka("invalid type for setValue: " + c);
        }
    }
    function Mc() {
        if ("object" == typeof crypto && "function" == typeof crypto.getRandomValues) {
            var a = new Uint8Array(1);
            return () => {
                crypto.getRandomValues(a);
                return a[0];
            };
        }
        return () => ka("randomDevice");
    }
    function Gb(a, b, c) {
        c = 0 < c ? c : La(a) + 1;
        c = Array(c);
        a = Ka(a, c, 0, c.length);
        b && (c.length = a);
        return c;
    }
    function Yh(a, b, c, d) {
        var e = d ? "" : "al " + a;
        Zh(a, f => {
            f || ka('Loading data file "' + a + '" failed (no arrayBuffer).');
            b(new Uint8Array(f));
            e && Da(e);
        }, () => {
            if (c) c(); else throw 'Loading data file "' + a + '" failed.';
        });
        e && ab(e);
    }
    function Oa(a, b) {
        u.Kg.gj = a;
        u.Kg.hj = b;
        if (!u.Kg.Xh) return 1;
        u.Kg.Uj || (u.Kg.Uj = !0);
        if (0 == a) u.Kg.Ih = function() {
            var d = Math.max(0, u.Kg.Am + b - Hb()) | 0;
            setTimeout(u.Kg.cj, d);
        }, u.Kg.method = "timeout"; else if (1 == a) u.Kg.Ih = function() {
            u.requestAnimationFrame(u.Kg.cj);
        }, u.Kg.method = "rAF"; else if (2 == a) {
            if ("undefined" == typeof setImmediate) {
                var c = [];
                addEventListener("message", d => {
                    if ("setimmediate" === d.data || "setimmediate" === d.data.target) d.stopPropagation(), 
                    c.shift()();
                }, !0);
                setImmediate = function(d) {
                    c.push(d);
                    postMessage("setimmediate", "*");
                };
            }
            u.Kg.Ih = function() {
                setImmediate(u.Kg.cj);
            };
            u.Kg.method = "immediate";
        }
        return 0;
    }
    function Nc(a) {
        bb = a;
        if (!$h) {
            if (k.onExit) k.onExit(a);
            Ea = !0;
        }
        Fb(a, new Fc(a));
    }
    function Oc(a) {
        bb = a;
        Nc(a);
    }
    function Pc(a, b, c, d, e) {
        !u.Kg.Xh || ka("emscripten_set_main_loop: there can only be one main loop function at once: call emscripten_cancel_main_loop to cancel the previous one before setting a new one with different parameters.");
        u.Kg.Xh = a;
        u.Kg.mj = d;
        var f = u.Kg.Wh;
        u.Kg.Uj = !1;
        u.Kg.cj = function() {
            if (!Ea) if (0 < u.Kg.Qk.length) {
                var h = Date.now(), n = u.Kg.Qk.shift();
                n.Xh(n.mj);
                if (u.Kg.Tj) {
                    var q = u.Kg.Tj, t = 0 == q % 1 ? q - 1 : Math.floor(q);
                    u.Kg.Tj = n.Pm ? t : (8 * q + (t + .5)) / 9;
                }
                Pa('main loop blocker "' + n.name + '" took ' + (Date.now() - h) + " ms");
                u.Kg.Hm();
                f < u.Kg.Wh || setTimeout(u.Kg.cj, 0);
            } else f < u.Kg.Wh || (u.Kg.qj = u.Kg.qj + 1 | 0, 1 == u.Kg.gj && 1 < u.Kg.hj && 0 != u.Kg.qj % u.Kg.hj ? u.Kg.Ih() : (0 == u.Kg.gj && (u.Kg.Am = Hb()), 
            u.Kg.tm(a), f < u.Kg.Wh || ("object" == typeof SDL && SDL.audio && SDL.audio.lm && SDL.audio.lm(), 
            u.Kg.Ih())));
        };
        e || (b && 0 < b ? Oa(0, 1e3 / b) : Oa(1, 1), u.Kg.Ih());
        if (c) throw "unwind";
    }
    function eb(a) {
        if (!Ea) try {
            a();
        } catch (b) {
            Kc(b);
        }
    }
    function Qc(a, b) {
        return setTimeout(function() {
            eb(a);
        }, b);
    }
    function Qa(a) {
        Qa.Wj || (Qa.Wj = {});
        Qa.Wj[a] || (Qa.Wj[a] = 1, ia(a));
    }
    function Aa(a) {
        var b = La(a) + 1, c = ba(b);
        c && Ka(a, X, c, b);
        return c;
    }
    function Rc(a, b) {
        Ib.length = 0;
        var c;
        for (b >>= 2; c = P[a++]; ) b += 105 != c & b, Ib.push(105 == c ? m[b] : la[b++ >> 1]), 
        ++b;
        return Ib;
    }
    function Sc(a, b, c) {
        b = Rc(b, c);
        return Tc[a].apply(null, b);
    }
    function fa(a) {
        a = 2 < a ? y(a) : a;
        return fb[a] || document.querySelector(a);
    }
    function Uc(a) {
        return Gc(function() {
            var b = Ga(8), c = b + 4, d = Ga(a.id.length + 1);
            Q(a.id, d, a.id.length + 1);
            if (d = fa(d)) m[b >> 2] = d.width, m[c >> 2] = d.height;
            return [ m[b >> 2], m[c >> 2] ];
        });
    }
    function Vc(a, b, c) {
        a = fa(a);
        if (!a) return -4;
        a.width = b;
        a.height = c;
        return 0;
    }
    function Wc(a, b, c) {
        a.Om ? Gc(function() {
            var d = Ga(a.id.length + 1);
            Q(a.id, d, a.id.length + 1);
            Vc(d, b, c);
        }) : (a.width = b, a.height = c);
    }
    function ai(a) {
        function b() {
            document.fullscreenElement || document.webkitFullscreenElement || document.msFullscreenElement || (document.removeEventListener("fullscreenchange", b), 
            document.removeEventListener("webkitfullscreenchange", b), Wc(a, d, e), a.style.width = f, 
            a.style.height = h, a.style.backgroundColor = n, q || (document.body.style.backgroundColor = "white"), 
            document.body.style.backgroundColor = q, a.style.paddingLeft = t, a.style.paddingRight = v, 
            a.style.paddingTop = A, a.style.paddingBottom = D, a.style.marginLeft = r, a.style.marginRight = H, 
            a.style.marginTop = F, a.style.marginBottom = G, document.body.style.margin = I, 
            document.documentElement.style.overflow = S, document.body.scroll = B, a.style.Hh = M, 
            a.mi && a.mi.Dh.viewport(0, 0, d, e), gb.Mi && Y(gb.Mi)(37, 0, gb.gk));
        }
        var c = Uc(a), d = c[0], e = c[1], f = a.style.width, h = a.style.height, n = a.style.backgroundColor, q = document.body.style.backgroundColor, t = a.style.paddingLeft, v = a.style.paddingRight, A = a.style.paddingTop, D = a.style.paddingBottom, r = a.style.marginLeft, H = a.style.marginRight, F = a.style.marginTop, G = a.style.marginBottom, I = document.body.style.margin, S = document.documentElement.style.overflow, B = document.body.scroll, M = a.style.Hh;
        document.addEventListener("fullscreenchange", b);
        document.addEventListener("webkitfullscreenchange", b);
        return b;
    }
    function Jb(a, b, c) {
        a.style.paddingLeft = a.style.paddingRight = c + "px";
        a.style.paddingTop = a.style.paddingBottom = b + "px";
    }
    function hb(a) {
        return 0 > fb.indexOf(a) ? a.getBoundingClientRect() : {
            left: 0,
            top: 0
        };
    }
    function Kb(a, b) {
        if (0 != b.Vj || 0 != b.oj) {
            ai(a);
            var c = b.ym ? innerWidth : screen.width, d = b.ym ? innerHeight : screen.height, e = hb(a), f = e.width;
            e = e.height;
            var h = Uc(a), n = h[0];
            h = h[1];
            3 == b.Vj ? (Jb(a, (d - e) / 2, (c - f) / 2), c = f, d = e) : 2 == b.Vj && (c * h < n * d ? (f = h * c / n, 
            Jb(a, (d - f) / 2, 0), d = f) : (f = n * d / h, Jb(a, 0, (c - f) / 2), c = f));
            a.style.backgroundColor || (a.style.backgroundColor = "black");
            document.body.style.backgroundColor || (document.body.style.backgroundColor = "black");
            a.style.width = c + "px";
            a.style.height = d + "px";
            1 == b.Il && (a.style.Hh = "optimizeSpeed", a.style.Hh = "-moz-crisp-edges", a.style.Hh = "-o-crisp-edges", 
            a.style.Hh = "-webkit-optimize-contrast", a.style.Hh = "optimize-contrast", a.style.Hh = "crisp-edges", 
            a.style.Hh = "pixelated");
            f = 2 == b.oj ? devicePixelRatio : 1;
            0 != b.oj && (c = c * f | 0, d = d * f | 0, Wc(a, c, d), a.mi && a.mi.Dh.viewport(0, 0, c, d));
        }
        if (a.requestFullscreen) a.requestFullscreen(); else if (a.webkitRequestFullscreen) a.webkitRequestFullscreen(Element.ALLOW_KEYBOARD_INPUT); else return w.fullscreenEnabled() ? -3 : -1;
        gb = b;
        b.Mi && Y(b.Mi)(37, 0, b.gk);
        return 0;
    }
    function Lb(a) {
        if (a.requestPointerLock) a.requestPointerLock(); else if (a.bj) a.bj(); else return document.body.requestPointerLock || document.body.bj ? -3 : -1;
        return 0;
    }
    function Xc(a, b) {
        la[a >> 3] = b.timestamp;
        for (var c = 0; c < b.axes.length; ++c) la[a + 8 * c + 16 >> 3] = b.axes[c];
        for (c = 0; c < b.buttons.length; ++c) la[a + 8 * c + 528 >> 3] = "object" == typeof b.buttons[c] ? b.buttons[c].value : b.buttons[c];
        for (c = 0; c < b.buttons.length; ++c) m[a + 4 * c + 1040 >> 2] = "object" == typeof b.buttons[c] ? b.buttons[c].pressed : 1 == b.buttons[c];
        m[a + 1296 >> 2] = b.connected;
        m[a + 1300 >> 2] = b.index;
        m[a + 8 >> 2] = b.axes.length;
        m[a + 12 >> 2] = b.buttons.length;
        Q(b.id, a + 1304, 64);
        Q(b.mapping, a + 1368, 64);
    }
    function qa(a, b, c, d) {
        for (var e = 0; e < a; e++) {
            var f = l[c](), h = f && p.Yh(d);
            f ? (f.name = h, d[h] = f) : p.Jg(1282);
            m[b + 4 * e >> 2] = h;
        }
    }
    function Yc(a, b, c, d, e, f, h, n) {
        b = p.Pg[b];
        if (a = l[a](b, c)) d = n && Q(a.name, n, d), e && (m[e >> 2] = d), f && (m[f >> 2] = a.size), 
        h && (m[h >> 2] = a.type);
    }
    function Ra(a, b) {
        C[a >> 2] = b;
        C[a + 4 >> 2] = (b - C[a >> 2]) / 4294967296;
    }
    function ib(a, b, c) {
        if (b) {
            var d = E;
            switch (a) {
              case 36346:
                d = 1;
                break;

              case 36344:
                0 != c && 1 != c && p.Jg(1280);
                return;

              case 34814:
              case 36345:
                d = 0;
                break;

              case 34466:
                var e = l.getParameter(34467);
                d = e ? e.length : 0;
                break;

              case 33309:
                if (2 > p.Xg.version) {
                    p.Jg(1282);
                    return;
                }
                d = 2 * (l.getSupportedExtensions() || []).length;
                break;

              case 33307:
              case 33308:
                if (2 > p.Xg.version) {
                    p.Jg(1280);
                    return;
                }
                d = 33307 == a ? 3 : 0;
            }
            if (d === E) switch (e = l.getParameter(a), typeof e) {
              case "number":
                d = e;
                break;

              case "boolean":
                d = e ? 1 : 0;
                break;

              case "string":
                p.Jg(1280);
                return;

              case "object":
                if (null === e) switch (a) {
                  case 34964:
                  case 35725:
                  case 34965:
                  case 36006:
                  case 36007:
                  case 32873:
                  case 34229:
                  case 36662:
                  case 36663:
                  case 35053:
                  case 35055:
                  case 36010:
                  case 35097:
                  case 35869:
                  case 32874:
                  case 36389:
                  case 35983:
                  case 35368:
                  case 34068:
                    d = 0;
                    break;

                  default:
                    p.Jg(1280);
                    return;
                } else {
                    if (e instanceof Float32Array || e instanceof Uint32Array || e instanceof Int32Array || e instanceof Array) {
                        for (a = 0; a < e.length; ++a) switch (c) {
                          case 0:
                            m[b + 4 * a >> 2] = e[a];
                            break;

                          case 2:
                            L[b + 4 * a >> 2] = e[a];
                            break;

                          case 4:
                            X[b + a >> 0] = e[a] ? 1 : 0;
                        }
                        return;
                    }
                    try {
                        d = e.name | 0;
                    } catch (f) {
                        p.Jg(1280);
                        ia("GL_INVALID_ENUM in glGet" + c + "v: Unknown object returned from WebGL getParameter(" + a + ")! (error: " + f + ")");
                        return;
                    }
                }
                break;

              default:
                p.Jg(1280);
                ia("GL_INVALID_ENUM in glGet" + c + "v: Native code calling glGet" + c + "v(" + a + ") and it returns " + e + " of type " + typeof e + "!");
                return;
            }
            switch (c) {
              case 1:
                Ra(b, d);
                break;

              case 0:
                m[b >> 2] = d;
                break;

              case 2:
                L[b >> 2] = d;
                break;

              case 4:
                X[b >> 0] = d ? 1 : 0;
            }
        } else p.Jg(1281);
    }
    function Zc(a, b, c, d) {
        if (c) {
            b = l.getIndexedParameter(a, b);
            switch (typeof b) {
              case "boolean":
                a = b ? 1 : 0;
                break;

              case "number":
                a = b;
                break;

              case "object":
                if (null === b) switch (a) {
                  case 35983:
                  case 35368:
                    a = 0;
                    break;

                  default:
                    p.Jg(1280);
                    return;
                } else if (b instanceof WebGLBuffer) a = b.name | 0; else {
                    p.Jg(1280);
                    return;
                }
                break;

              default:
                p.Jg(1280);
                return;
            }
            switch (d) {
              case 1:
                Ra(c, a);
                break;

              case 0:
                m[c >> 2] = a;
                break;

              case 2:
                L[c >> 2] = a;
                break;

              case 4:
                X[c >> 0] = a ? 1 : 0;
                break;

              default:
                throw "internal emscriptenWebGLGetIndexed() error, bad type: " + d;
            }
        } else p.Jg(1281);
    }
    function Sa(a) {
        var b = La(a) + 1, c = ba(b);
        Q(a, c, b);
        return c;
    }
    function $c(a) {
        return "]" == a.slice(-1) && a.lastIndexOf("[");
    }
    function ad(a) {
        var b = a.Ii, c = a.bl, d;
        if (!b) for (a.Ii = b = {}, a.al = {}, d = 0; d < l.getProgramParameter(a, 35718); ++d) {
            var e = l.getActiveUniform(a, d);
            var f = e.name;
            e = e.size;
            var h = $c(f);
            h = 0 < h ? f.slice(0, h) : f;
            var n = a.$j;
            a.$j += e;
            c[h] = [ e, n ];
            for (f = 0; f < e; ++f) b[n] = f, a.al[n++] = h;
        }
    }
    function N(a) {
        var b = l.ul;
        if (b) {
            var c = b.Ii[a];
            "number" == typeof c && (b.Ii[a] = c = l.getUniformLocation(b, b.al[a] + (0 < c ? "[" + c + "]" : "")));
            return c;
        }
        p.Jg(1282);
    }
    function Mb(a, b, c, d) {
        if (c) if (a = p.Pg[a], ad(a), a = l.getUniform(a, N(b)), "number" == typeof a || "boolean" == typeof a) switch (d) {
          case 0:
            m[c >> 2] = a;
            break;

          case 2:
            L[c >> 2] = a;
        } else for (b = 0; b < a.length; b++) switch (d) {
          case 0:
            m[c + 4 * b >> 2] = a[b];
            break;

          case 2:
            L[c + 4 * b >> 2] = a[b];
        } else p.Jg(1281);
    }
    function jb(a, b, c, d) {
        if (c) if (a = l.getVertexAttrib(a, b), 34975 == b) m[c >> 2] = a && a.name; else if ("number" == typeof a || "boolean" == typeof a) switch (d) {
          case 0:
            m[c >> 2] = a;
            break;

          case 2:
            L[c >> 2] = a;
            break;

          case 5:
            m[c >> 2] = Math.fround(a);
        } else for (b = 0; b < a.length; b++) switch (d) {
          case 0:
            m[c + 4 * b >> 2] = a[b];
            break;

          case 2:
            L[c + 4 * b >> 2] = a[b];
            break;

          case 5:
            m[c + 4 * b >> 2] = Math.fround(a[b]);
        } else p.Jg(1281);
    }
    function Ta(a) {
        a -= 5120;
        return 0 == a ? X : 1 == a ? P : 2 == a ? Fa : 4 == a ? m : 6 == a ? L : 5 == a || 28922 == a || 28520 == a || 30779 == a || 30782 == a ? C : V;
    }
    function Ua(a) {
        return 31 - Math.clz32(a.BYTES_PER_ELEMENT);
    }
    function bi(a, b) {
        if (!w.fullscreenEnabled()) return -1;
        a = fa(a);
        return a ? a.requestFullscreen || a.webkitRequestFullscreen ? w.nj() ? Kb(a, b) : b.Al ? (w.pk(Kb, 1, [ a, b ]), 
        1) : -2 : -3 : -4;
    }
    function ci(a, b, c, d, e, f) {
        a = {
            target: fa(a),
            Yg: f,
            hh: d,
            kh: function(h) {
                h = h || event;
                var n = Y(d)(e, 0, b);
                n && (n = y(n));
                if (n) return h.preventDefault(), h.returnValue = n;
            },
            gh: c
        };
        w.mh(a);
    }
    function bd(a, b, c, d, e, f) {
        w.vk || (w.vk = ba(256));
        a = {
            target: fa(a),
            Yg: f,
            hh: d,
            kh: function(h) {
                h = h || event;
                var n = h.target.id ? h.target.id : "", q = w.vk;
                Q(w.Aj(h.target), q + 0, 128);
                Q(n, q + 128, 128);
                Y(d)(e, q, b) && h.preventDefault();
            },
            gh: c
        };
        w.mh(a);
    }
    function cd(a, b, c, d, e, f) {
        w.wk || (w.wk = ba(280));
        w.mh({
            target: a,
            Yg: f,
            hh: d,
            kh: function(h) {
                h = h || event;
                var n = w.wk, q = document.fullscreenElement || document.mozFullScreenElement || document.webkitFullscreenElement || document.msFullscreenElement, t = !!q;
                m[n >> 2] = t;
                m[n + 4 >> 2] = w.fullscreenEnabled();
                var v = t ? q : w.km, A = v && v.id ? v.id : "";
                Q(w.Aj(v), n + 8, 128);
                Q(A, n + 136, 128);
                m[n + 264 >> 2] = v ? v.clientWidth : 0;
                m[n + 268 >> 2] = v ? v.clientHeight : 0;
                m[n + 272 >> 2] = screen.width;
                m[n + 276 >> 2] = screen.height;
                t && (w.km = q);
                Y(d)(e, n, b) && h.preventDefault();
            },
            gh: c
        });
    }
    function dd(a, b, c, d, e, f) {
        w.yk || (w.yk = ba(1432));
        a = {
            target: fa(a),
            oi: !0,
            Yg: f,
            hh: d,
            kh: function(h) {
                h = h || event;
                var n = w.yk;
                Xc(n, h.gamepad);
                Y(d)(e, n, b) && h.preventDefault();
            },
            gh: c
        };
        w.mh(a);
    }
    function Nb(a, b, c, d, e, f) {
        w.Hk || (w.Hk = ba(176));
        a = {
            target: fa(a),
            oi: !0,
            Yg: f,
            hh: d,
            kh: function(h) {
                var n = w.Hk;
                la[n >> 3] = h.timeStamp;
                var q = n >> 2;
                m[q + 2] = h.location;
                m[q + 3] = h.ctrlKey;
                m[q + 4] = h.shiftKey;
                m[q + 5] = h.altKey;
                m[q + 6] = h.metaKey;
                m[q + 7] = h.repeat;
                m[q + 8] = h.charCode;
                m[q + 9] = h.keyCode;
                m[q + 10] = h.which;
                Q(h.key || "", n + 44, 32);
                Q(h.code || "", n + 76, 32);
                Q(h.char || "", n + 108, 32);
                Q(h.locale || "", n + 140, 32);
                Y(d)(e, n, b) && h.preventDefault();
            },
            gh: c
        };
        w.mh(a);
    }
    function ed(a, b, c) {
        la[a >> 3] = b.timeStamp;
        a >>= 2;
        m[a + 2] = b.screenX;
        m[a + 3] = b.screenY;
        m[a + 4] = b.clientX;
        m[a + 5] = b.clientY;
        m[a + 6] = b.ctrlKey;
        m[a + 7] = b.shiftKey;
        m[a + 8] = b.altKey;
        m[a + 9] = b.metaKey;
        Fa[2 * a + 20] = b.button;
        Fa[2 * a + 21] = b.buttons;
        m[a + 11] = b.movementX;
        m[a + 12] = b.movementY;
        c = hb(c);
        m[a + 13] = b.clientX - c.left;
        m[a + 14] = b.clientY - c.top;
    }
    function Va(a, b, c, d, e, f) {
        w.Mj || (w.Mj = ba(72));
        a = fa(a);
        w.mh({
            target: a,
            oi: "mousemove" != f && "mouseenter" != f && "mouseleave" != f,
            Yg: f,
            hh: d,
            kh: function(h) {
                h = h || event;
                ed(w.Mj, h, a);
                Y(d)(e, w.Mj, b) && h.preventDefault();
            },
            gh: c
        });
    }
    function kb(a, b, c, d, e, f) {
        w.Ok || (w.Ok = ba(260));
        w.mh({
            target: a,
            Yg: f,
            hh: d,
            kh: function(h) {
                h = h || event;
                var n = w.Ok, q = document.pointerLockElement || document.on || document.Kn || document.qn;
                m[n >> 2] = !!q;
                var t = q && q.id ? q.id : "";
                Q(w.Aj(q), n + 4, 128);
                Q(t, n + 132, 128);
                Y(d)(e, n, b) && h.preventDefault();
            },
            gh: c
        });
    }
    function di(a, b, c, d, e, f) {
        w.$k || (w.$k = ba(36));
        a = fa(a);
        w.mh({
            target: a,
            Yg: f,
            hh: d,
            kh: function(h) {
                h = h || event;
                if (h.target == a) {
                    var n = document.body;
                    if (n) {
                        var q = w.$k;
                        m[q >> 2] = h.detail;
                        m[q + 4 >> 2] = n.clientWidth;
                        m[q + 8 >> 2] = n.clientHeight;
                        m[q + 12 >> 2] = innerWidth;
                        m[q + 16 >> 2] = innerHeight;
                        m[q + 20 >> 2] = outerWidth;
                        m[q + 24 >> 2] = outerHeight;
                        m[q + 28 >> 2] = pageXOffset;
                        m[q + 32 >> 2] = pageYOffset;
                        Y(d)(e, q, b) && h.preventDefault();
                    }
                }
            },
            gh: c
        });
    }
    function lb(a, b, c, d, e, f) {
        w.Yk || (w.Yk = ba(1696));
        a = fa(a);
        w.mh({
            target: a,
            oi: "touchstart" == f || "touchend" == f,
            Yg: f,
            hh: d,
            kh: function(h) {
                for (var n, q = {}, t = h.touches, v = 0; v < t.length; ++v) n = t[v], n.Fk = n.Nk = 0, 
                q[n.identifier] = n;
                for (v = 0; v < h.changedTouches.length; ++v) n = h.changedTouches[v], n.Fk = 1, 
                q[n.identifier] = n;
                for (v = 0; v < h.targetTouches.length; ++v) q[h.targetTouches[v].identifier].Nk = 1;
                t = w.Yk;
                la[t >> 3] = h.timeStamp;
                var A = t >> 2;
                m[A + 3] = h.ctrlKey;
                m[A + 4] = h.shiftKey;
                m[A + 5] = h.altKey;
                m[A + 6] = h.metaKey;
                A += 7;
                var D = hb(a), r = 0;
                for (v in q) if (n = q[v], m[A + 0] = n.identifier, m[A + 1] = n.screenX, m[A + 2] = n.screenY, 
                m[A + 3] = n.clientX, m[A + 4] = n.clientY, m[A + 5] = n.pageX, m[A + 6] = n.pageY, 
                m[A + 7] = n.Fk, m[A + 8] = n.Nk, m[A + 9] = n.clientX - D.left, m[A + 10] = n.clientY - D.top, 
                A += 13, 31 < ++r) break;
                m[t + 8 >> 2] = r;
                Y(d)(e, t, b) && h.preventDefault();
            },
            gh: c
        });
    }
    function ei(a, b, c, d, e, f) {
        w.cl || (w.cl = ba(8));
        w.mh({
            target: a,
            Yg: f,
            hh: d,
            kh: function(h) {
                h = h || event;
                var n = w.cl, q = [ "hidden", "visible", "prerender", "unloaded" ].indexOf(document.visibilityState);
                m[n >> 2] = document.hidden;
                m[n + 4 >> 2] = q;
                Y(d)(e, n, b) && h.preventDefault();
            },
            gh: c
        });
    }
    function fi(a, b, c, d, e, f) {
        w.dl || (w.dl = ba(104));
        w.mh({
            target: a,
            oi: !0,
            Yg: f,
            hh: d,
            kh: function(h) {
                h = h || event;
                var n = w.dl;
                ed(n, h, a);
                la[n + 72 >> 3] = h.deltaX;
                la[n + 80 >> 3] = h.deltaY;
                la[n + 88 >> 3] = h.deltaZ;
                m[n + 96 >> 2] = h.deltaMode;
                Y(d)(e, n, b) && h.preventDefault();
            },
            gh: c
        });
    }
    function Ob(a, b, c, d, e) {
        function f(M) {
            var W = 0, ha = 0;
            M && (ha = B.response ? B.response.byteLength : 0, W = ba(ha), P.set(new Uint8Array(B.response), W));
            C[a + 12 >> 2] = W;
            U.dh(a + 16, ha);
        }
        var h = C[a + 8 >> 2];
        if (h) {
            var n = y(h), q = a + 112, t = y(q);
            t || (t = "GET");
            var v = C[q + 52 >> 2], A = C[q + 56 >> 2], D = !!C[q + 60 >> 2], r = C[q + 68 >> 2], H = C[q + 72 >> 2];
            h = C[q + 76 >> 2];
            var F = C[q + 80 >> 2], G = C[q + 84 >> 2];
            q = C[q + 88 >> 2];
            var I = !!(v & 1), S = !!(v & 2);
            v = !!(v & 64);
            r = r ? y(r) : E;
            H = H ? y(H) : E;
            var B = new XMLHttpRequest;
            B.withCredentials = D;
            B.open(t, n, !v, r, H);
            v || (B.timeout = A);
            B.In = n;
            B.responseType = "arraybuffer";
            F && (n = y(F), B.overrideMimeType(n));
            if (h) for (;;) {
                t = C[h >> 2];
                if (!t) break;
                n = C[h + 4 >> 2];
                if (!n) break;
                h += 8;
                t = y(t);
                n = y(n);
                B.setRequestHeader(t, n);
            }
            U.bk.push(B);
            C[a + 0 >> 2] = U.bk.length;
            h = G && q ? P.slice(G, G + q) : null;
            B.onload = M => {
                f(I && !S);
                var W = B.response ? B.response.byteLength : 0;
                U.dh(a + 24, 0);
                W && U.dh(a + 32, W);
                V[a + 40 >> 1] = B.readyState;
                V[a + 42 >> 1] = B.status;
                B.statusText && Q(B.statusText, a + 44, 64);
                200 <= B.status && 300 > B.status ? b && b(a, B, M) : c && c(a, B, M);
            };
            B.onerror = M => {
                f(I);
                var W = B.status;
                U.dh(a + 24, 0);
                U.dh(a + 32, B.response ? B.response.byteLength : 0);
                V[a + 40 >> 1] = B.readyState;
                V[a + 42 >> 1] = W;
                c && c(a, B, M);
            };
            B.ontimeout = M => {
                c && c(a, B, M);
            };
            B.onprogress = M => {
                var W = I && S && B.response ? B.response.byteLength : 0, ha = 0;
                I && S && (ha = ba(W), P.set(new Uint8Array(B.response), ha));
                C[a + 12 >> 2] = ha;
                U.dh(a + 16, W);
                U.dh(a + 24, M.loaded - W);
                U.dh(a + 32, M.total);
                V[a + 40 >> 1] = B.readyState;
                3 <= B.readyState && 0 === B.status && 0 < M.loaded && (B.status = 200);
                V[a + 42 >> 1] = B.status;
                B.statusText && Q(B.statusText, a + 44, 64);
                d && d(a, B, M);
                ha && ra(ha);
            };
            B.onreadystatechange = M => {
                V[a + 40 >> 1] = B.readyState;
                2 <= B.readyState && (V[a + 42 >> 1] = B.status);
                e && e(a, B, M);
            };
            try {
                B.send(h);
            } catch (M) {
                c && c(a, B, M);
            }
        } else c(a, 0, "no url specified!");
    }
    function fd(a, b, c, d, e) {
        if (a) {
            var f = C[b + 112 + 64 >> 2];
            f || (f = C[b + 8 >> 2]);
            var h = y(f);
            try {
                var n = a.transaction([ "FILES" ], "readwrite").objectStore("FILES").put(c, h);
                n.onsuccess = () => {
                    V[b + 40 >> 1] = 4;
                    V[b + 42 >> 1] = 200;
                    Q("OK", b + 44, 64);
                    d(b, 0, h);
                };
                n.onerror = q => {
                    V[b + 40 >> 1] = 4;
                    V[b + 42 >> 1] = 413;
                    Q("Payload Too Large", b + 44, 64);
                    e(b, 0, q);
                };
            } catch (q) {
                e(b, 0, q);
            }
        } else e(b, 0, "IndexedDB not available!");
    }
    function gi(a, b, c, d) {
        if (a) {
            var e = C[b + 112 + 64 >> 2];
            e || (e = C[b + 8 >> 2]);
            e = y(e);
            try {
                var f = a.transaction([ "FILES" ], "readonly").objectStore("FILES").get(e);
                f.onsuccess = h => {
                    if (h.target.result) {
                        h = h.target.result;
                        var n = h.byteLength || h.length, q = ba(n);
                        P.set(new Uint8Array(h), q);
                        C[b + 12 >> 2] = q;
                        U.dh(b + 16, n);
                        U.dh(b + 24, 0);
                        U.dh(b + 32, n);
                        V[b + 40 >> 1] = 4;
                        V[b + 42 >> 1] = 200;
                        Q("OK", b + 44, 64);
                        c(b, 0, h);
                    } else V[b + 40 >> 1] = 4, V[b + 42 >> 1] = 404, Q("Not Found", b + 44, 64), d(b, 0, "no data");
                };
                f.onerror = h => {
                    V[b + 40 >> 1] = 4;
                    V[b + 42 >> 1] = 404;
                    Q("Not Found", b + 44, 64);
                    d(b, 0, h);
                };
            } catch (h) {
                d(b, 0, h);
            }
        } else d(b, 0, "IndexedDB not available!");
    }
    function hi(a, b, c, d) {
        if (a) {
            var e = C[b + 112 + 64 >> 2];
            e || (e = C[b + 8 >> 2]);
            e = y(e);
            try {
                var f = a.transaction([ "FILES" ], "readwrite").objectStore("FILES").delete(e);
                f.onsuccess = h => {
                    h = h.target.result;
                    C[b + 12 >> 2] = 0;
                    U.dh(b + 16, 0);
                    U.dh(b + 24, 0);
                    U.dh(b + 32, 0);
                    V[b + 40 >> 1] = 4;
                    V[b + 42 >> 1] = 200;
                    Q("OK", b + 44, 64);
                    c(b, 0, h);
                };
                f.onerror = h => {
                    V[b + 40 >> 1] = 4;
                    V[b + 42 >> 1] = 404;
                    Q("Not Found", b + 44, 64);
                    d(b, 0, h);
                };
            } catch (h) {
                d(b, 0, h);
            }
        } else d(b, 0, "IndexedDB not available!");
    }
    function Wa() {
        if (!Wa.Wk) {
            var a = {
                USER: "web_user",
                LOGNAME: "web_user",
                PATH: "/",
                PWD: "/",
                HOME: "/home/web_user",
                LANG: ("object" == typeof navigator && navigator.languages && navigator.languages[0] || "C").replace("-", "_") + ".UTF-8",
                _: Pb || "./this.program"
            }, b;
            for (b in Qb) Qb[b] === E ? delete a[b] : a[b] = Qb[b];
            var c = [];
            for (b in a) c.push(b + "=" + a[b]);
            Wa.Wk = c;
        }
        return Wa.Wk;
    }
    function mb(a, b) {
        mb.Rk || (mb.Rk = Mc());
        for (var c = 0; c < b; c++) X[a + c >> 0] = mb.Rk();
        return 0;
    }
    function nb(a) {
        return 0 === a % 4 && (0 !== a % 100 || 0 === a % 400);
    }
    function ii(a, b, c, d) {
        function e(r, H, F) {
            for (r = "number" == typeof r ? r.toString() : r || ""; r.length < H; ) r = F[0] + r;
            return r;
        }
        function f(r, H) {
            return e(r, H, "0");
        }
        function h(r, H) {
            function F(I) {
                return 0 > I ? -1 : 0 < I ? 1 : 0;
            }
            var G;
            0 === (G = F(r.getFullYear() - H.getFullYear())) && 0 === (G = F(r.getMonth() - H.getMonth())) && (G = F(r.getDate() - H.getDate()));
            return G;
        }
        function n(r) {
            switch (r.getDay()) {
              case 0:
                return new Date(r.getFullYear() - 1, 11, 29);

              case 1:
                return r;

              case 2:
                return new Date(r.getFullYear(), 0, 3);

              case 3:
                return new Date(r.getFullYear(), 0, 2);

              case 4:
                return new Date(r.getFullYear(), 0, 1);

              case 5:
                return new Date(r.getFullYear() - 1, 11, 31);

              case 6:
                return new Date(r.getFullYear() - 1, 11, 30);
            }
        }
        function q(r) {
            var H = r.Uh;
            for (r = new Date(new Date(r.Vh + 1900, 0, 1).getTime()); 0 < H; ) {
                var F = nb(r.getFullYear()), G = r.getMonth();
                F = (F ? gd : hd)[G];
                if (H > F - r.getDate()) H -= F - r.getDate() + 1, r.setDate(1), 11 > G ? r.setMonth(G + 1) : (r.setMonth(0), 
                r.setFullYear(r.getFullYear() + 1)); else {
                    r.setDate(r.getDate() + H);
                    break;
                }
            }
            G = new Date(r.getFullYear() + 1, 0, 4);
            H = n(new Date(r.getFullYear(), 0, 4));
            G = n(G);
            return 0 >= h(H, r) ? 0 >= h(G, r) ? r.getFullYear() + 1 : r.getFullYear() : r.getFullYear() - 1;
        }
        var t = m[d + 40 >> 2];
        d = {
            Dm: m[d >> 2],
            Cm: m[d + 4 >> 2],
            ij: m[d + 8 >> 2],
            Zj: m[d + 12 >> 2],
            jj: m[d + 16 >> 2],
            Vh: m[d + 20 >> 2],
            xh: m[d + 24 >> 2],
            Uh: m[d + 28 >> 2],
            Fn: m[d + 32 >> 2],
            Bm: m[d + 36 >> 2],
            Em: t ? y(t) : ""
        };
        c = y(c);
        t = {
            "%c": "%a %b %d %H:%M:%S %Y",
            "%D": "%m/%d/%y",
            "%F": "%Y-%m-%d",
            "%h": "%b",
            "%r": "%I:%M:%S %p",
            "%R": "%H:%M",
            "%T": "%H:%M:%S",
            "%x": "%m/%d/%y",
            "%X": "%H:%M:%S",
            "%Ec": "%c",
            "%EC": "%C",
            "%Ex": "%m/%d/%y",
            "%EX": "%H:%M:%S",
            "%Ey": "%y",
            "%EY": "%Y",
            "%Od": "%d",
            "%Oe": "%e",
            "%OH": "%H",
            "%OI": "%I",
            "%Om": "%m",
            "%OM": "%M",
            "%OS": "%S",
            "%Ou": "%u",
            "%OU": "%U",
            "%OV": "%V",
            "%Ow": "%w",
            "%OW": "%W",
            "%Oy": "%y"
        };
        for (var v in t) c = c.replace(new RegExp(v, "g"), t[v]);
        var A = "Sunday Monday Tuesday Wednesday Thursday Friday Saturday".split(" "), D = "January February March April May June July August September October November December".split(" ");
        t = {
            "%a": function(r) {
                return A[r.xh].substring(0, 3);
            },
            "%A": function(r) {
                return A[r.xh];
            },
            "%b": function(r) {
                return D[r.jj].substring(0, 3);
            },
            "%B": function(r) {
                return D[r.jj];
            },
            "%C": function(r) {
                return f((r.Vh + 1900) / 100 | 0, 2);
            },
            "%d": function(r) {
                return f(r.Zj, 2);
            },
            "%e": function(r) {
                return e(r.Zj, 2, " ");
            },
            "%g": function(r) {
                return q(r).toString().substring(2);
            },
            "%G": function(r) {
                return q(r);
            },
            "%H": function(r) {
                return f(r.ij, 2);
            },
            "%I": function(r) {
                r = r.ij;
                0 == r ? r = 12 : 12 < r && (r -= 12);
                return f(r, 2);
            },
            "%j": function(r) {
                for (var H = r.Zj, F = nb(r.Vh + 1900) ? gd : hd, G = 0, I = 0; I <= r.jj - 1; G += F[I++]) ;
                return f(H + G, 3);
            },
            "%m": function(r) {
                return f(r.jj + 1, 2);
            },
            "%M": function(r) {
                return f(r.Cm, 2);
            },
            "%n": function() {
                return "\n";
            },
            "%p": function(r) {
                return 0 <= r.ij && 12 > r.ij ? "AM" : "PM";
            },
            "%S": function(r) {
                return f(r.Dm, 2);
            },
            "%t": function() {
                return "\t";
            },
            "%u": function(r) {
                return r.xh || 7;
            },
            "%U": function(r) {
                return f(Math.floor((r.Uh + 7 - r.xh) / 7), 2);
            },
            "%V": function(r) {
                var H = Math.floor((r.Uh + 7 - (r.xh + 6) % 7) / 7);
                2 >= (r.xh + 371 - r.Uh - 2) % 7 && H++;
                if (H) 53 == H && (F = (r.xh + 371 - r.Uh) % 7, 4 == F || 3 == F && nb(r.Vh) || (H = 1)); else {
                    H = 52;
                    var F = (r.xh + 7 - r.Uh - 1) % 7;
                    (4 == F || 5 == F && nb(r.Vh % 400 - 1)) && H++;
                }
                return f(H, 2);
            },
            "%w": function(r) {
                return r.xh;
            },
            "%W": function(r) {
                return f(Math.floor((r.Uh + 7 - (r.xh + 6) % 7) / 7), 2);
            },
            "%y": function(r) {
                return (r.Vh + 1900).toString().substring(2);
            },
            "%Y": function(r) {
                return r.Vh + 1900;
            },
            "%z": function(r) {
                r = r.Bm;
                var H = 0 <= r;
                r = Math.abs(r) / 60;
                return (H ? "+" : "-") + String("0000" + (r / 60 * 100 + r % 60)).slice(-4);
            },
            "%Z": function(r) {
                return r.Em;
            },
            "%%": function() {
                return "%";
            }
        };
        c = c.replace(/%%/g, "\0\0");
        for (v in t) c.includes(v) && (c = c.replace(new RegExp(v, "g"), t[v](d)));
        c = c.replace(/\0\0/g, "%");
        v = Gb(c, !1);
        if (v.length > b) return 0;
        X.set(v, a);
        return v.length - 1;
    }
    function ji(a) {
        var b = k._main;
        a = a || [];
        a.unshift(Pb);
        var c = a.length, d = Ga(4 * (c + 1)), e = d >> 2;
        a.forEach(h => {
            var n = m, q = e++, t = La(h) + 1, v = Ga(t);
            Ka(h, X, v, t);
            n[q] = v;
        });
        m[e] = 0;
        try {
            var f = b(c, d);
            Oc(f, !0);
            return f;
        } catch (h) {
            return Kc(h);
        }
    }
    function jd(a) {
        function b() {
            if (!ob && (ob = !0, k.calledRun = !0, !Ea)) {
                k.noFSInit || g.Ah.Ej || g.Ah();
                g.Ek = !1;
                ua.Ah();
                cb(kd);
                cb(ki);
                if (k.onRuntimeInitialized) k.onRuntimeInitialized();
                ld && ji(a);
                if (k.postRun) for ("function" == typeof k.postRun && (k.postRun = [ k.postRun ]); k.postRun.length; ) md.unshift(k.postRun.shift());
                cb(md);
            }
        }
        a = a || nd;
        if (!(0 < za)) {
            if (k.preRun) for ("function" == typeof k.preRun && (k.preRun = [ k.preRun ]); k.preRun.length; ) od.unshift(k.preRun.shift());
            cb(od);
            0 < za || (k.setStatus ? (k.setStatus("Running..."), setTimeout(function() {
                setTimeout(function() {
                    k.setStatus("");
                }, 1);
                b();
            }, 1)) : b());
        }
    }
    var pa = [], na = [], Rb = [], pb = [], Sb = [], ac = new TextDecoder("utf8"), rb = 0, li = function() {}.toString;
    "undefined" != typeof window && (document.addEventListener("paste", function(a) {
        var b = !0;
        a.target && "textInput" == a.target.className && (b = !1);
        if (b) {
            a.preventDefault();
            try {
                var c = R(a.clipboardData.getData("text/plain"));
            } catch (d) {
                return;
            }
            pd(c);
            ra(c);
        }
    }, {
        capture: !0
    }), window.onbeforeunload = function() {
        if (qd()) return "Are you sure you want to leave?";
    }, window.addEventListener("blur", function() {
        Tb();
    }), document.addEventListener("visibilitychange", function() {
        ("hidden" === document.visibilityState || document.hidden) && Tb();
    }), window.addEventListener("mousedown", function(a) {
        a.preventDefault = function() {};
    }, {
        capture: !0
    }), window.addEventListener("dragstart", function(a) {
        a.preventDefault();
    }, {
        capture: !0
    }), window.addEventListener("selectstart", function(a) {
        var b = !0;
        a.target && "textInput" == a.target.className && (b = !1);
        b || (a.preventDefault = function() {});
        a.preventDefault();
    }, {
        capture: !0
    }), window.addEventListener("keydown", function(a) {
        var b = !0, c = a.keyCode;
        a.target && "textInput" == a.target.className && (b = !1);
        if (122 == c || 123 == c) b = !1;
        (a.ctrlKey || a.metaKey) && 88 == c && (b = !1);
        (a.ctrlKey || a.metaKey) && 67 == c && (b = !1);
        (a.ctrlKey || a.metaKey) && 86 == c && (b = !1);
        9 == c && a.preventDefault();
        b ? a.preventDefault() : a.preventDefault = function() {};
    }, {
        capture: !0
    }), window.addEventListener("keypress", function(a) {
        var b = !0;
        a.target && "textInput" == a.target.className && (b = !1);
        b || (a.preventDefault = function() {});
    }, {
        capture: !0
    }), document.addEventListener("copy", function(a) {
        var b = !0;
        a.target && "textInput" == a.target.className && (b = !1);
        b && (a.preventDefault(), b = rd()) && (a.clipboardData.setData("text/plain", y(b)), 
        ra(b));
    }, {
        capture: !0
    }), document.addEventListener("cut", function(a) {
        var b = !0;
        a.target && "textInput" == a.target.className && (b = !1);
        b && (a.preventDefault(), b = sd()) && (a.clipboardData.setData("text/plain", y(b)), 
        ra(b));
    }, {
        capture: !0
    }), window.addEventListener("wheel", function(a) {
        var b = !1;
        a.wheelDeltaY ? a.wheelDeltaY === -3 * a.deltaY && (b = !0) : 0 === a.deltaMode && (b = !0);
        var c = a.deltaY / 175;
        b && (c *= 3);
        0 != a.deltaMode && (1 == a.deltaMode ? c /= 18 : 2 == a.deltaMode && (c /= 1e3));
        td(c);
    }), window.cp6 = window.cp6 || {}, window.cp6.disconnect = function() {
        ud();
    }, window.cp6.forceServerID = function(a) {
        (a = R(a)) && vd(a);
        ra(a);
    }, window.cp6.simulateContextLoss = function() {
        wd();
    });
    k = k || {};
    var x = [], ma = [], ta = [], wa = [], xg = [], wb = [ 0, 0 ];
    const Ia = [ 0, 0, 0, 0 ];
    var $a = "undefined" != typeof OffscreenCanvas ? new OffscreenCanvas(1, 1).getContext("2d") : document.createElement("canvas").getContext("2d");
    $a.canvas.width = 1;
    $a.canvas.height = 1;
    var Ub = {}, qb = {};
    "undefined" != typeof window && window.addEventListener("beforeunload", function() {
        for (var a in qb) {
            var b = a;
            if (Ub[b]) {
                try {
                    Ub[b].close();
                } catch (c) {
                    console.error(c);
                }
                delete Ub[b];
            }
            if (qb[b]) {
                try {
                    qb[b].close();
                } catch (c) {
                    console.error(c);
                }
                delete qb[b];
            }
            xd(b, 0);
        }
    });
    var yd = Object.assign({}, k), nd = [], Pb = "./this.program", Fb = (a, b) => {
        throw b;
    }, ya = "", Ec;
    "undefined" != typeof document && document.currentScript && (ya = document.currentScript.src);
    ya = 0 !== ya.indexOf("blob:") ? ya.substr(0, ya.replace(/[?#].*/, "").lastIndexOf("/") + 1) : "";
    var zd = a => {
        var b = new XMLHttpRequest;
        b.open("GET", a, !1);
        b.send(null);
        return b.responseText;
    };
    var Zh = (a, b, c) => {
        var d = new XMLHttpRequest;
        d.open("GET", a, !0);
        d.responseType = "arraybuffer";
        d.onload = () => {
            200 == d.status || 0 == d.status && d.response ? b(d.response) : c();
        };
        d.onerror = c;
        d.send(null);
    };
    var mi = a => document.title = a;
    var Pa = k.print || console.log.bind(console), ia = k.printErr || console.warn.bind(console);
    Object.assign(k, yd);
    yd = null;
    k.arguments && (nd = k.arguments);
    k.thisProgram && (Pb = k.thisProgram);
    k.quit && (Fb = k.quit);
    var Na;
    k.wasmBinary && (Na = k.wasmBinary);
    var $h = k.noExitRuntime || !0;
    "object" != typeof WebAssembly && ka("no native wasm support detected");
    var Ad, Ea = !1, bb, Bc = "undefined" != typeof TextDecoder ? new TextDecoder("utf8") : E, Bd, X, P, Fa, V, m, C, L, la, Jc, od = [], kd = [], ki = [], ni = [], md = [], za = 0, Db = null, Ma = null;
    var oa = "client.wasm";
    Cc(oa) || (oa = Uh(oa));
    var J, Z, Tc = {
        4612512: a => {
            a = y(a);
            var b = new WebSocket(a);
            new URL(a).hostname != new URL(b.url).hostname && (document.getElementById("loading").style.display = "none", 
            document.getElementById("unsupported").style.display = "none", document.getElementById("errorDialog").style.display = "block", 
            document.getElementById("canvas").style.display = "none");
            b.binaryType = "arraybuffer";
            b.zh = [];
            b.onopen = function() {
                b.zh.push([ 2, 0, 0 ]);
                Xa();
            };
            b.onerror = function() {
                b.zh.push([ 3, 0, 0 ]);
                Xa();
            };
            b.onclose = function() {
                b.zh.push([ 4, 0, 0 ]);
                Xa();
            };
            b.onmessage = function(c) {
                c = new Uint8Array(c.data);
                var d = ba(c.length);
                X.set(c, d);
                b.zh.push([ 1, d, c.length ]);
                Xa();
            };
            for (a = 0; a < pa.length; ++a) if (null == pa[a]) return pa[a] = b, a;
            pa.push(b);
            return pa.length - 1;
        },
        4613265: a => {
            var b = pa[a];
            b.onopen = b.onclose = b.onmessage = b.onerror = function() {};
            for (var c = 0; c < b.zh.length; ++c) ra(b.zh[c][1]);
            b.zh = null;
            try {
                b.close();
            } catch (d) {}
            pa[a] = null;
        },
        4613491: a => 1 == pa[a].readyState,
        4613535: (a, b, c) => {
            a = pa[a];
            if (1 != a.readyState) return 0;
            try {
                a.send(X.subarray(b, b + c));
            } catch (d) {
                return 0;
            }
            return 1;
        },
        4613672: (a, b, c) => {
            a = pa[a];
            if (0 == a.zh.length) return 0;
            a = a.zh.shift();
            C[b >> 2] = a[1];
            m[c >> 2] = a[2];
            return a[0];
        },
        4613824: a => {
            var b = y(a);
            setTimeout(function() {
                window.onbeforeunload = null;
                var c = new URL(window.location);
                c.hash = "";
                c.searchParams.set("cp6_web_hash", b);
                window.location = c;
            }, 500);
        },
        4614049: () => {
            setTimeout(Gd, 500);
        },
        4614082: () => new Date("August 1, 2000 00:00:00").getTimezoneOffset(),
        4614152: a => Aa(encodeURIComponent(y(a))),
        4614215: () => "undefined" != typeof performance && performance.now,
        4614279: () => performance.now(),
        4614309: () => Date.now(),
        4614332: (a, b, c) => {
            a = Ac("0aA-_", a);
            L[b >> 2] = -a.fontBoundingBoxAscent;
            L[c >> 2] = a.fontBoundingBoxDescent;
        },
        4614462: (a, b, c) => Ac($b(b, c), a).width,
        4614526: a => R(x[a].canvas.toDataURL()),
        4614591: () => !1,
        4614619: () => /^((?!chrome|android|firefox|edge).)*safari/i.test(window.navigator.userAgent),
        4614710: () => {
            if (!document.referrer) return !1;
            var a = new URL(document.referrer).host;
            if ("florr.io" == a || -1 == a.indexOf("florr")) return !1;
            window.top.location = "https://florr.io/";
            return !0;
        },
        4614936: () => {
            if (window == window.top || window.parent == window.top) return !1;
            window.top.location = "https://florr.io/";
            return !0;
        },
        4615066: () => {
            try {
                window.screen.orientation.lock("landscape").catch(function() {});
            } catch (a) {}
        },
        4615153: () => {
            function a() {
                console.log("%cDO NOT PASTE ANYTHING IN HERE. IF YOU DIDN'T WRITE THE CODE, YOU DON'T KNOW WHAT IT DOES. IT MIGHT CAUSE YOUR ACCOUNT TO GET BANNED. YOU HAVE BEEN WARNED. DO NOT TRUST OTHERS.", "background: #f00; color: #fff; border-radius: 2px; padding: 2px;");
            }
            setInterval(a, 5e3);
            a();
        },
        4615462: a => {
            try {
                window.location = y(a);
            } catch (b) {
                console.error(b);
            }
        },
        4615539: a => {
            try {
                window.open(y(a), "_blank").focus();
            } catch (b) {
                console.error(b);
            }
        },
        4615629: () => R(window.location.hash.slice(1)),
        4615688: () => {
            var a = document.getElementById("canvas"), b = document.createElement("canvas");
            b.id = "canvasOverlay";
            a.parentNode.insertBefore(b, a.nextSibling);
        },
        4615897: () => document.documentElement.clientWidth || window.innerWidth,
        4615967: () => document.documentElement.clientHeight || window.innerHeight,
        4616039: () => {
            var a = document.getElementById("canvas"), b = document.getElementById("canvasOverlay");
            b.width != a.width && (b.width = a.width);
            b.height != a.height && (b.height = a.height);
        },
        4616309: (a, b, c) => {
            m[b >> 2] = x[a].canvas.width;
            m[c >> 2] = x[a].canvas.height;
        },
        4616412: a => {
            document.getElementById("canvas").dataset.fakeLandscape = a ? "true" : "false";
            document.getElementById("textInputContainer").dataset.fakeLandscape = a ? "true" : "false";
        },
        4616628: () => "https:" == location.protocol,
        4616670: () => "undefined" !== typeof window.PublicKeyCredential,
        4616735: (a, b, c, d, e, f, h, n, q, t, v, A, D) => {
            function r(I) {
                I = new Uint8Array(I);
                var S = ba(I.length || 1);
                X.set(I, S);
                return [ S, I.length ];
            }
            function H() {
                Vb(a, 0, 0, 0, 0, 0, 0, 0, 0);
            }
            var F = E;
            try {
                var G = k.cp6AuthAbortController;
                G && G.abort();
                F = (k.cp6AuthAbortController = new AbortController).signal;
            } catch (I) {}
            try {
                navigator.credentials.create({
                    signal: F,
                    publicKey: {
                        authenticatorSelection: {
                            userVerification: "discouraged",
                            residentKey: "required",
                            requireResidentKey: !0
                        },
                        attestation: "none",
                        challenge: P.slice(t, t + v),
                        pubKeyCredParams: [ {
                            alg: -7,
                            type: "public-key"
                        }, {
                            alg: -257,
                            type: "public-key"
                        } ],
                        rp: {
                            id: y(b, c),
                            name: y(d, e)
                        },
                        user: {
                            id: P.slice(f, f + h),
                            name: y(n, q),
                            displayName: y(A, D)
                        }
                    }
                }).then(function(I) {
                    var S = 0, B = null;
                    try {
                        var M = I.response, W = M.getPublicKey();
                        S = M.getPublicKeyAlgorithm();
                        W && (B = [ r(I.rawId), r(W), r(M.clientDataJSON) ]);
                    } catch (ha) {
                        console.warn("[cp6::auth] Couldn't read the credential", ha), B = null;
                    }
                    if (!B) return H();
                    Vb(a, 1, B[0][0], B[0][1], B[1][0], B[1][1], S, B[2][0], B[2][1]);
                    for (I = 0; I < B.length; ++I) ra(B[I][0]);
                }, function(I) {
                    console.warn("[cp6::auth] Credential request was rejected", I);
                    H();
                });
            } catch (I) {
                console.warn("[cp6::auth] Credential request failed", I), H();
            }
        },
        4618435: (a, b, c, d, e) => {
            function f(t) {
                t = new Uint8Array(t || 0);
                var v = ba(t.length || 1);
                X.set(t, v);
                return [ v, t.length ];
            }
            function h() {
                Wb(a, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            }
            var n = E;
            try {
                var q = k.cp6AuthAbortController;
                q && q.abort();
                n = (k.cp6AuthAbortController = new AbortController).signal;
            } catch (t) {}
            try {
                navigator.credentials.get({
                    signal: n,
                    mediation: "optional",
                    publicKey: {
                        challenge: P.slice(d, d + e),
                        rpId: y(b, c),
                        userVerification: "discouraged"
                    }
                }).then(function(t) {
                    var v = null;
                    try {
                        var A = t.response;
                        v = [ f(A.clientDataJSON), f(A.authenticatorData), f(A.signature), f(A.userHandle), f(t.rawId) ];
                    } catch (D) {
                        console.warn("[cp6::auth] Couldn't read the credential", D), v = null;
                    }
                    if (!v) return h();
                    Wb(a, 1, v[0][0], v[0][1], v[1][0], v[1][1], v[2][0], v[2][1], v[3][0], v[3][1], v[4][0], v[4][1]);
                    for (t = 0; t < v.length; ++t) ra(v[t][0]);
                }, function(t) {
                    console.warn("[cp6::auth] Credential request was rejected", t);
                    h();
                });
            } catch (t) {
                console.warn("[cp6::auth] Credential request failed", t), h();
            }
        },
        4619823: () => {
            try {
                navigator.credentials && navigator.credentials.preventSilentAccess && navigator.credentials.preventSilentAccess().catch(function() {});
            } catch (a) {}
        },
        4619999: (a, b, c, d, e, f, h, n) => {
            try {
                PublicKeyCredential.signalCurrentUserDetails && PublicKeyCredential.signalCurrentUserDetails({
                    rpId: y(a, b),
                    userId: y(c, d),
                    name: y(e, f),
                    displayName: y(h, n)
                }).catch(function() {});
            } catch (q) {}
        },
        4620284: (a, b, c, d) => {
            try {
                PublicKeyCredential.signalUnknownCredential && PublicKeyCredential.signalUnknownCredential({
                    rpId: y(a, b),
                    credentialId: y(c, d)
                }).catch(function() {});
            } catch (e) {}
        },
        4620506: () => {
            document.getElementById("canvas").style.cursor = "default";
        },
        4620570: () => {
            document.getElementById("canvas").style.cursor = "pointer";
        },
        4620634: () => {
            document.getElementById("canvas").style.cursor = "text";
        },
        4620695: a => {
            na[a].blur();
        },
        4620727: a => {
            na[a].focus();
        },
        4620760: a => {
            var b = document.createElement("input");
            b.type = "text";
            b.className = "textInput";
            b.value = y(a);
            b.style.position = "fixed";
            b.onfocus = function() {
                Cd(c);
            };
            document.getElementById("textInputContainer").appendChild(b);
            if (0 < Rb.length) {
                var c = Rb.pop();
                na[c] = b;
            } else c = na.length, na.push(b);
            return c;
        },
        4621192: (a, b, c, d, e, f, h, n, q, t, v, A, D) => {
            a = na[a];
            v = document.getElementById("canvas").width / (v ? window.innerHeight : window.innerWidth);
            a.maxLength = 0 > t ? null : t;
            a.disabled = !D;
            a.style.left = b / v + "px";
            a.style.top = c / v + "px";
            a.style.width = (d - 2 * q) / v + "px";
            a.style.height = e / v + "px";
            a.style.fontSize = (2048 * f | 0) / 2048 / v + "px";
            a.style.color = "rgb(" + (h >> 16) + ", " + (h >> 8 & 255) + ", " + (h & 255) + ")";
            a.style.paddingLeft = q / v + "px";
            a.style.paddingRight = q / v + "px";
            a.style.textAlign = A ? "center" : "start";
            n ? document.activeElement != a && a.focus() : document.activeElement == a && a.blur();
        },
        4621882: a => {
            document.getElementById("textInputContainer").removeChild(na[a]);
            na[a] = null;
            Rb.push(a);
        },
        4622025: (a, b) => {
            na[a].value = y(b);
        },
        4622086: (a, b, c) => {
            a = na[a];
            "backward" == a.selectionDirection ? (C[b >> 2] = a.selectionEnd, C[c >> 2] = a.selectionStart) : (C[b >> 2] = a.selectionStart, 
            C[c >> 2] = a.selectionEnd);
        },
        4622312: (a, b, c) => {
            a = na[a];
            b > c ? (a.selectionStart = c, a.selectionEnd = b, a.selectionDirection = "backward") : b < c ? (a.selectionStart = b, 
            a.selectionEnd = c, a.selectionDirection = "forward") : (a.selectionStart = a.selectionEnd = b, 
            a.selectionDirection = "none");
        },
        4622629: (a, b) => {
            a = na[a];
            return a.value != y(b) ? R(a.value) : 0;
        },
        4622740: a => {
            a = na[a];
            document.activeElement != a && a.focus();
        },
        4622819: a => !!(y(a) in window),
        4622862: (a, b, c) => !!window[y(a)][y(b)][y(c)],
        4622937: (a, b, c) => !!window[y(a)][y(b)][y(c)],
        4623012: (a, b, c) => !!window[y(a)][y(b)][y(c)],
        4623087: (a, b, c) => !!window[y(a)][y(b)][y(c)],
        4623162: (a, b, c) => !!window[y(a)][y(b)](y(c)),
        4623237: (a, b, c) => 0 < window[y(a)][y(b)](y(c)).length,
        4623321: a => y(a) in window,
        4623362: a => y(a) in window,
        4623403: a => y(a) in window,
        4623444: (a, b, c) => {
            a = x[a];
            if (!a) return !1;
            b = a[y(b)];
            if (!b) return !1;
            a = b.__proto__;
            try {
                b.__proto__ = Object.create(b), b++;
            } catch (d) {
                return -1 != (d + "").indexOf(y(c));
            } finally {
                try {
                    b.__proto__ = a;
                } catch (d) {}
            }
            return !1;
        },
        4623756: (a, b, c) => {
            a = window[y(a)][y(b)][y(c)];
            return !("function" == typeof a && li.apply(a).indexOf(!0));
        },
        4623848: (a, b, c) => {
            window[y(c)](y(a), function(d) {
                Xb(d[y(b)]);
            });
        },
        4623944: (a, b, c) => {
            window[y(c)](y(a), function(d) {
                Xb(d[y(b)]);
            });
        },
        4624040: a => {
            a = new RegExp(y(a));
            for (var b in window) if (a.test(b)) return !0;
            return !1;
        },
        4624147: (a, b) => !!window[y(a)][y(b)],
        4624204: () => "https:" == location.protocol,
        4624246: () => RegExp("Chrome/14[23].").test(window.navigator.userAgent),
        4624324: a => {
            a = setTimeout(function() {
                pb[b] = null;
                Sb.push(b);
                Dd(b);
            }, a);
            if (0 < Sb.length) {
                var b = Sb.pop();
                pb[b] = a;
            } else b = pb.length, pb.push(a);
            return b;
        },
        4624603: () => !!(window.googletag && "undefined" != typeof window.google_srt && window.aiptag && window.aiptag.cmd && window.aiptag.cmd.player && window.aiptag.cmd.player.push && window.aiptag.adplayer && window.aiptag.adplayer.startPreRoll),
        4624894: (a, b) => {
            window.localStorage[y(a)] = y(b);
        },
        4624956: a => {
            delete window.localStorage[y(a)];
        },
        4625006: a => R(window.localStorage[y(a)] || null),
        4625081: () => R(location.hostname),
        4625128: () => "undefined" != typeof window.Android,
        4625180: () => -1 != window.navigator.userAgent.indexOf("Android") && /\bwv\b/.test(window.navigator.userAgent),
        4625289: () => /webview/i.test(window.navigator.userAgent),
        4625345: () => /\(Linux; Android [0-9.]+; [^\)]*Build/i.test(window.navigator.userAgent),
        4625431: (a, b) => {
            Hd(a, b);
        },
        4625461: () => R(new URL(window.location).searchParams.get("state")),
        4625543: () => R(new URL(window.location).searchParams.get("code")),
        4625624: a => {
            a = new URL(y(a));
            var b = new URL(window.location), c = !1;
            a.searchParams.forEach(function(d, e) {
                -1 == b.searchParams.getAll(e).indexOf(d) && (c = !0);
            });
            return c ? !1 : !0;
        },
        4625892: () => {
            try {
                var a = new URL(window.location);
                a.searchParams.delete("state");
                a.searchParams.delete("code");
                a.searchParams.delete("oauth2");
                window.history.replaceState({}, document.title, a);
            } catch (b) {
                console.error(b);
            }
        },
        4626125: () => -1 != navigator.userAgent.indexOf("iPhone") || -1 != navigator.userAgent.indexOf("iPad") || -1 != navigator.userAgent.indexOf("Android") || -1 != navigator.userAgent.indexOf("Mobile") || -1 != navigator.userAgent.indexOf("Tablet"),
        4626367: () => -1 != navigator.userAgent.indexOf("iPad") || -1 != navigator.userAgent.indexOf("Tablet"),
        4626467: () => -1 != navigator.userAgent.indexOf("iPhone") || -1 != navigator.userAgent.indexOf("iPad") || -1 != navigator.userAgent.indexOf("Macintosh"),
        4626617: () => window.innerWidth < window.innerHeight,
        4626668: () => R(navigator.userAgent),
        4626717: () => R(document.referrer),
        4626764: () => R(navigator.language),
        4626812: () => {
            function a(n) {
                b || (b = !0, Ed(n));
            }
            var b = !1;
            try {
                var c = window.OfflineAudioContext || window.webkitOfflineAudioContext;
                if (c) {
                    var d = new c(1, 5e3, 44100), e = d.createOscillator();
                    e.type = "triangle";
                    e.frequency.value = 1e3;
                    var f = d.createDynamicsCompressor();
                    f.threshold.value = -50;
                    f.knee.value = 40;
                    f.ratio.value = 12;
                    f.attack.value = 0;
                    f.release.value = .25;
                    e.connect(f);
                    f.connect(d.destination);
                    e.start(0);
                    d.oncomplete = function(n) {
                        try {
                            var q = n.renderedBuffer.getChannelData(0);
                            n = 0;
                            for (var t = 4500; 5e3 > t; t++) n += Math.abs(q[t]);
                            a(n);
                        } catch (v) {
                            a(-2);
                        }
                    };
                    var h = d.startRendering();
                    if (h && h["catch"]) h["catch"](function() {
                        a(-2);
                    });
                    setTimeout(function() {
                        a(-3);
                    }, 3e3);
                } else a(-1);
            } catch (n) {
                a(-2);
            }
        },
        4627841: () => R(navigator.userAgent),
        4627890: () => R(navigator.language),
        4627938: () => R(navigator.vendor || ""),
        4627990: () => R((navigator.languages || []).join(",")),
        4628057: () => R(Array.prototype.slice.apply(window.navigator.mimeTypes).map(function(a) {
            return a.type + "," + a.suffixes;
        }).join(";")),
        4628206: () => R(Array.prototype.slice.apply(navigator.plugins).map(function(a) {
            return a.name;
        }).join(",")),
        4628327: () => Math.round(screen.width * window.devicePixelRatio),
        4628390: () => Math.round(screen.height * window.devicePixelRatio),
        4628454: () => Math.tanh(.6),
        4628481: () => Math.tanh(.7),
        4628508: () => Math.tanh(.8),
        4628535: () => R([ navigator.hardwareConcurrency, navigator.deviceMemory ].join("/")),
        4628636: () => {
            var a = "x";
            try {
                var b = window.Intl.DateTimeFormat().resolvedOptions(), c = new window.Intl.DateTimeFormat(E, {
                    hour: "numeric"
                }).resolvedOptions();
                a = [ b.locale, b.calendar, b.numberingSystem, c.hourCycle, 1234567.891.toLocaleString() ].join("/");
            } catch (d) {}
            return R(a);
        },
        4629010: () => {
            function a(G) {
                for (var I = [], S = 0; S < G.length; S++) I.push(G.charCodeAt(S));
                return b(I);
            }
            function b(G) {
                for (var I = 2166136261, S = 0; S < G.length; S++) I = Math.imul(I ^ G[S], 16777619);
                return (I >>> 0).toString(16);
            }
            var c = null;
            try {
                var d = document.createElement("canvas");
                d.width = 64;
                d.height = 32;
                c = d.getContext("webgl") || d.getContext("experimental-webgl");
            } catch (G) {}
            if (!c) return R("x");
            d = [];
            try {
                var e = c.getExtension("WEBGL_debug_renderer_info"), f = ("" + (c.getParameter(e ? e.UNMASKED_RENDERER_WEBGL : c.RENDERER) || "")).toLowerCase(), h = f.indexOf("angle ("), n = f.lastIndexOf(")");
                if (-1 != h && n > h) {
                    var q = f.substring(h + 7, n).split(", ");
                    f = 2 <= q.length ? q[1] : q[0];
                }
                f = f.replace("angle metal renderer: ", "");
                f = f.replace(RegExp("s+(direct3d|opengl|vulkan|d3dd).*$"), "");
                f = f.replace(RegExp("s*\bd+.d+[d.]*\b", "g"), "");
                d.push(f.trim());
            } catch (G) {
                d.push("e");
            }
            try {
                var t = (c.getSupportedExtensions() || []).sort();
                f = "MAX_TEXTURE_SIZE MAX_CUBE_MAP_TEXTURE_SIZE MAX_RENDERBUFFER_SIZE MAX_VIEWPORT_DIMS MAX_VERTEX_ATTRIBS MAX_VERTEX_UNIFORM_VECTORS MAX_FRAGMENT_UNIFORM_VECTORS MAX_VARYING_VECTORS MAX_COMBINED_TEXTURE_IMAGE_UNITS MAX_VERTEX_TEXTURE_IMAGE_UNITS MAX_TEXTURE_IMAGE_UNITS ALIASED_LINE_WIDTH_RANGE ALIASED_POINT_SIZE_RANGE".split(" ");
                for (e = 0; e < f.length; e++) {
                    var v = c.getParameter(c[f[e]]);
                    t.push(v && "object" == typeof v ? Array.prototype.slice.call(v).join(",") : "" + v);
                }
                v = [ "VERTEX_SHADER", "FRAGMENT_SHADER" ];
                f = "LOW_FLOAT MEDIUM_FLOAT HIGH_FLOAT LOW_INT MEDIUM_INT HIGH_INT".split(" ");
                for (e = 0; e < v.length; e++) for (h = 0; h < f.length; h++) {
                    var A = c.getShaderPrecisionFormat(c[v[e]], c[f[h]]);
                    t.push(A ? A.rangeMin + "," + A.rangeMax + "," + A.precision : "");
                }
                d.push(a(t.join("|")));
            } catch (G) {
                d.push("e");
            }
            try {
                t = function(G, I) {
                    G = c.createShader(G);
                    c.shaderSource(G, I);
                    c.compileShader(G);
                    return G;
                };
                var D = c.createProgram();
                c.attachShader(D, t(c.VERTEX_SHADER, "attribute vec2 p;varying vec2 v;void main(){v=p;gl_Position=vec4(p,0.0,1.0);}"));
                c.attachShader(D, t(c.FRAGMENT_SHADER, "precision mediump float;varying vec2 v;void main(){gl_FragColor=vec4(sin(v.x*7.0)*0.5+0.5,pow(abs(v.y),1.7),fract(v.x*v.y*13.0),1.0);}"));
                c.linkProgram(D);
                c.useProgram(D);
                c.bindBuffer(c.ARRAY_BUFFER, c.createBuffer());
                c.bufferData(c.ARRAY_BUFFER, new Float32Array([ -.9, -.8, .85, -.6, .1, .9 ]), c.STATIC_DRAW);
                var r = c.getAttribLocation(D, "p");
                c.enableVertexAttribArray(r);
                c.vertexAttribPointer(r, 2, c.FLOAT, !1, 0, 0);
                c.clearColor(0, 0, 0, 1);
                c.clear(c.COLOR_BUFFER_BIT);
                c.drawArrays(c.TRIANGLES, 0, 3);
                var H = new Uint8Array(8192);
                c.readPixels(0, 0, 64, 32, c.RGBA, c.UNSIGNED_BYTE, H);
                d.push(b(H));
            } catch (G) {
                d.push("e");
            }
            try {
                var F = c.getExtension("WEBGL_lose_context");
                F && F.loseContext();
            } catch (G) {}
            return R(d.join("\n"));
        },
        4632542: () => "fontBoundingBoxDescent" in window.TextMetrics.prototype,
        4632611: () => {
            var a = location.hostname;
            if ("florr.io" == a || a.endsWith(".florr.io")) a = "florr.io";
            return R(a);
        },
        4632750: () => "zh" == window.navigator.language.slice(0, 2),
        4632807: () => {
            try {
                return window.localStorage, !1;
            } catch (a) {
                return !0;
            }
        },
        4632879: a => {
            document.documentElement.lang = y(a).replace(/_/g, "-");
        },
        4632952: () => R(window.navigator.languages.join(",")),
        4633018: a => {
            document.documentElement.lang = y(a).replace(/_/g, "-");
        },
        4633091: () => {
            window.florrio = window.florrio || {};
            window.florrio.utils = window.florrio.utils || {};
            window.florrio.utils.uploadCustomLang = function() {
                window.showOpenFilePicker({
                    id: "custom-lang-upload",
                    multiple: !0,
                    excludeAcceptAllOption: !0,
                    types: [ {
                        description: "Translation files",
                        accept: {
                            "text/plain": [ ".txt" ]
                        }
                    } ]
                }).then(async function(a) {
                    a = (await Promise.all(a.map(async function(b) {
                        b = await b.getFile();
                        return "changelog.txt" == b.name ? (localStorage.setItem("florrio_custom_changelog", await b.text()), 
                        "") : await b.text();
                    }))).join("\n");
                    localStorage.setItem("florrio_custom_lang", a);
                    window.location.reload(!0);
                }).catch(function(a) {
                    console.error(a);
                });
            };
        },
        4633884: () => "https:" == location.protocol,
        4633926: () => "undefined" !== typeof AudioContext || "undefined" !== typeof webkitAudioContext ? !0 : !1,
        4634073: () => "undefined" !== typeof navigator.mediaDevices && "undefined" !== typeof navigator.mediaDevices.getUserMedia || "undefined" !== typeof navigator.webkitGetUserMedia ? !0 : !1,
        4634307: a => {
            "undefined" === typeof k.SDL2 && (k.SDL2 = {});
            var b = k.SDL2;
            a ? b.capture = {} : b.audio = {};
            b.Ug || ("undefined" !== typeof AudioContext ? b.Ug = new AudioContext : "undefined" !== typeof webkitAudioContext && (b.Ug = new webkitAudioContext), 
            b.Ug && Xh(b.Ug));
            return b.Ug === E ? -1 : 0;
        },
        4634800: () => k.SDL2.Ug.sampleRate,
        4634868: (a, b, c, d) => {
            function e() {}
            function f(n) {
                h.capture.Gi !== E && (clearTimeout(h.capture.Gi), h.capture.Gi = E);
                h.capture.$i = h.Ug.createMediaStreamSource(n);
                h.capture.fh = h.Ug.createScriptProcessor(b, a, 1);
                h.capture.fh.onaudioprocess = function(q) {
                    h !== E && h.capture !== E && (q.outputBuffer.getChannelData(0).fill(0), h.capture.pj = q.inputBuffer, 
                    Eb("vi", c, [ d ]));
                };
                h.capture.$i.connect(h.capture.fh);
                h.capture.fh.connect(h.Ug.destination);
                h.capture.stream = n;
            }
            var h = k.SDL2;
            h.capture.ej = h.Ug.createBuffer(a, b, h.Ug.sampleRate);
            h.capture.ej.getChannelData(0).fill(0);
            h.capture.Gi = setTimeout(function() {
                h.capture.pj = h.capture.ej;
                Eb("vi", c, [ d ]);
            }, b / h.Ug.sampleRate * 1e3);
            navigator.mediaDevices !== E && navigator.mediaDevices.getUserMedia !== E ? navigator.mediaDevices.getUserMedia({
                audio: !0,
                video: !1
            }).then(f).catch(e) : navigator.webkitGetUserMedia !== E && navigator.webkitGetUserMedia({
                audio: !0,
                video: !1
            }, f, e);
        },
        4636520: (a, b, c, d) => {
            var e = k.SDL2;
            e.audio.fh = e.Ug.createScriptProcessor(b, 0, a);
            e.audio.fh.onaudioprocess = function(f) {
                e !== E && e.audio !== E && (e.audio.mk = f.outputBuffer, Eb("vi", c, [ d ]));
            };
            e.audio.fh.connect(e.Ug.destination);
        },
        4636930: (a, b) => {
            for (var c = k.SDL2, d = c.capture.pj.numberOfChannels, e = 0; e < d; ++e) {
                var f = c.capture.pj.getChannelData(e);
                if (f.length != b) throw "Web Audio capture buffer length mismatch! Destination size: " + f.length + " samples vs expected " + b + " samples!";
                if (1 == d) for (var h = 0; h < b; ++h) Lc(a + 4 * h, f[h], "float"); else for (h = 0; h < b; ++h) Lc(a + 4 * (h * d + e), f[h], "float");
            }
        },
        4637535: (a, b) => {
            for (var c = k.SDL2, d = c.audio.mk.numberOfChannels, e = 0; e < d; ++e) {
                var f = c.audio.mk.getChannelData(e);
                if (f.length != b) throw "Web Audio output buffer length mismatch! Destination size: " + f.length + " samples vs expected " + b + " samples!";
                for (var h = 0; h < b; ++h) f[h] = L[a + (h * d + e << 2) >> 2];
            }
        },
        4638015: a => {
            var b = k.SDL2;
            if (a) {
                b.capture.Gi !== E && clearTimeout(b.capture.Gi);
                if (b.capture.stream !== E) {
                    a = b.capture.stream.getAudioTracks();
                    for (var c = 0; c < a.length; c++) b.capture.stream.removeTrack(a[c]);
                    b.capture.stream = E;
                }
                b.capture.fh !== E && (b.capture.fh.onaudioprocess = function() {}, b.capture.fh.disconnect(), 
                b.capture.fh = E);
                b.capture.$i !== E && (b.capture.$i.disconnect(), b.capture.$i = E);
                b.capture.ej !== E && (b.capture.ej = E);
                b.capture = E;
            } else b.audio.fh != E && (b.audio.fh.disconnect(), b.audio.fh = E), b.audio = E;
            b.Ug !== E && b.audio === E && b.capture === E && (b.Ug.close(), b.Ug = E);
        },
        4639187: (a, b, c) => {
            k.SDL2 || (k.SDL2 = {});
            var d = k.SDL2;
            d.sl !== k.canvas && (d.ph = k.createContext(k.canvas, !1, !0), d.sl = k.canvas);
            if (d.w !== a || d.Ql !== b || d.Tl !== d.ph) d.image = d.ph.createImageData(a, b), 
            d.w = a, d.Ql = b, d.Tl = d.ph;
            a = d.image.data;
            b = c >> 2;
            var e = 0;
            if ("undefined" !== typeof CanvasPixelArray && a instanceof CanvasPixelArray) for (c = a.length; e < c; ) {
                var f = m[b];
                a[e] = f & 255;
                a[e + 1] = f >> 8 & 255;
                a[e + 2] = f >> 16 & 255;
                a[e + 3] = 255;
                b++;
                e += 4;
            } else if (d.wl !== a && (d.vl = new Int32Array(a.buffer), d.xl = new Uint8Array(a.buffer), 
            d.wl = a), a = d.vl, c = a.length, a.set(m.subarray(b, b + c)), a = d.xl, b = 3, 
            e = b + 4 * c, 0 == c % 8) for (;b < e; ) a[b] = 255, b = b + 4 | 0, a[b] = 255, 
            b = b + 4 | 0, a[b] = 255, b = b + 4 | 0, a[b] = 255, b = b + 4 | 0, a[b] = 255, 
            b = b + 4 | 0, a[b] = 255, b = b + 4 | 0, a[b] = 255, b = b + 4 | 0, a[b] = 255, 
            b = b + 4 | 0; else for (;b < e; ) a[b] = 255, b = b + 4 | 0;
            d.ph.putImageData(d.image, 0, 0);
        },
        4640656: (a, b, c, d, e) => {
            var f = document.createElement("canvas");
            f.width = a;
            f.height = b;
            var h = f.getContext("2d");
            a = h.createImageData(a, b);
            b = a.data;
            e >>= 2;
            var n = 0, q;
            if ("undefined" !== typeof CanvasPixelArray && b instanceof CanvasPixelArray) for (q = b.length; n < q; ) {
                var t = m[e];
                b[n] = t & 255;
                b[n + 1] = t >> 8 & 255;
                b[n + 2] = t >> 16 & 255;
                b[n + 3] = t >> 24 & 255;
                e++;
                n += 4;
            } else b = new Int32Array(b.buffer), q = b.length, b.set(m.subarray(e, e + q));
            h.putImageData(a, 0, 0);
            c = 0 === c && 0 === d ? "url(" + f.toDataURL() + "), auto" : "url(" + f.toDataURL() + ") " + c + " " + d + ", auto";
            d = ba(c.length + 1);
            Q(c, d, c.length + 1);
            return d;
        },
        4641645: a => {
            k.canvas && (k.canvas.style.cursor = y(a));
        },
        4641728: () => {
            k.canvas && (k.canvas.style.cursor = "none");
        },
        4641797: () => window.innerWidth,
        4641827: () => window.innerHeight,
        4641858: (a, b) => {
            alert(y(a) + "\n\n" + y(b));
        },
        4641915: () => {
            var a = document.getElementById("xsolla-container");
            if (a) {
                var b = document.getElementById("xsolla-container2");
                b && (delete window.xsolla_window, delete a.dataset.active, b.removeChild(document.getElementById("xsolla-iframe")));
            }
        },
        4642221: () => R(window.navigator.language || ""),
        4642282: () => R((window.navigator.languages || []).join(",")),
        4642354: () => (new Date).getTimezoneOffset(),
        4642397: () => R(window.navigator.platform || ""),
        4642458: () => R((window.navigator.userAgent || "").replace(/[0-9.]/gm, "")),
        4642546: () => R(window.navigator.vendor || ""),
        4642605: () => window.navigator.hardwareConcurrency,
        4642654: () => {
            var a = document.getElementById("xsolla-container");
            return a ? !!a.dataset.active : !1;
        },
        4642783: a => {
            var b = document.getElementById("xsolla-container");
            if (b) {
                var c = document.getElementById("xsolla-container2");
                if (c) {
                    var d = document.createElement("iframe");
                    d.setAttribute("id", "xsolla-iframe");
                    d.setAttribute("src", y(a));
                    window.xsolla_window = d.contentWindow;
                    window.xsolla_listener_setup || (window.xsolla_listener_setup = !0, window.addEventListener("message", function(e) {
                        e.source == window.xsolla_window && console.log("Received xsolla message:", e);
                    }), (a = document.getElementById("xsolla-close")) && a.addEventListener("click", Fd));
                    b.dataset.active = "true";
                    c.appendChild(d);
                }
            }
        }
    }, db = [], O = {
        Hj: a => "/" === a.charAt(0),
        zm: a => /^(\/?|)([\s\S]*?)((?:\.{1,2}|[^\/]+?|)(\.[^.\/]*|))(?:[\/]*)$/.exec(a).slice(1),
        Nj: (a, b) => {
            for (var c = 0, d = a.length - 1; 0 <= d; d--) {
                var e = a[d];
                "." === e ? a.splice(d, 1) : ".." === e ? (a.splice(d, 1), c++) : c && (a.splice(d, 1), 
                c--);
            }
            if (b) for (;c; c--) a.unshift("..");
            return a;
        },
        normalize: a => {
            var b = O.Hj(a), c = "/" === a.substr(-1);
            (a = O.Nj(a.split("/").filter(d => !!d), !b).join("/")) || b || (a = ".");
            a && c && (a += "/");
            return (b ? "/" : "") + a;
        },
        dirname: a => {
            var b = O.zm(a);
            a = b[0];
            b = b[1];
            if (!a && !b) return ".";
            b && (b = b.substr(0, b.length - 1));
            return a + b;
        },
        Eh: a => {
            if ("/" === a) return "/";
            a = O.normalize(a);
            a = a.replace(/\/$/, "");
            var b = a.lastIndexOf("/");
            return -1 === b ? a : a.substr(b + 1);
        },
        join: function() {
            return O.normalize(Array.prototype.slice.call(arguments, 0).join("/"));
        },
        Nh: (a, b) => O.normalize(a + "/" + b)
    }, sa = {
        resolve: function() {
            for (var a = "", b = !1, c = arguments.length - 1; -1 <= c && !b; c--) {
                b = 0 <= c ? arguments[c] : g.Qi();
                if ("string" != typeof b) throw new TypeError("Arguments to path.resolve must be strings");
                if (!b) return "";
                a = b + "/" + a;
                b = O.Hj(b);
            }
            a = O.Nj(a.split("/").filter(d => !!d), !b).join("/");
            return (b ? "/" : "") + a || ".";
        },
        Sk: (a, b) => {
            function c(h) {
                for (var n = 0; n < h.length && "" === h[n]; n++) ;
                for (var q = h.length - 1; 0 <= q && "" === h[q]; q--) ;
                return n > q ? [] : h.slice(n, q - n + 1);
            }
            a = sa.resolve(a).substr(1);
            b = sa.resolve(b).substr(1);
            a = c(a.split("/"));
            b = c(b.split("/"));
            for (var d = Math.min(a.length, b.length), e = d, f = 0; f < d; f++) if (a[f] !== b[f]) {
                e = f;
                break;
            }
            d = [];
            for (f = e; f < a.length; f++) d.push("..");
            d = d.concat(b.slice(e));
            return d.join("/");
        }
    }, ua = {
        Zk: [],
        Ah: function() {},
        En: function() {},
        register: function(a, b) {
            ua.Zk[a] = {
                input: [],
                bh: [],
                fi: b
            };
            g.Sj(a, ua.Og);
        },
        Og: {
            open: function(a) {
                var b = ua.Zk[a.node.Ci];
                if (!b) throw new g.Ig(43);
                a.Tg = b;
                a.seekable = !1;
            },
            close: function(a) {
                a.Tg.fi.flush(a.Tg);
            },
            flush: function(a) {
                a.Tg.fi.flush(a.Tg);
            },
            read: function(a, b, c, d) {
                if (!a.Tg || !a.Tg.fi.Bk) throw new g.Ig(60);
                for (var e = 0, f = 0; f < d; f++) {
                    try {
                        var h = a.Tg.fi.Bk(a.Tg);
                    } catch (n) {
                        throw new g.Ig(29);
                    }
                    if (h === E && 0 === e) throw new g.Ig(6);
                    if (null === h || h === E) break;
                    e++;
                    b[c + f] = h;
                }
                e && (a.node.timestamp = Date.now());
                return e;
            },
            write: function(a, b, c, d) {
                if (!a.Tg || !a.Tg.fi.Pj) throw new g.Ig(60);
                try {
                    for (var e = 0; e < d; e++) a.Tg.fi.Pj(a.Tg, b[c + e]);
                } catch (f) {
                    throw new g.Ig(29);
                }
                d && (a.node.timestamp = Date.now());
                return e;
            }
        },
        zl: {
            Bk: function(a) {
                if (!a.input.length) {
                    var b = null;
                    "undefined" != typeof window && "function" == typeof window.prompt ? (b = window.prompt("Input: "), 
                    null !== b && (b += "\n")) : "function" == typeof readline && (b = readline(), null !== b && (b += "\n"));
                    if (!b) return null;
                    a.input = Gb(b, !0);
                }
                return a.input.shift();
            },
            Pj: function(a, b) {
                null === b || 10 === b ? (Pa(Ca(a.bh, 0)), a.bh = []) : 0 != b && a.bh.push(b);
            },
            flush: function(a) {
                a.bh && 0 < a.bh.length && (Pa(Ca(a.bh, 0)), a.bh = []);
            }
        },
        yl: {
            Pj: function(a, b) {
                null === b || 10 === b ? (ia(Ca(a.bh, 0)), a.bh = []) : 0 != b && a.bh.push(b);
            },
            flush: function(a) {
                a.bh && 0 < a.bh.length && (ia(Ca(a.bh, 0)), a.bh = []);
            }
        }
    }, K = {
        wh: null,
        Sg: function() {
            return K.createNode(null, "/", 16895, 0);
        },
        createNode: function(a, b, c, d) {
            if (g.Xl(c) || g.Yl(c)) throw new g.Ig(63);
            K.wh || (K.wh = {
                dir: {
                    node: {
                        th: K.Lg.th,
                        $g: K.Lg.$g,
                        Oh: K.Lg.Oh,
                        Ch: K.Lg.Ch,
                        Ei: K.Lg.Ei,
                        ji: K.Lg.ji,
                        Fi: K.Lg.Fi,
                        Di: K.Lg.Di,
                        Jh: K.Lg.Jh
                    },
                    stream: {
                        uh: K.Og.uh
                    }
                },
                file: {
                    node: {
                        th: K.Lg.th,
                        $g: K.Lg.$g
                    },
                    stream: {
                        uh: K.Og.uh,
                        read: K.Og.read,
                        write: K.Og.write,
                        ni: K.Og.ni,
                        ai: K.Og.ai,
                        di: K.Og.di
                    }
                },
                link: {
                    node: {
                        th: K.Lg.th,
                        $g: K.Lg.$g,
                        Sh: K.Lg.Sh
                    },
                    stream: {}
                },
                ik: {
                    node: {
                        th: K.Lg.th,
                        $g: K.Lg.$g
                    },
                    stream: g.ll
                }
            });
            c = g.createNode(a, b, c, d);
            g.Zg(c.mode) ? (c.Lg = K.wh.dir.node, c.Og = K.wh.dir.stream, c.Ng = {}) : g.isFile(c.mode) ? (c.Lg = K.wh.file.node, 
            c.Og = K.wh.file.stream, c.Rg = 0, c.Ng = null) : g.wi(c.mode) ? (c.Lg = K.wh.link.node, 
            c.Og = K.wh.link.stream) : g.Si(c.mode) && (c.Lg = K.wh.ik.node, c.Og = K.wh.ik.stream);
            c.timestamp = Date.now();
            a && (a.Ng[b] = c, a.timestamp = c.timestamp);
            return c;
        },
        bn: function(a) {
            return a.Ng ? a.Ng.subarray ? a.Ng.subarray(0, a.Rg) : new Uint8Array(a.Ng) : new Uint8Array(0);
        },
        tk: function(a, b) {
            var c = a.Ng ? a.Ng.length : 0;
            c >= b || (b = Math.max(b, c * (1048576 > c ? 2 : 1.125) >>> 0), 0 != c && (b = Math.max(b, 256)), 
            c = a.Ng, a.Ng = new Uint8Array(b), 0 < a.Rg && a.Ng.set(c.subarray(0, a.Rg), 0));
        },
        rm: function(a, b) {
            if (a.Rg != b) if (0 == b) a.Ng = null, a.Rg = 0; else {
                var c = a.Ng;
                a.Ng = new Uint8Array(b);
                c && a.Ng.set(c.subarray(0, Math.min(b, a.Rg)));
                a.Rg = b;
            }
        },
        Lg: {
            th: function(a) {
                var b = {};
                b.Cl = g.Si(a.mode) ? a.id : 1;
                b.Fj = a.id;
                b.mode = a.mode;
                b.gm = 1;
                b.uid = 0;
                b.Pl = 0;
                b.Ci = a.Ci;
                g.Zg(a.mode) ? b.size = 4096 : g.isFile(a.mode) ? b.size = a.Rg : b.size = g.wi(a.mode) ? a.link.length : 0;
                b.fk = new Date(a.timestamp);
                b.Lk = new Date(a.timestamp);
                b.lk = new Date(a.timestamp);
                b.gl = 4096;
                b.hl = Math.ceil(b.size / b.gl);
                return b;
            },
            $g: function(a, b) {
                b.mode !== E && (a.mode = b.mode);
                b.timestamp !== E && (a.timestamp = b.timestamp);
                b.size !== E && K.rm(a, b.size);
            },
            Oh: function() {
                throw g.xj[44];
            },
            Ch: function(a, b, c, d) {
                return K.createNode(a, b, c, d);
            },
            Ei: function(a, b, c) {
                if (g.Zg(a.mode)) {
                    try {
                        var d = g.Bh(b, c);
                    } catch (f) {}
                    if (d) for (var e in d.Ng) throw new g.Ig(55);
                }
                delete a.parent.Ng[a.name];
                a.parent.timestamp = Date.now();
                a.name = c;
                b.Ng[c] = a;
                b.timestamp = a.parent.timestamp;
                a.parent = b;
            },
            ji: function(a, b) {
                delete a.Ng[b];
                a.timestamp = Date.now();
            },
            Fi: function(a, b) {
                var c = g.Bh(a, b), d;
                for (d in c.Ng) throw new g.Ig(55);
                delete a.Ng[b];
                a.timestamp = Date.now();
            },
            Di: function(a) {
                var b = [ ".", ".." ], c;
                for (c in a.Ng) a.Ng.hasOwnProperty(c) && b.push(c);
                return b;
            },
            Jh: function(a, b, c) {
                a = K.createNode(a, b, 41471, 0);
                a.link = c;
                return a;
            },
            Sh: function(a) {
                if (!g.wi(a.mode)) throw new g.Ig(28);
                return a.link;
            }
        },
        Og: {
            read: function(a, b, c, d, e) {
                var f = a.node.Ng;
                if (e >= a.node.Rg) return 0;
                a = Math.min(a.node.Rg - e, d);
                if (8 < a && f.subarray) b.set(f.subarray(e, e + a), c); else for (d = 0; d < a; d++) b[c + d] = f[e + d];
                return a;
            },
            write: function(a, b, c, d, e, f) {
                if (!d) return 0;
                a = a.node;
                a.timestamp = Date.now();
                if (b.subarray && (!a.Ng || a.Ng.subarray)) {
                    if (f) return a.Ng = b.subarray(c, c + d), a.Rg = d;
                    if (0 === a.Rg && 0 === e) return a.Ng = b.slice(c, c + d), a.Rg = d;
                    if (e + d <= a.Rg) return a.Ng.set(b.subarray(c, c + d), e), d;
                }
                K.tk(a, e + d);
                if (a.Ng.subarray && b.subarray) a.Ng.set(b.subarray(c, c + d), e); else for (f = 0; f < d; f++) a.Ng[e + f] = b[c + f];
                a.Rg = Math.max(a.Rg, e + d);
                return d;
            },
            uh: function(a, b, c) {
                1 === c ? b += a.position : 2 === c && g.isFile(a.node.mode) && (b += a.node.Rg);
                if (0 > b) throw new g.Ig(28);
                return b;
            },
            ni: function(a, b, c) {
                K.tk(a.node, b + c);
                a.node.Rg = Math.max(a.node.Rg, b + c);
            },
            ai: function(a, b, c, d, e) {
                if (!g.isFile(a.node.mode)) throw new g.Ig(43);
                a = a.node.Ng;
                if (e & 2 || a.buffer !== Bd) {
                    if (0 < c || c + b < a.length) a = a.subarray ? a.subarray(c, c + b) : Array.prototype.slice.call(a, c, c + b);
                    c = !0;
                    ka();
                    b = void 0;
                    if (!b) throw new g.Ig(48);
                    X.set(a, b);
                } else c = !1, b = a.byteOffset;
                return {
                    xn: b,
                    Lm: c
                };
            },
            di: function(a, b, c, d, e) {
                if (!g.isFile(a.node.mode)) throw new g.Ig(43);
                if (e & 2) return 0;
                K.Og.write(a, b, 0, d, c, !1);
                return 0;
            }
        }
    }, g = {
        root: null,
        zi: [],
        qk: {},
        streams: [],
        em: 1,
        vh: null,
        nk: "/",
        Ej: !1,
        Ek: !0,
        Ig: null,
        xj: {},
        Hl: null,
        fj: 0,
        Qg: (a, b = {}) => {
            a = sa.resolve(g.Qi(), a);
            if (!a) return {
                path: "",
                node: null
            };
            b = Object.assign({
                vj: !0,
                Rj: 0
            }, b);
            if (8 < b.Rj) throw new g.Ig(32);
            a = O.Nj(a.split("/").filter(h => !!h), !1);
            for (var c = g.root, d = "/", e = 0; e < a.length; e++) {
                var f = e === a.length - 1;
                if (f && b.parent) break;
                c = g.Bh(c, a[e]);
                d = O.Nh(d, a[e]);
                g.Mh(c) && (!f || f && b.vj) && (c = c.yi.root);
                if (!f || b.sh) for (f = 0; g.wi(c.mode); ) if (c = g.Sh(d), d = sa.resolve(O.dirname(d), c), 
                c = g.Qg(d, {
                    Rj: b.Rj + 1
                }).node, 40 < f++) throw new g.Ig(32);
            }
            return {
                path: d,
                node: c
            };
        },
        Gh: a => {
            for (var b; ;) {
                if (g.Ti(a)) return a = a.Sg.Kk, b ? "/" !== a[a.length - 1] ? a + "/" + b : a + b : a;
                b = b ? a.name + "/" + b : a.name;
                a = a.parent;
            }
        },
        Cj: (a, b) => {
            for (var c = 0, d = 0; d < b.length; d++) c = (c << 5) - c + b.charCodeAt(d) | 0;
            return (a + c >>> 0) % g.vh.length;
        },
        Ck: a => {
            var b = g.Cj(a.parent.id, a.name);
            a.Qh = g.vh[b];
            g.vh[b] = a;
        },
        Dk: a => {
            var b = g.Cj(a.parent.id, a.name);
            if (g.vh[b] === a) g.vh[b] = a.Qh; else for (b = g.vh[b]; b; ) {
                if (b.Qh === a) {
                    b.Qh = a.Qh;
                    break;
                }
                b = b.Qh;
            }
        },
        Bh: (a, b) => {
            var c = g.$l(a);
            if (c) throw new g.Ig(c, a);
            for (c = g.vh[g.Cj(a.id, b)]; c; c = c.Qh) {
                var d = c.name;
                if (c.parent.id === a.id && d === b) return c;
            }
            return g.Oh(a, b);
        },
        createNode: (a, b, c, d) => {
            a = new g.el(a, b, c, d);
            g.Ck(a);
            return a;
        },
        tj: a => {
            g.Dk(a);
        },
        Ti: a => a === a.parent,
        Mh: a => !!a.yi,
        isFile: a => 32768 === (a & 61440),
        Zg: a => 16384 === (a & 61440),
        wi: a => 40960 === (a & 61440),
        Si: a => 8192 === (a & 61440),
        Xl: a => 24576 === (a & 61440),
        Yl: a => 4096 === (a & 61440),
        en: a => 49152 === (a & 49152),
        Jl: {
            r: 0,
            "r+": 2,
            w: 577,
            "w+": 578,
            a: 1089,
            "a+": 1090
        },
        cm: a => {
            var b = g.Jl[a];
            if ("undefined" == typeof b) throw Error("Unknown file open mode: " + a);
            return b;
        },
        uk: a => {
            var b = [ "r", "w", "rw" ][a & 3];
            a & 512 && (b += "w");
            return b;
        },
        Rh: (a, b) => {
            if (g.Ek) return 0;
            if (!b.includes("r") || a.mode & 292) {
                if (b.includes("w") && !(a.mode & 146) || b.includes("x") && !(a.mode & 73)) return 2;
            } else return 2;
            return 0;
        },
        $l: a => {
            var b = g.Rh(a, "x");
            return b ? b : a.Lg.Oh ? 0 : 2;
        },
        Lj: (a, b) => {
            try {
                return g.Bh(a, b), 20;
            } catch (c) {}
            return g.Rh(a, "wx");
        },
        Zi: (a, b, c) => {
            try {
                var d = g.Bh(a, b);
            } catch (e) {
                return e.rh;
            }
            if (a = g.Rh(a, "wx")) return a;
            if (c) {
                if (!g.Zg(d.mode)) return 54;
                if (g.Ti(d) || g.Gh(d) === g.Qi()) return 10;
            } else if (g.Zg(d.mode)) return 31;
            return 0;
        },
        am: (a, b) => a ? g.wi(a.mode) ? 32 : g.Zg(a.mode) && ("r" !== g.uk(b) || b & 512) ? 31 : g.Rh(a, g.uk(b)) : 44,
        fl: 4096,
        fm: (a = 0, b = g.fl) => {
            for (;a <= b; a++) if (!g.streams[a]) return a;
            throw new g.Ig(33);
        },
        Zh: a => g.streams[a],
        kk: (a, b, c) => {
            g.Ki || (g.Ki = function() {
                this.dj = {};
            }, g.Ki.prototype = {}, Object.defineProperties(g.Ki.prototype, {
                object: {
                    get: function() {
                        return this.node;
                    },
                    set: function(d) {
                        this.node = d;
                    }
                },
                flags: {
                    get: function() {
                        return this.dj.flags;
                    },
                    set: function(d) {
                        this.dj.flags = d;
                    }
                },
                position: {
                    get: function() {
                        return this.dj.position;
                    },
                    set: function(d) {
                        this.dj.position = d;
                    }
                }
            }));
            a = Object.assign(new g.Ki, a);
            b = g.fm(b, c);
            a.si = b;
            return g.streams[b] = a;
        },
        ml: a => {
            g.streams[a] = null;
        },
        ll: {
            open: a => {
                a.Og = g.Kl(a.node.Ci).Og;
                a.Og.open && a.Og.open(a);
            },
            uh: () => {
                throw new g.Ig(70);
            }
        },
        Jj: a => a >> 8,
        mn: a => a & 255,
        Ph: (a, b) => a << 8 | b,
        Sj: (a, b) => {
            g.qk[a] = {
                Og: b
            };
        },
        Kl: a => g.qk[a],
        Ak: a => {
            var b = [];
            for (a = [ a ]; a.length; ) {
                var c = a.pop();
                b.push(c);
                a.push.apply(a, c.zi);
            }
            return b;
        },
        Xk: (a, b) => {
            function c(h) {
                g.fj--;
                return b(h);
            }
            function d(h) {
                if (h) {
                    if (!d.Dl) return d.Dl = !0, c(h);
                } else ++f >= e.length && c(null);
            }
            "function" == typeof a && (b = a, a = !1);
            g.fj++;
            1 < g.fj && ia("warning: " + g.fj + " FS.syncfs operations in flight at once, probably just doing extra work");
            var e = g.Ak(g.root.Sg), f = 0;
            e.forEach(h => {
                if (!h.type.Xk) return d(null);
                h.type.Xk(h, a, d);
            });
        },
        Sg: (a, b, c) => {
            var d = "/" === c, e = !c;
            if (d && g.root) throw new g.Ig(10);
            if (!d && !e) {
                var f = g.Qg(c, {
                    vj: !1
                });
                c = f.path;
                f = f.node;
                if (g.Mh(f)) throw new g.Ig(10);
                if (!g.Zg(f.mode)) throw new g.Ig(54);
            }
            b = {
                type: a,
                vn: b,
                Kk: c,
                zi: []
            };
            a = a.Sg(b);
            a.Sg = b;
            b.root = a;
            d ? g.root = a : f && (f.yi = b, f.Sg && f.Sg.zi.push(b));
            return a;
        },
        Hn: a => {
            a = g.Qg(a, {
                vj: !1
            });
            if (!g.Mh(a.node)) throw new g.Ig(28);
            a = a.node;
            var b = a.yi, c = g.Ak(b);
            Object.keys(g.vh).forEach(d => {
                for (d = g.vh[d]; d; ) {
                    var e = d.Qh;
                    c.includes(d.Sg) && g.tj(d);
                    d = e;
                }
            });
            a.yi = null;
            a.Sg.zi.splice(a.Sg.zi.indexOf(b), 1);
        },
        Oh: (a, b) => a.Lg.Oh(a, b),
        Ch: (a, b, c) => {
            var d = g.Qg(a, {
                parent: !0
            }).node;
            a = O.Eh(a);
            if (!a || "." === a || ".." === a) throw new g.Ig(28);
            var e = g.Lj(d, a);
            if (e) throw new g.Ig(e);
            if (!d.Lg.Ch) throw new g.Ig(63);
            return d.Lg.Ch(d, a, b, c);
        },
        create: (a, b) => {
            b = b !== E ? b : 438;
            return g.Ch(a, b & 4095 | 32768, 0);
        },
        lh: (a, b) => {
            b = b !== E ? b : 511;
            return g.Ch(a, b & 1023 | 16384, 0);
        },
        nn: (a, b) => {
            a = a.split("/");
            for (var c = "", d = 0; d < a.length; ++d) if (a[d]) {
                c += "/" + a[d];
                try {
                    g.lh(c, b);
                } catch (e) {
                    if (20 != e.rh) throw e;
                }
            }
        },
        aj: (a, b, c) => {
            "undefined" == typeof c && (c = b, b = 438);
            return g.Ch(a, b | 8192, c);
        },
        Jh: (a, b) => {
            if (!sa.resolve(a)) throw new g.Ig(44);
            var c = g.Qg(b, {
                parent: !0
            }).node;
            if (!c) throw new g.Ig(44);
            b = O.Eh(b);
            var d = g.Lj(c, b);
            if (d) throw new g.Ig(d);
            if (!c.Lg.Jh) throw new g.Ig(63);
            return c.Lg.Jh(c, b, a);
        },
        Ei: (a, b) => {
            var c = O.dirname(a), d = O.dirname(b), e = O.Eh(a), f = O.Eh(b);
            var h = g.Qg(a, {
                parent: !0
            });
            var n = h.node;
            h = g.Qg(b, {
                parent: !0
            });
            h = h.node;
            if (!n || !h) throw new g.Ig(44);
            if (n.Sg !== h.Sg) throw new g.Ig(75);
            var q = g.Bh(n, e);
            a = sa.Sk(a, d);
            if ("." !== a.charAt(0)) throw new g.Ig(28);
            a = sa.Sk(b, c);
            if ("." !== a.charAt(0)) throw new g.Ig(55);
            try {
                var t = g.Bh(h, f);
            } catch (v) {}
            if (q !== t) {
                b = g.Zg(q.mode);
                if (e = g.Zi(n, e, b)) throw new g.Ig(e);
                if (e = t ? g.Zi(h, f, b) : g.Lj(h, f)) throw new g.Ig(e);
                if (!n.Lg.Ei) throw new g.Ig(63);
                if (g.Mh(q) || t && g.Mh(t)) throw new g.Ig(10);
                if (h !== n && (e = g.Rh(n, "w"))) throw new g.Ig(e);
                g.Dk(q);
                try {
                    n.Lg.Ei(q, h, f);
                } catch (v) {
                    throw v;
                } finally {
                    g.Ck(q);
                }
            }
        },
        Fi: a => {
            var b = g.Qg(a, {
                parent: !0
            }).node;
            a = O.Eh(a);
            var c = g.Bh(b, a), d = g.Zi(b, a, !0);
            if (d) throw new g.Ig(d);
            if (!b.Lg.Fi) throw new g.Ig(63);
            if (g.Mh(c)) throw new g.Ig(10);
            b.Lg.Fi(b, a);
            g.tj(c);
        },
        Di: a => {
            a = g.Qg(a, {
                sh: !0
            }).node;
            if (!a.Lg.Di) throw new g.Ig(54);
            return a.Lg.Di(a);
        },
        ji: a => {
            var b = g.Qg(a, {
                parent: !0
            }).node;
            if (!b) throw new g.Ig(44);
            a = O.Eh(a);
            var c = g.Bh(b, a), d = g.Zi(b, a, !1);
            if (d) throw new g.Ig(d);
            if (!b.Lg.ji) throw new g.Ig(63);
            if (g.Mh(c)) throw new g.Ig(10);
            b.Lg.ji(b, a);
            g.tj(c);
        },
        Sh: a => {
            a = g.Qg(a).node;
            if (!a) throw new g.Ig(44);
            if (!a.Lg.Sh) throw new g.Ig(28);
            return sa.resolve(g.Gh(a.parent), a.Lg.Sh(a));
        },
        stat: (a, b) => {
            a = g.Qg(a, {
                sh: !b
            }).node;
            if (!a) throw new g.Ig(44);
            if (!a.Lg.th) throw new g.Ig(63);
            return a.Lg.th(a);
        },
        kn: a => g.stat(a, !0),
        Ni: (a, b, c) => {
            a = "string" == typeof a ? g.Qg(a, {
                sh: !c
            }).node : a;
            if (!a.Lg.$g) throw new g.Ig(63);
            a.Lg.$g(a, {
                mode: b & 4095 | a.mode & -4096,
                timestamp: Date.now()
            });
        },
        fn: (a, b) => {
            g.Ni(a, b, !0);
        },
        Ym: (a, b) => {
            a = g.Zh(a);
            if (!a) throw new g.Ig(8);
            g.Ni(a.node, b);
        },
        hk: (a, b, c, d) => {
            a = "string" == typeof a ? g.Qg(a, {
                sh: !d
            }).node : a;
            if (!a.Lg.$g) throw new g.Ig(63);
            a.Lg.$g(a, {
                timestamp: Date.now()
            });
        },
        gn: (a, b, c) => {
            g.hk(a, b, c, !0);
        },
        Zm: (a, b, c) => {
            a = g.Zh(a);
            if (!a) throw new g.Ig(8);
            g.hk(a.node, b, c);
        },
        truncate: (a, b) => {
            if (0 > b) throw new g.Ig(28);
            a = "string" == typeof a ? g.Qg(a, {
                sh: !0
            }).node : a;
            if (!a.Lg.$g) throw new g.Ig(63);
            if (g.Zg(a.mode)) throw new g.Ig(31);
            if (!g.isFile(a.mode)) throw new g.Ig(28);
            var c = g.Rh(a, "w");
            if (c) throw new g.Ig(c);
            a.Lg.$g(a, {
                size: b,
                timestamp: Date.now()
            });
        },
        an: (a, b) => {
            a = g.Zh(a);
            if (!a) throw new g.Ig(8);
            if (0 === (a.flags & 2097155)) throw new g.Ig(28);
            g.truncate(a.node, b);
        },
        Jn: (a, b, c) => {
            a = g.Qg(a, {
                sh: !0
            }).node;
            a.Lg.$g(a, {
                timestamp: Math.max(b, c)
            });
        },
        open: (a, b, c) => {
            if ("" === a) throw new g.Ig(44);
            b = "string" == typeof b ? g.cm(b) : b;
            c = b & 64 ? ("undefined" == typeof c ? 438 : c) & 4095 | 32768 : 0;
            if ("object" == typeof a) var d = a; else {
                a = O.normalize(a);
                try {
                    d = g.Qg(a, {
                        sh: !(b & 131072)
                    }).node;
                } catch (f) {}
            }
            var e = !1;
            if (b & 64) if (d) {
                if (b & 128) throw new g.Ig(20);
            } else d = g.Ch(a, c, 0), e = !0;
            if (!d) throw new g.Ig(44);
            g.Si(d.mode) && (b &= -513);
            if (b & 65536 && !g.Zg(d.mode)) throw new g.Ig(54);
            if (!e && (c = g.am(d, b))) throw new g.Ig(c);
            b & 512 && !e && g.truncate(d, 0);
            b &= -131713;
            d = g.kk({
                node: d,
                path: g.Gh(d),
                flags: b,
                seekable: !0,
                position: 0,
                Og: d.Og,
                Fm: [],
                error: !1
            });
            d.Og.open && d.Og.open(d);
            !k.logReadFiles || b & 1 || (g.Qj || (g.Qj = {}), a in g.Qj || (g.Qj[a] = 1));
            return d;
        },
        close: a => {
            if (g.ui(a)) throw new g.Ig(8);
            a.Bj && (a.Bj = null);
            try {
                a.Og.close && a.Og.close(a);
            } catch (b) {
                throw b;
            } finally {
                g.ml(a.si);
            }
            a.si = null;
        },
        ui: a => null === a.si,
        uh: (a, b, c) => {
            if (g.ui(a)) throw new g.Ig(8);
            if (!a.seekable || !a.Og.uh) throw new g.Ig(70);
            if (0 != c && 1 != c && 2 != c) throw new g.Ig(28);
            a.position = a.Og.uh(a, b, c);
            a.Fm = [];
            return a.position;
        },
        read: (a, b, c, d, e) => {
            if (0 > d || 0 > e) throw new g.Ig(28);
            if (g.ui(a)) throw new g.Ig(8);
            if (1 === (a.flags & 2097155)) throw new g.Ig(8);
            if (g.Zg(a.node.mode)) throw new g.Ig(31);
            if (!a.Og.read) throw new g.Ig(28);
            var f = "undefined" != typeof e;
            if (!f) e = a.position; else if (!a.seekable) throw new g.Ig(70);
            b = a.Og.read(a, b, c, d, e);
            f || (a.position += b);
            return b;
        },
        write: (a, b, c, d, e, f) => {
            if (0 > d || 0 > e) throw new g.Ig(28);
            if (g.ui(a)) throw new g.Ig(8);
            if (0 === (a.flags & 2097155)) throw new g.Ig(8);
            if (g.Zg(a.node.mode)) throw new g.Ig(31);
            if (!a.Og.write) throw new g.Ig(28);
            a.seekable && a.flags & 1024 && g.uh(a, 0, 2);
            var h = "undefined" != typeof e;
            if (!h) e = a.position; else if (!a.seekable) throw new g.Ig(70);
            b = a.Og.write(a, b, c, d, e, f);
            h || (a.position += b);
            return b;
        },
        ni: (a, b, c) => {
            if (g.ui(a)) throw new g.Ig(8);
            if (0 > b || 0 >= c) throw new g.Ig(28);
            if (0 === (a.flags & 2097155)) throw new g.Ig(8);
            if (!g.isFile(a.node.mode) && !g.Zg(a.node.mode)) throw new g.Ig(43);
            if (!a.Og.ni) throw new g.Ig(138);
            a.Og.ni(a, b, c);
        },
        ai: (a, b, c, d, e) => {
            if (0 !== (d & 2) && 0 === (e & 2) && 2 !== (a.flags & 2097155)) throw new g.Ig(2);
            if (1 === (a.flags & 2097155)) throw new g.Ig(2);
            if (!a.Og.ai) throw new g.Ig(43);
            return a.Og.ai(a, b, c, d, e);
        },
        di: (a, b, c, d, e) => a && a.Og.di ? a.Og.di(a, b, c, d, e) : 0,
        sn: () => 0,
        Gj: (a, b, c) => {
            if (!a.Og.Gj) throw new g.Ig(59);
            return a.Og.Gj(a, b, c);
        },
        zn: (a, b = {}) => {
            b.flags = b.flags || 0;
            b.encoding = b.encoding || "binary";
            if ("utf8" !== b.encoding && "binary" !== b.encoding) throw Error('Invalid encoding type "' + b.encoding + '"');
            var c, d = g.open(a, b.flags);
            a = g.stat(a).size;
            var e = new Uint8Array(a);
            g.read(d, e, 0, a, 0);
            "utf8" === b.encoding ? c = Ca(e, 0) : "binary" === b.encoding && (c = e);
            g.close(d);
            return c;
        },
        Pn: (a, b, c = {}) => {
            c.flags = c.flags || 577;
            a = g.open(a, c.flags, c.mode);
            if ("string" == typeof b) {
                var d = new Uint8Array(La(b) + 1);
                b = Ka(b, d, 0, d.length);
                g.write(a, d, 0, b, E, c.jl);
            } else if (ArrayBuffer.isView(b)) g.write(a, b, 0, b.byteLength, E, c.jl); else throw Error("Unsupported data type");
            g.close(a);
        },
        Qi: () => g.nk,
        Nm: a => {
            a = g.Qg(a, {
                sh: !0
            });
            if (null === a.node) throw new g.Ig(44);
            if (!g.Zg(a.node.mode)) throw new g.Ig(54);
            var b = g.Rh(a.node, "x");
            if (b) throw new g.Ig(b);
            g.nk = a.path;
        },
        ol: () => {
            g.lh("/tmp");
            g.lh("/home");
            g.lh("/home/web_user");
        },
        nl: () => {
            g.lh("/dev");
            g.Sj(g.Ph(1, 3), {
                read: () => 0,
                write: (b, c, d, e) => e
            });
            g.aj("/dev/null", g.Ph(1, 3));
            ua.register(g.Ph(5, 0), ua.zl);
            ua.register(g.Ph(6, 0), ua.yl);
            g.aj("/dev/tty", g.Ph(5, 0));
            g.aj("/dev/tty1", g.Ph(6, 0));
            var a = Mc();
            g.Fh("/dev", "random", a);
            g.Fh("/dev", "urandom", a);
            g.lh("/dev/shm");
            g.lh("/dev/shm/tmp");
        },
        ql: () => {
            g.lh("/proc");
            var a = g.lh("/proc/self");
            g.lh("/proc/self/fd");
            g.Sg({
                Sg: () => {
                    var b = g.createNode(a, "fd", 16895, 73);
                    b.Lg = {
                        Oh: (c, d) => {
                            var e = g.Zh(+d);
                            if (!e) throw new g.Ig(8);
                            c = {
                                parent: null,
                                Sg: {
                                    Kk: "fake"
                                },
                                Lg: {
                                    Sh: () => e.path
                                }
                            };
                            return c.parent = c;
                        }
                    };
                    return b;
                }
            }, {}, "/proc/self/fd");
        },
        rl: () => {
            k.stdin ? g.Fh("/dev", "stdin", k.stdin) : g.Jh("/dev/tty", "/dev/stdin");
            k.stdout ? g.Fh("/dev", "stdout", null, k.stdout) : g.Jh("/dev/tty", "/dev/stdout");
            k.stderr ? g.Fh("/dev", "stderr", null, k.stderr) : g.Jh("/dev/tty1", "/dev/stderr");
            g.open("/dev/stdin", 0);
            g.open("/dev/stdout", 1);
            g.open("/dev/stderr", 1);
        },
        sk: () => {
            g.Ig || (g.Ig = function(a, b) {
                this.node = b;
                this.vm = function(c) {
                    this.rh = c;
                };
                this.vm(a);
                this.message = "FS error";
            }, g.Ig.prototype = Error(), g.Ig.prototype.constructor = g.Ig, [ 44 ].forEach(a => {
                g.xj[a] = new g.Ig(a);
                g.xj[a].stack = "<generic error, no stack>";
            }));
        },
        Xj: () => {
            g.sk();
            g.vh = Array(4096);
            g.Sg(K, {}, "/");
            g.ol();
            g.nl();
            g.ql();
            g.Hl = {
                MEMFS: K
            };
        },
        Ah: (a, b, c) => {
            g.Ah.Ej = !0;
            g.sk();
            k.stdin = a || k.stdin;
            k.stdout = b || k.stdout;
            k.stderr = c || k.stderr;
            g.rl();
        },
        yn: () => {
            g.Ah.Ej = !1;
            for (var a = 0; a < g.streams.length; a++) {
                var b = g.streams[a];
                b && g.close(b);
            }
        },
        zj: (a, b) => {
            var c = 0;
            a && (c |= 365);
            b && (c |= 146);
            return c;
        },
        $m: (a, b) => {
            a = g.lj(a, b);
            return a.uj ? a.object : null;
        },
        lj: (a, b) => {
            try {
                var c = g.Qg(a, {
                    sh: !b
                });
                a = c.path;
            } catch (e) {}
            var d = {
                Ti: !1,
                uj: !1,
                error: 0,
                name: null,
                path: null,
                object: null,
                hm: !1,
                jm: null,
                im: null
            };
            try {
                c = g.Qg(a, {
                    parent: !0
                }), d.hm = !0, d.jm = c.path, d.im = c.node, d.name = O.Eh(a), c = g.Qg(a, {
                    sh: !b
                }), d.uj = !0, d.path = c.path, d.object = c.node, d.name = c.node.name, d.Ti = "/" === c.path;
            } catch (e) {
                d.error = e.rh;
            }
            return d;
        },
        Rm: (a, b) => {
            a = "string" == typeof a ? a : g.Gh(a);
            for (b = b.split("/").reverse(); b.length; ) {
                var c = b.pop();
                if (c) {
                    var d = O.Nh(a, c);
                    try {
                        g.lh(d);
                    } catch (e) {}
                    a = d;
                }
            }
            return d;
        },
        pl: (a, b, c, d, e) => {
            a = O.Nh("string" == typeof a ? a : g.Gh(a), b);
            return g.create(a, g.zj(d, e));
        },
        jk: (a, b, c, d, e, f) => {
            var h = b;
            a && (a = "string" == typeof a ? a : g.Gh(a), h = b ? O.Nh(a, b) : a);
            a = g.zj(d, e);
            h = g.create(h, a);
            if (c) {
                if ("string" == typeof c) {
                    b = Array(c.length);
                    d = 0;
                    for (e = c.length; d < e; ++d) b[d] = c.charCodeAt(d);
                    c = b;
                }
                g.Ni(h, a | 146);
                b = g.open(h, 577);
                g.write(b, c, 0, c.length, 0, f);
                g.close(b);
                g.Ni(h, a);
            }
            return h;
        },
        Fh: (a, b, c, d) => {
            a = O.Nh("string" == typeof a ? a : g.Gh(a), b);
            b = g.zj(!!c, !!d);
            g.Fh.Jj || (g.Fh.Jj = 64);
            var e = g.Ph(g.Fh.Jj++, 0);
            g.Sj(e, {
                open: f => {
                    f.seekable = !1;
                },
                close: () => {
                    d && d.buffer && d.buffer.length && d(10);
                },
                read: (f, h, n, q) => {
                    for (var t = 0, v = 0; v < q; v++) {
                        try {
                            var A = c();
                        } catch (D) {
                            throw new g.Ig(29);
                        }
                        if (A === E && 0 === t) throw new g.Ig(6);
                        if (null === A || A === E) break;
                        t++;
                        h[n + v] = A;
                    }
                    t && (f.node.timestamp = Date.now());
                    return t;
                },
                write: (f, h, n, q) => {
                    for (var t = 0; t < q; t++) try {
                        d(h[n + t]);
                    } catch (v) {
                        throw new g.Ig(29);
                    }
                    q && (f.node.timestamp = Date.now());
                    return t;
                }
            });
            return g.aj(a, b, e);
        },
        wj: a => {
            if (a.Gk || a.Zl || a.link || a.Ng) return !0;
            if ("undefined" != typeof XMLHttpRequest) throw Error("Lazy loading should have been performed (contents set) in createLazyFile, but it was not. Lazy loading only works in web workers. Use --embed-file or --preload-file in emcc on the main thread.");
            if (zd) try {
                a.Ng = Gb(zd(a.url), !0), a.Rg = a.Ng.length;
            } catch (b) {
                throw new g.Ig(29);
            } else throw Error("Cannot load without read() or XMLHttpRequest.");
        },
        Qm: (a, b, c, d, e) => {
            if ("undefined" != typeof XMLHttpRequest) throw "Cannot do synchronous binary XHRs outside webworkers in modern browsers. Use --embed-file or --preload-file in emcc";
            c = {
                Gk: !1,
                url: c
            };
            var f = g.pl(a, b, c, d, e);
            c.Ng ? f.Ng = c.Ng : c.url && (f.Ng = null, f.url = c.url);
            Object.defineProperties(f, {
                Rg: {
                    get: function() {
                        return this.Ng.length;
                    }
                }
            });
            var h = {};
            Object.keys(f.Og).forEach(n => {
                var q = f.Og[n];
                h[n] = function() {
                    g.wj(f);
                    return q.apply(null, arguments);
                };
            });
            h.read = (n, q, t, v, A) => {
                g.wj(f);
                n = n.node.Ng;
                if (A >= n.length) q = 0; else {
                    v = Math.min(n.length - A, v);
                    if (n.slice) for (var D = 0; D < v; D++) q[t + D] = n[A + D]; else for (D = 0; D < v; D++) q[t + D] = n.get(A + D);
                    q = v;
                }
                return q;
            };
            h.ai = () => {
                g.wj(f);
                ka();
                throw new g.Ig(48);
            };
            f.Og = h;
            return f;
        },
        Sm: (a, b, c, d, e, f, h, n, q, t) => {
            function v(r) {
                function H(F) {
                    t && t();
                    n || g.jk(a, b, F, d, e, q);
                    f && f();
                    Da(D);
                }
                u.Rl(r, A, H, () => {
                    h && h();
                    Da(D);
                }) || H(r);
            }
            var A = b ? sa.resolve(O.Nh(a, b)) : a, D = "cp " + A;
            ab(D);
            "string" == typeof c ? Yh(c, r => v(r), h) : v(c);
        },
        indexedDB: () => window.indexedDB || window.mozIndexedDB || window.webkitIndexedDB || window.msIndexedDB,
        ck: () => "EM_FS_" + window.location.pathname,
        dk: 20,
        li: "FILE_DATA",
        Dn: (a, b, c) => {
            b = b || (() => {});
            c = c || (() => {});
            var d = g.indexedDB();
            try {
                var e = d.open(g.ck(), g.dk);
            } catch (f) {
                return c(f);
            }
            e.onupgradeneeded = () => {
                Pa("creating db");
                e.result.createObjectStore(g.li);
            };
            e.onsuccess = () => {
                var f = e.result.transaction([ g.li ], "readwrite"), h = f.objectStore(g.li), n = 0, q = 0, t = a.length;
                a.forEach(v => {
                    v = h.put(g.lj(v).object.Ng, v);
                    v.onsuccess = () => {
                        n++;
                        n + q == t && (0 == q ? b() : c());
                    };
                    v.onerror = () => {
                        q++;
                        n + q == t && (0 == q ? b() : c());
                    };
                });
                f.onerror = c;
            };
            e.onerror = c;
        },
        hn: (a, b, c) => {
            b = b || (() => {});
            c = c || (() => {});
            var d = g.indexedDB();
            try {
                var e = d.open(g.ck(), g.dk);
            } catch (f) {
                return c(f);
            }
            e.onupgradeneeded = c;
            e.onsuccess = () => {
                var f = e.result;
                try {
                    var h = f.transaction([ g.li ], "readonly");
                } catch (A) {
                    c(A);
                    return;
                }
                var n = h.objectStore(g.li), q = 0, t = 0, v = a.length;
                a.forEach(A => {
                    var D = n.get(A);
                    D.onsuccess = () => {
                        g.lj(A).uj && g.ji(A);
                        g.jk(O.dirname(A), O.Eh(A), D.result, !0, !0, !0);
                        q++;
                        q + t == v && (0 == t ? b() : c());
                    };
                    D.onerror = () => {
                        t++;
                        q + t == v && (0 == t ? b() : c());
                    };
                });
                h.onerror = c;
            };
            e.onerror = c;
        }
    }, ca = {
        Km: 5,
        il: function(a, b, c) {
            if (O.Hj(b)) return b;
            if (-100 === a) a = g.Qi(); else {
                a = g.Zh(a);
                if (!a) throw new g.Ig(8);
                a = a.path;
            }
            if (0 == b.length) {
                if (!c) throw new g.Ig(44);
                return a;
            }
            return O.Nh(a, b);
        },
        Wm: function(a, b, c) {
            try {
                var d = a(b);
            } catch (e) {
                if (e && e.node && O.normalize(b) !== O.normalize(g.Gh(e.node))) return -54;
                throw e;
            }
            m[c >> 2] = d.Cl;
            m[c + 4 >> 2] = 0;
            m[c + 8 >> 2] = d.Fj;
            m[c + 12 >> 2] = d.mode;
            m[c + 16 >> 2] = d.gm;
            m[c + 20 >> 2] = d.uid;
            m[c + 24 >> 2] = d.Pl;
            m[c + 28 >> 2] = d.Ci;
            m[c + 32 >> 2] = 0;
            Z = [ d.size >>> 0, (J = d.size, 1 <= +Math.abs(J) ? 0 < J ? (Math.min(+Math.floor(J / 4294967296), 4294967295) | 0) >>> 0 : ~~+Math.ceil((J - +(~~J >>> 0)) / 4294967296) >>> 0 : 0) ];
            m[c + 40 >> 2] = Z[0];
            m[c + 44 >> 2] = Z[1];
            m[c + 48 >> 2] = 4096;
            m[c + 52 >> 2] = d.hl;
            Z = [ Math.floor(d.fk.getTime() / 1e3) >>> 0, (J = Math.floor(d.fk.getTime() / 1e3), 
            1 <= +Math.abs(J) ? 0 < J ? (Math.min(+Math.floor(J / 4294967296), 4294967295) | 0) >>> 0 : ~~+Math.ceil((J - +(~~J >>> 0)) / 4294967296) >>> 0 : 0) ];
            m[c + 56 >> 2] = Z[0];
            m[c + 60 >> 2] = Z[1];
            m[c + 64 >> 2] = 0;
            Z = [ Math.floor(d.Lk.getTime() / 1e3) >>> 0, (J = Math.floor(d.Lk.getTime() / 1e3), 
            1 <= +Math.abs(J) ? 0 < J ? (Math.min(+Math.floor(J / 4294967296), 4294967295) | 0) >>> 0 : ~~+Math.ceil((J - +(~~J >>> 0)) / 4294967296) >>> 0 : 0) ];
            m[c + 72 >> 2] = Z[0];
            m[c + 76 >> 2] = Z[1];
            m[c + 80 >> 2] = 0;
            Z = [ Math.floor(d.lk.getTime() / 1e3) >>> 0, (J = Math.floor(d.lk.getTime() / 1e3), 
            1 <= +Math.abs(J) ? 0 < J ? (Math.min(+Math.floor(J / 4294967296), 4294967295) | 0) >>> 0 : ~~+Math.ceil((J - +(~~J >>> 0)) / 4294967296) >>> 0 : 0) ];
            m[c + 88 >> 2] = Z[0];
            m[c + 92 >> 2] = Z[1];
            m[c + 96 >> 2] = 0;
            Z = [ d.Fj >>> 0, (J = d.Fj, 1 <= +Math.abs(J) ? 0 < J ? (Math.min(+Math.floor(J / 4294967296), 4294967295) | 0) >>> 0 : ~~+Math.ceil((J - +(~~J >>> 0)) / 4294967296) >>> 0 : 0) ];
            m[c + 104 >> 2] = Z[0];
            m[c + 108 >> 2] = Z[1];
            return 0;
        },
        Vm: function(a, b, c, d, e) {
            g.di(b, P.slice(a, a + c), e, c, d);
        },
        ki: E,
        get: function() {
            ca.ki += 4;
            return m[ca.ki - 4 >> 2];
        },
        Ol: function(a) {
            return y(a);
        },
        $h: function(a) {
            a = g.Zh(a);
            if (!a) throw new g.Ig(8);
            return a;
        }
    };
    var Hb = () => performance.now();
    var u = {
        Kg: {
            Uj: !1,
            Ih: null,
            method: "",
            Wh: 0,
            Xh: null,
            mj: 0,
            gj: 0,
            hj: 0,
            qj: 0,
            Qk: [],
            pause: function() {
                u.Kg.Ih = null;
                u.Kg.Wh++;
            },
            resume: function() {
                u.Kg.Wh++;
                var a = u.Kg.gj, b = u.Kg.hj, c = u.Kg.Xh;
                u.Kg.Xh = null;
                Pc(c, 0, !1, u.Kg.mj, !0);
                Oa(a, b);
                u.Kg.Ih();
            },
            Hm: function() {
                if (k.setStatus) {
                    var a = k.statusMessage || "Please wait...", b = u.Kg.Tj, c = u.Kg.Xm;
                    b ? b < c ? k.setStatus(a + " (" + (c - b) + "/" + c + ")") : k.setStatus(a) : k.setStatus("");
                }
            },
            tm: function(a) {
                Ea || k.preMainLoop && !1 === k.preMainLoop() || (eb(a), k.postMainLoop && k.postMainLoop());
            }
        },
        vi: !1,
        Oj: !1,
        Jk: [],
        On: [],
        Ah: function() {
            function a() {
                u.Oj = document.pointerLockElement === k.canvas || document.mozPointerLockElement === k.canvas || document.webkitPointerLockElement === k.canvas || document.msPointerLockElement === k.canvas;
            }
            k.preloadPlugins || (k.preloadPlugins = []);
            if (!u.Wl) {
                u.Wl = !0;
                try {
                    u.Ri = !0;
                } catch (c) {
                    u.Ri = !1, ia("warning: no blob constructor, cannot create blobs with mimetypes");
                }
                u.BlobBuilder = "undefined" != typeof MozBlobBuilder ? MozBlobBuilder : "undefined" != typeof WebKitBlobBuilder ? WebKitBlobBuilder : u.Ri ? null : ia("warning: no BlobBuilder");
                u.Li = "undefined" != typeof window ? window.URL ? window.URL : window.webkitURL : E;
                k.Mk || "undefined" != typeof u.Li || (ia("warning: Browser does not support creating object URLs. Built-in browser image decoding will not be available."), 
                k.Mk = !0);
                k.preloadPlugins.push({
                    canHandle: function(c) {
                        return !k.Mk && /\.(jpg|jpeg|png|bmp)$/i.test(c);
                    },
                    handle: function(c, d, e, f) {
                        var h = null;
                        if (u.Ri) try {
                            h = new Blob([ c ], {
                                type: u.yj(d)
                            }), h.size !== c.length && (h = new Blob([ new Uint8Array(c).buffer ], {
                                type: u.yj(d)
                            }));
                        } catch (t) {
                            Qa("Blob constructor present but fails: " + t + "; falling back to blob builder");
                        }
                        h || (h = new u.BlobBuilder, h.append(new Uint8Array(c).buffer), h = h.getBlob());
                        var n = u.Li.createObjectURL(h), q = new Image;
                        q.onload = () => {
                            q.complete || ka("Image " + d + " could not be decoded");
                            var t = document.createElement("canvas");
                            t.width = q.width;
                            t.height = q.height;
                            t.getContext("2d").drawImage(q, 0, 0);
                            u.Li.revokeObjectURL(n);
                            e && e(c);
                        };
                        q.onerror = () => {
                            Pa("Image " + n + " could not be decoded");
                            f && f();
                        };
                        q.src = n;
                    }
                });
                k.preloadPlugins.push({
                    canHandle: function(c) {
                        return !k.tn && c.substr(-4) in {
                            ".ogg": 1,
                            ".wav": 1,
                            ".mp3": 1
                        };
                    },
                    handle: function(c, d, e, f) {
                        function h() {
                            q || (q = !0, e && e(c));
                        }
                        function n() {
                            q || (q = !0, new Audio, f && f());
                        }
                        var q = !1;
                        if (u.Ri) {
                            try {
                                var t = new Blob([ c ], {
                                    type: u.yj(d)
                                });
                            } catch (A) {
                                return n();
                            }
                            t = u.Li.createObjectURL(t);
                            var v = new Audio;
                            v.addEventListener("canplaythrough", () => h(v), !1);
                            v.onerror = function() {
                                if (!q) {
                                    ia("warning: browser could not fully decode audio " + d + ", trying slower base64 approach");
                                    for (var A = "", D = 0, r = 0, H = 0; H < c.length; H++) for (D = D << 8 | c[H], 
                                    r += 8; 6 <= r; ) {
                                        var F = D >> r - 6 & 63;
                                        r -= 6;
                                        A += "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"[F];
                                    }
                                    2 == r ? (A += "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"[(D & 3) << 4], 
                                    A += "==") : 4 == r && (A += "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"[(D & 15) << 2], 
                                    A += "=");
                                    v.src = "data:audio/x-" + d.substr(-3) + ";base64," + A;
                                    h(v);
                                }
                            };
                            v.src = t;
                            Qc(function() {
                                h(v);
                            }, 1e4);
                        } else return n();
                    }
                });
                var b = k.canvas;
                b && (b.requestPointerLock = b.requestPointerLock || b.mozRequestPointerLock || b.webkitRequestPointerLock || b.msRequestPointerLock || (() => {}), 
                b.exitPointerLock = document.exitPointerLock || document.mozExitPointerLock || document.webkitExitPointerLock || document.msExitPointerLock || (() => {}), 
                b.exitPointerLock = b.exitPointerLock.bind(document), document.addEventListener("pointerlockchange", a, !1), 
                document.addEventListener("mozpointerlockchange", a, !1), document.addEventListener("webkitpointerlockchange", a, !1), 
                document.addEventListener("mspointerlockchange", a, !1), k.elementPointerLock && b.addEventListener("click", c => {
                    !u.Oj && k.canvas.requestPointerLock && (k.canvas.requestPointerLock(), c.preventDefault());
                }, !1));
            }
        },
        Rl: function(a, b, c, d) {
            u.Ah();
            var e = !1;
            k.preloadPlugins.forEach(function(f) {
                !e && f.canHandle(b) && (f.handle(a, b, c, d), e = !0);
            });
            return e;
        },
        pi: function(a, b, c, d) {
            if (b && k.ph && a == k.canvas) return k.ph;
            var e;
            if (b) {
                var f = {
                    antialias: !1,
                    alpha: !1,
                    Kj: 2
                };
                if (d) for (var h in d) f[h] = d[h];
                if ("undefined" != typeof p && (e = p.pi(a, f))) var n = p.getContext(e).Dh;
            } else n = a.getContext("2d");
            if (!n) return null;
            c && (b || "undefined" == typeof l || ka("cannot set in module if GLctx is used, but we are a non-GL context that would replace it"), 
            k.ph = n, b && p.xi(e), k.Im = b, u.Jk.forEach(function(q) {
                q();
            }), u.Ah());
            return n;
        },
        Tm: function() {},
        xk: !1,
        Vi: E,
        hi: E,
        requestFullscreen: function(a, b) {
            function c() {
                u.vi = !1;
                var f = d.parentNode;
                (document.fullscreenElement || document.mozFullScreenElement || document.msFullscreenElement || document.webkitFullscreenElement || document.webkitCurrentFullScreenElement) === f ? (d.exitFullscreen = u.exitFullscreen, 
                u.Vi && d.requestPointerLock(), u.vi = !0, u.hi ? u.wm() : u.Ji(d)) : (f.parentNode.insertBefore(d, f), 
                f.parentNode.removeChild(f), u.hi ? u.xm() : u.Ji(d));
                if (k.onFullScreen) k.onFullScreen(u.vi);
                if (k.onFullscreen) k.onFullscreen(u.vi);
            }
            u.Vi = a;
            u.hi = b;
            "undefined" == typeof u.Vi && (u.Vi = !0);
            "undefined" == typeof u.hi && (u.hi = !1);
            var d = k.canvas;
            u.xk || (u.xk = !0, document.addEventListener("fullscreenchange", c, !1), document.addEventListener("mozfullscreenchange", c, !1), 
            document.addEventListener("webkitfullscreenchange", c, !1), document.addEventListener("MSFullscreenChange", c, !1));
            var e = document.createElement("div");
            d.parentNode.insertBefore(e, d);
            e.appendChild(d);
            e.requestFullscreen = e.requestFullscreen || e.mozRequestFullScreen || e.msRequestFullscreen || (e.webkitRequestFullscreen ? () => e.webkitRequestFullscreen(Element.ALLOW_KEYBOARD_INPUT) : null) || (e.webkitRequestFullScreen ? () => e.webkitRequestFullScreen(Element.ALLOW_KEYBOARD_INPUT) : null);
            e.requestFullscreen();
        },
        exitFullscreen: function() {
            if (!u.vi) return !1;
            (document.exitFullscreen || document.cancelFullScreen || document.mozCancelFullScreen || document.msExitFullscreen || document.webkitCancelFullScreen || function() {}).apply(document, []);
            return !0;
        },
        ei: 0,
        Gl: function(a) {
            var b = Date.now();
            if (0 === u.ei) u.ei = b + 1e3 / 60; else for (;b + 2 >= u.ei; ) u.ei += 1e3 / 60;
            setTimeout(a, Math.max(u.ei - b, 0));
        },
        requestAnimationFrame: function(a) {
            if ("function" == typeof requestAnimationFrame) requestAnimationFrame(a); else {
                var b = u.Gl;
                b(a);
            }
        },
        Cn: function(a) {
            return Qc(a);
        },
        Bn: function(a) {
            return u.requestAnimationFrame(function() {
                eb(a);
            });
        },
        yj: function(a) {
            return {
                jpg: "image/jpeg",
                jpeg: "image/jpeg",
                png: "image/png",
                bmp: "image/bmp",
                ogg: "audio/ogg",
                wav: "audio/wav",
                mp3: "audio/mpeg"
            }[a.substr(a.lastIndexOf(".") + 1)];
        },
        getUserMedia: function(a) {
            window.getUserMedia || (window.getUserMedia = navigator.getUserMedia || navigator.mozGetUserMedia);
            window.getUserMedia(a);
        },
        Ll: function(a) {
            return a.movementX || a.mozMovementX || a.webkitMovementX || 0;
        },
        Ml: function(a) {
            return a.movementY || a.mozMovementY || a.webkitMovementY || 0;
        },
        cn: function(a) {
            switch (a.type) {
              case "DOMMouseScroll":
                var b = a.detail / 3;
                break;

              case "mousewheel":
                b = a.wheelDelta / 120;
                break;

              case "wheel":
                b = a.deltaY;
                switch (a.deltaMode) {
                  case 0:
                    b /= 100;
                    break;

                  case 1:
                    b /= 3;
                    break;

                  case 2:
                    b *= 80;
                    break;

                  default:
                    throw "unrecognized mouse wheel delta mode: " + a.deltaMode;
                }
                break;

              default:
                throw "unrecognized mouse wheel event: " + a.type;
            }
            return b;
        },
        bi: 0,
        ci: 0,
        Ai: 0,
        Bi: 0,
        touches: {},
        Ik: {},
        Mm: function(a) {
            if (u.Oj) "mousemove" != a.type && "mozMovementX" in a ? u.Ai = u.Bi = 0 : (u.Ai = u.Ll(a), 
            u.Bi = u.Ml(a)), "undefined" != typeof SDL ? (u.bi = SDL.bi + u.Ai, u.ci = SDL.ci + u.Bi) : (u.bi += u.Ai, 
            u.ci += u.Bi); else {
                var b = k.canvas.getBoundingClientRect(), c = k.canvas.width, d = k.canvas.height, e = "undefined" != typeof window.scrollX ? window.scrollX : window.pageXOffset, f = "undefined" != typeof window.scrollY ? window.scrollY : window.pageYOffset;
                if ("touchstart" === a.type || "touchend" === a.type || "touchmove" === a.type) {
                    var h = a.Gn;
                    if (h !== E) if (e = h.pageX - (e + b.left), f = h.pageY - (f + b.top), e *= c / b.width, 
                    f *= d / b.height, b = {
                        x: e,
                        y: f
                    }, "touchstart" === a.type) u.Ik[h.identifier] = b, u.touches[h.identifier] = b; else if ("touchend" === a.type || "touchmove" === a.type) (a = u.touches[h.identifier]) || (a = b), 
                    u.Ik[h.identifier] = a, u.touches[h.identifier] = b;
                } else h = a.pageX - (e + b.left), a = a.pageY - (f + b.top), h *= c / b.width, 
                a *= d / b.height, u.Ai = h - u.bi, u.Bi = a - u.ci, u.bi = h, u.ci = a;
            }
        },
        sm: [],
        ak: function() {
            var a = k.canvas;
            u.sm.forEach(function(b) {
                b(a.width, a.height);
            });
        },
        um: function(a, b, c) {
            u.Ji(k.canvas, a, b);
            c || u.ak();
        },
        Nn: 0,
        Mn: 0,
        wm: function() {
            "undefined" != typeof SDL && (m[SDL.screen >> 2] = C[SDL.screen >> 2] | 8388608);
            u.Ji(k.canvas);
            u.ak();
        },
        xm: function() {
            "undefined" != typeof SDL && (m[SDL.screen >> 2] = C[SDL.screen >> 2] & -8388609);
            u.Ji(k.canvas);
            u.ak();
        },
        Ji: function(a, b, c) {
            b && c ? (a.Jm = b, a.Sl = c) : (b = a.Jm, c = a.Sl);
            var d = b, e = c;
            k.forcedAspectRatio && 0 < k.forcedAspectRatio && (d / e < k.forcedAspectRatio ? d = Math.round(e * k.forcedAspectRatio) : e = Math.round(d / k.forcedAspectRatio));
            if ((document.fullscreenElement || document.mozFullScreenElement || document.msFullscreenElement || document.webkitFullscreenElement || document.webkitCurrentFullScreenElement) === a.parentNode && "undefined" != typeof screen) {
                var f = Math.min(screen.width / d, screen.height / e);
                d = Math.round(d * f);
                e = Math.round(e * f);
            }
            u.hi ? (a.width != d && (a.width = d), a.height != e && (a.height = e), "undefined" != typeof a.style && (a.style.removeProperty("width"), 
            a.style.removeProperty("height"))) : (a.width != b && (a.width = b), a.height != c && (a.height = c), 
            "undefined" != typeof a.style && (d != b || e != c ? (a.style.setProperty("width", d + "px", "important"), 
            a.style.setProperty("height", e + "px", "important")) : (a.style.removeProperty("width"), 
            a.style.removeProperty("height"))));
        }
    }, z = {
        errorCode: 12288,
        sj: !1,
        Xg: 0,
        Pi: 0,
        Oi: 0,
        Wg: {
            alpha: !1,
            depth: !1,
            stencil: !1,
            antialias: !1
        },
        ii: {},
        Mg: function(a) {
            z.errorCode = a;
        },
        kl: function(a, b, c, d, e) {
            if (62e3 != a) return z.Mg(12296), 0;
            if (b) for (;;) {
                a = m[b >> 2];
                if (12321 == a) z.Wg.alpha = 0 < m[b + 4 >> 2]; else if (12325 == a) z.Wg.depth = 0 < m[b + 4 >> 2]; else if (12326 == a) z.Wg.stencil = 0 < m[b + 4 >> 2]; else if (12337 == a) a = m[b + 4 >> 2], 
                z.Wg.antialias = 0 < a; else if (12338 == a) a = m[b + 4 >> 2], z.Wg.antialias = 1 == a; else if (12544 == a) z.Wg.jn = 12547 != m[b + 4 >> 2]; else if (12344 == a) break;
                b += 8;
            }
            if (!(c && d || e)) return z.Mg(12300), 0;
            e && (m[e >> 2] = 1);
            c && 0 < d && (m[c >> 2] = 62002);
            z.Mg(12288);
            return 1;
        }
    }, p = {
        counter: 1,
        Lh: [],
        Pg: [],
        ti: [],
        gi: [],
        Th: [],
        ah: [],
        yh: [],
        oh: [],
        un: {},
        Vg: [],
        nh: [],
        Hi: [],
        Kh: [],
        ii: {},
        Vk: {},
        Gm: 4,
        Jg: function(a) {
            p.Ij || (p.Ij = a);
        },
        Yh: function(a) {
            for (var b = p.counter++, c = a.length; c < b; c++) a[c] = null;
            return b;
        },
        Nl: function(a, b, c, d) {
            a = "";
            for (var e = 0; e < b; ++e) {
                var f = d ? m[d + 4 * e >> 2] : -1;
                a += y(m[c + 4 * e >> 2], 0 > f ? E : f);
            }
            return a;
        },
        pi: function(a, b) {
            a.zk || (a.zk = a.getContext, a.getContext = function(d, e) {
                e = a.zk(d, e);
                return "webgl" == d == e instanceof WebGLRenderingContext ? e : null;
            });
            var c = a.getContext("webgl2", b);
            return c ? p.mm(c, b) : 0;
        },
        mm: function(a, b) {
            var c = p.Yh(p.oh), d = {
                dn: c,
                attributes: b,
                version: b.Kj,
                Dh: a
            };
            a.canvas && (a.canvas.mi = d);
            p.oh[c] = d;
            ("undefined" == typeof b.rk || b.rk) && p.Ul(d);
            return c;
        },
        xi: function(a) {
            p.Xg = p.oh[a];
            k.ph = l = p.Xg && p.Xg.Dh;
            return !(a && !l);
        },
        getContext: function(a) {
            return p.oh[a];
        },
        Bl: function(a) {
            p.Xg === p.oh[a] && (p.Xg = null);
            "object" == typeof w && w.pm(p.oh[a].Dh.canvas);
            p.oh[a] && p.oh[a].Dh.canvas && (p.oh[a].Dh.canvas.mi = E);
            p.oh[a] = null;
        },
        Ul: function(a) {
            a || (a = p.Xg);
            if (!a.Vl) {
                a.Vl = !0;
                var b = a.Dh;
                b.Um = b.getExtension("WEBGL_draw_instanced_base_vertex_base_instance");
                b.ln = b.getExtension("WEBGL_multi_draw_instanced_base_vertex_base_instance");
                2 <= a.version && (b.eh = b.getExtension("EXT_disjoint_timer_query_webgl2"));
                if (2 > a.version || !b.eh) b.eh = b.getExtension("EXT_disjoint_timer_query");
                b.rn = b.getExtension("WEBGL_multi_draw");
                (b.getSupportedExtensions() || []).forEach(function(c) {
                    c.includes("lose_context") || c.includes("debug") || b.getExtension(c);
                });
            }
        }
    }, Ib = [], w = {
        Dj: 0,
        om: function() {
            for (var a = w.jh.length - 1; 0 <= a; --a) w.kj(a);
            w.jh = [];
            w.ih = [];
        },
        nm: function() {
            w.qm || (ni.push(w.om), w.qm = !0);
        },
        ih: [],
        pk: function(a, b, c) {
            function d(h, n) {
                if (h.length != n.length) return !1;
                for (var q in h) if (h[q] != n[q]) return !1;
                return !0;
            }
            for (var e in w.ih) {
                var f = w.ih[e];
                if (f.Yj == a && d(f.ek, c)) return;
            }
            w.ih.push({
                Yj: a,
                Pk: b,
                ek: c
            });
            w.ih.sort(function(h, n) {
                return h.Pk < n.Pk;
            });
        },
        Tk: function(a) {
            for (var b = 0; b < w.ih.length; ++b) w.ih[b].Yj == a && (w.ih.splice(b, 1), --b);
        },
        nj: function() {
            return w.Dj && w.tl.oi;
        },
        Uk: function() {
            if (w.nj()) for (var a = 0; a < w.ih.length; ++a) {
                var b = w.ih[a];
                w.ih.splice(a, 1);
                --a;
                b.Yj.apply(null, b.ek);
            }
        },
        jh: [],
        pm: function(a, b) {
            for (var c = 0; c < w.jh.length; ++c) w.jh[c].target != a || b && b != w.jh[c].Yg || w.kj(c--);
        },
        kj: function(a) {
            var b = w.jh[a];
            b.target.removeEventListener(b.Yg, b.El, b.gh);
            w.jh.splice(a, 1);
        },
        mh: function(a) {
            function b(d) {
                ++w.Dj;
                w.tl = a;
                w.Uk();
                a.kh(d);
                w.Uk();
                --w.Dj;
            }
            if (a.hh) a.El = b, a.target.addEventListener(a.Yg, b, a.gh), w.jh.push(a), w.nm(); else for (var c = 0; c < w.jh.length; ++c) w.jh[c].target == a.target && w.jh[c].Yg == a.Yg && w.kj(c--);
        },
        Aj: function(a) {
            return a ? a == window ? "#window" : a == screen ? "#screen" : a && a.nodeName ? a.nodeName : "" : "";
        },
        fullscreenEnabled: function() {
            return document.fullscreenEnabled || document.webkitFullscreenEnabled;
        }
    }, gb = {}, fb = [ 0, document, window ], Ha = [], U = {
        bk: [],
        dh: function(a, b) {
            C[a >> 2] = b;
            C[a + 4 >> 2] = b / 4294967296 | 0;
        },
        openDatabase: function(a, b, c, d) {
            try {
                var e = indexedDB.open(a, b);
            } catch (f) {
                return d(f);
            }
            e.onupgradeneeded = f => {
                f = f.target.result;
                f.objectStoreNames.contains("FILES") && f.deleteObjectStore("FILES");
                f.createObjectStore("FILES");
            };
            e.onsuccess = f => c(f.target.result);
            e.onerror = f => d(f);
        },
        Xj: function() {
            U.openDatabase("emscripten_filesystem", 1, a => {
                U.ri = a;
                Da("library_fetch_init");
            }, () => {
                U.ri = !1;
                Da("library_fetch_init");
            });
            "undefined" != typeof ENVIRONMENT_IS_FETCH_WORKER && ENVIRONMENT_IS_FETCH_WORKER || ab("library_fetch_init");
        }
    }, oi = [ "default", "low-power", "high-performance" ], Qb = {}, gd = [ 31, 29, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 ], hd = [ 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 ];
    Object.defineProperties(Zb.prototype, {
        read: {
            get: function() {
                return 365 === (this.mode & 365);
            },
            set: function(a) {
                a ? this.mode |= 365 : this.mode &= -366;
            }
        },
        write: {
            get: function() {
                return 146 === (this.mode & 146);
            },
            set: function(a) {
                a ? this.mode |= 146 : this.mode &= -147;
            }
        },
        Zl: {
            get: function() {
                return g.Zg(this.mode);
            }
        },
        Gk: {
            get: function() {
                return g.Si(this.mode);
            }
        }
    });
    g.el = Zb;
    g.Xj();
    k.requestFullscreen = function(a, b) {
        u.requestFullscreen(a, b);
    };
    k.requestAnimationFrame = function(a) {
        u.requestAnimationFrame(a);
    };
    k.setCanvasSize = function(a, b, c) {
        u.um(a, b, c);
    };
    k.pauseMainLoop = function() {
        u.Kg.pause();
    };
    k.resumeMainLoop = function() {
        u.Kg.resume();
    };
    k.getUserMedia = function() {
        u.getUserMedia();
    };
    k.createContext = function(a, b, c, d) {
        return u.pi(a, b, c, d);
    };
    for (var l, Yb = 0; 32 > Yb; ++Yb) Ha.push(Array(Yb));
    U.Xj();
    var pi = {
        M: function(a, b, c) {
            ca.ki = c;
            try {
                var d = ca.$h(a);
                switch (b) {
                  case 0:
                    var e = ca.get();
                    return 0 > e ? -28 : g.kk(d, e).si;

                  case 1:
                  case 2:
                    return 0;

                  case 3:
                    return d.flags;

                  case 4:
                    return e = ca.get(), d.flags |= e, 0;

                  case 5:
                    return e = ca.get(), Fa[e + 0 >> 1] = 2, 0;

                  case 6:
                  case 7:
                    return 0;

                  case 16:
                  case 8:
                    return -28;

                  case 9:
                    return -1;

                  default:
                    return -28;
                }
            } catch (f) {
                if ("undefined" == typeof g || !(f instanceof g.Ig)) throw f;
                return -f.rh;
            }
        },
        Na: function(a, b, c) {
            ca.ki = c;
            try {
                var d = ca.$h(a);
                switch (b) {
                  case 21509:
                  case 21505:
                    return d.Tg ? 0 : -59;

                  case 21510:
                  case 21511:
                  case 21512:
                  case 21506:
                  case 21507:
                  case 21508:
                    return d.Tg ? 0 : -59;

                  case 21519:
                    if (!d.Tg) return -59;
                    var e = ca.get();
                    return m[e >> 2] = 0;

                  case 21520:
                    return d.Tg ? -28 : -59;

                  case 21531:
                    return e = ca.get(), g.Gj(d, b, e);

                  case 21523:
                    return d.Tg ? 0 : -59;

                  case 21524:
                    return d.Tg ? 0 : -59;

                  default:
                    ka("bad ioctl syscall " + b);
                }
            } catch (f) {
                if ("undefined" == typeof g || !(f instanceof g.Ig)) throw f;
                return -f.rh;
            }
        },
        Pa: function(a, b, c, d) {
            ca.ki = d;
            try {
                b = ca.Ol(b);
                b = ca.il(a, b);
                var e = d ? ca.get() : 0;
                return g.open(b, c, e).si;
            } catch (f) {
                if ("undefined" == typeof g || !(f instanceof g.Ig)) throw f;
                return -f.rh;
            }
        },
        N: function() {
            return Date.now();
        },
        e: function(a) {
            delete U.bk[a - 1];
        },
        Qa: function() {
            return !0;
        },
        b: function() {
            ka("");
        },
        Da: function(a) {
            if (12448 == a) return z.Mg(12288), 1;
            z.Mg(12300);
            return 0;
        },
        Dc: function(a, b, c, d, e) {
            return z.kl(a, b, c, d, e);
        },
        hc: function(a, b, c, d) {
            if (62e3 != a) return z.Mg(12296), 0;
            for (a = 1; ;) {
                b = m[d >> 2];
                if (12440 == b) a = m[d + 4 >> 2]; else if (12344 == b) break; else return z.Mg(12292), 
                0;
                d += 8;
            }
            if (2 > a || 3 < a) return z.Mg(12293), 0;
            z.Wg.Kj = a - 1;
            z.Wg.bm = 0;
            z.context = p.pi(k.canvas, z.Wg);
            if (0 != z.context) return z.Mg(12288), p.xi(z.context), k.Im = !0, u.Jk.forEach(function(e) {
                e();
            }), p.xi(null), 62004;
            z.Mg(12297);
            return 0;
        },
        Mb: function(a, b) {
            if (62e3 != a) return z.Mg(12296), 0;
            if (62002 != b) return z.Mg(12293), 0;
            z.Mg(12288);
            return 62006;
        },
        Yb: function(a, b) {
            if (62e3 != a) return z.Mg(12296), 0;
            if (62004 != b) return z.Mg(12294), 0;
            p.Bl(z.context);
            z.Mg(12288);
            z.Xg == b && (z.Xg = 0);
            return 1;
        },
        Bb: function(a, b) {
            if (62e3 != a) return z.Mg(12296), 0;
            if (62006 != b) return z.Mg(12301), 1;
            z.Pi == b && (z.Pi = 0);
            z.Oi == b && (z.Oi = 0);
            z.Mg(12288);
            return 1;
        },
        sc: function(a, b, c, d) {
            if (62e3 != a) return z.Mg(12296), 0;
            if (62002 != b) return z.Mg(12293), 0;
            if (!d) return z.Mg(12300), 0;
            z.Mg(12288);
            switch (c) {
              case 12320:
                return m[d >> 2] = z.Wg.alpha ? 32 : 24, 1;

              case 12321:
                return m[d >> 2] = z.Wg.alpha ? 8 : 0, 1;

              case 12322:
                return m[d >> 2] = 8, 1;

              case 12323:
                return m[d >> 2] = 8, 1;

              case 12324:
                return m[d >> 2] = 8, 1;

              case 12325:
                return m[d >> 2] = z.Wg.depth ? 24 : 0, 1;

              case 12326:
                return m[d >> 2] = z.Wg.stencil ? 8 : 0, 1;

              case 12327:
                return m[d >> 2] = 12344, 1;

              case 12328:
                return m[d >> 2] = 62002, 1;

              case 12329:
                return m[d >> 2] = 0, 1;

              case 12330:
                return m[d >> 2] = 4096, 1;

              case 12331:
                return m[d >> 2] = 16777216, 1;

              case 12332:
                return m[d >> 2] = 4096, 1;

              case 12333:
                return m[d >> 2] = 0, 1;

              case 12334:
                return m[d >> 2] = 0, 1;

              case 12335:
                return m[d >> 2] = 12344, 1;

              case 12337:
                return m[d >> 2] = z.Wg.antialias ? 4 : 0, 1;

              case 12338:
                return m[d >> 2] = z.Wg.antialias ? 1 : 0, 1;

              case 12339:
                return m[d >> 2] = 4, 1;

              case 12340:
                return m[d >> 2] = 12344, 1;

              case 12341:
              case 12342:
              case 12343:
                return m[d >> 2] = -1, 1;

              case 12345:
              case 12346:
                return m[d >> 2] = 0, 1;

              case 12347:
                return m[d >> 2] = 0, 1;

              case 12348:
                return m[d >> 2] = 1;

              case 12349:
              case 12350:
                return m[d >> 2] = 0, 1;

              case 12351:
                return m[d >> 2] = 12430, 1;

              case 12352:
                return m[d >> 2] = 4, 1;

              case 12354:
                return m[d >> 2] = 0, 1;

              default:
                return z.Mg(12292), 0;
            }
        },
        O: function() {
            z.Mg(12288);
            return 62e3;
        },
        Ba: function() {
            return z.errorCode;
        },
        Zc: function(a, b, c) {
            if (62e3 != a) return z.Mg(12296), 0;
            b && (m[b >> 2] = 1);
            c && (m[c >> 2] = 4);
            z.sj = !0;
            z.Mg(12288);
            return 1;
        },
        qb: function(a, b, c, d) {
            if (62e3 != a) return z.Mg(12296), 0;
            if (0 != d && 62004 != d) return z.Mg(12294), 0;
            if (0 != c && 62006 != c || 0 != b && 62006 != b) return z.Mg(12301), 0;
            p.xi(d ? z.context : null);
            z.Xg = d;
            z.Oi = b;
            z.Pi = c;
            z.Mg(12288);
            return 1;
        },
        Ca: function(a, b) {
            if (62e3 != a) return z.Mg(12296), 0;
            z.Mg(12288);
            if (z.ii[b]) return z.ii[b];
            switch (b) {
              case 12371:
                a = Aa("Emscripten");
                break;

              case 12372:
                a = Aa("1.4 Emscripten EGL");
                break;

              case 12373:
                a = Aa("");
                break;

              case 12429:
                a = Aa("OpenGL_ES");
                break;

              default:
                return z.Mg(12300), 0;
            }
            return z.ii[b] = a;
        },
        fb: function() {
            if (z.sj) if (k.ph) if (k.ph.isContextLost()) z.Mg(12302); else return z.Mg(12288), 
            1; else z.Mg(12290); else z.Mg(12289);
            return 0;
        },
        Wa: function(a, b) {
            if (62e3 != a) return z.Mg(12296), 0;
            0 == b ? Oa(0, 0) : Oa(1, b);
            z.Mg(12288);
            return 1;
        },
        Oc: function(a) {
            if (62e3 != a) return z.Mg(12296), 0;
            z.Xg = 0;
            z.Pi = 0;
            z.Oi = 0;
            z.sj = !1;
            z.Mg(12288);
            return 1;
        },
        Fa: function() {
            z.Mg(12288);
            return 1;
        },
        Oa: function() {
            z.Mg(12288);
            return 1;
        },
        c: Sc,
        a: Sc,
        d: function(a, b, c) {
            b = Rc(b, c);
            return Tc[a].apply(null, b);
        },
        ta: function() {
            if (!w.fullscreenEnabled()) return -1;
            w.Tk(Kb);
            var a = fb[1];
            if (a.exitFullscreen) a.fullscreenElement && a.exitFullscreen(); else if (a.webkitExitFullscreen) a.webkitFullscreenElement && a.webkitExitFullscreen(); else return -1;
            return 0;
        },
        ya: function() {
            w.Tk(Lb);
            if (document.exitPointerLock) document.exitPointerLock(); else if (document.dm) document.dm(); else return -1;
            return 0;
        },
        Le: function() {
            throw "unwind";
        },
        h: function() {
            return devicePixelRatio;
        },
        f: function(a, b, c) {
            a = fa(a);
            if (!a) return -4;
            a = hb(a);
            la[b >> 3] = a.width;
            la[c >> 3] = a.height;
            return 0;
        },
        Wd: function(a, b) {
            if (0 > a || a >= w.Ui.length) return -5;
            if (!w.Ui[a]) return -7;
            Xc(b, w.Ui[a]);
            return 0;
        },
        m: Hb,
        fe: function() {
            return w.Ui.length;
        },
        za: function(a, b) {
            m[a >> 2] = screen.width;
            m[b >> 2] = screen.height;
        },
        X: function(a) {
            l.activeTexture(a);
        },
        W: function(a, b) {
            l.attachShader(p.Pg[a], p.ah[b]);
        },
        Lc: function(a, b) {
            l.beginQuery(a, p.Vg[b]);
        },
        ma: function(a, b) {
            l.eh.beginQueryEXT(a, p.Vg[b]);
        },
        qc: function(a) {
            l.beginTransformFeedback(a);
        },
        V: function(a, b, c) {
            l.bindAttribLocation(p.Pg[a], b, y(c));
        },
        U: function(a, b) {
            35051 == a ? l.rj = b : 35052 == a && (l.qh = b);
            l.bindBuffer(a, p.Lh[b]);
        },
        nc: function(a, b, c) {
            l.bindBufferBase(a, b, p.Lh[c]);
        },
        oc: function(a, b, c, d, e) {
            l.bindBufferRange(a, b, p.Lh[c], d, e);
        },
        T: function(a, b) {
            l.bindFramebuffer(a, p.ti[b]);
        },
        S: function(a, b) {
            l.bindRenderbuffer(a, p.gi[b]);
        },
        pb: function(a, b) {
            l.bindSampler(a, p.nh[b]);
        },
        R: function(a, b) {
            l.bindTexture(a, p.Th[b]);
        },
        hb: function(a, b) {
            l.bindTransformFeedback(a, p.Hi[b]);
        },
        wc: function(a) {
            l.bindVertexArray(p.yh[a]);
        },
        da: function(a) {
            l.bindVertexArray(p.yh[a]);
        },
        Q: function(a, b, c, d) {
            l.blendColor(a, b, c, d);
        },
        Lf: function(a) {
            l.blendEquation(a);
        },
        Kf: function(a, b) {
            l.blendEquationSeparate(a, b);
        },
        Jf: function(a, b) {
            l.blendFunc(a, b);
        },
        If: function(a, b, c, d) {
            l.blendFuncSeparate(a, b, c, d);
        },
        zc: function(a, b, c, d, e, f, h, n, q, t) {
            l.blitFramebuffer(a, b, c, d, e, f, h, n, q, t);
        },
        Hf: function(a, b, c, d) {
            c && b ? l.bufferData(a, P, d, c, b) : l.bufferData(a, b, d);
        },
        Gf: function(a, b, c, d) {
            c && l.bufferSubData(a, b, P, d, c);
        },
        Ff: function(a) {
            return l.checkFramebufferStatus(a);
        },
        Ef: function(a) {
            l.clear(a);
        },
        Qb: function(a, b, c, d) {
            l.clearBufferfi(a, b, c, d);
        },
        Rb: function(a, b, c) {
            l.clearBufferfv(a, b, L, c >> 2);
        },
        Tb: function(a, b, c) {
            l.clearBufferiv(a, b, m, c >> 2);
        },
        Sb: function(a, b, c) {
            l.clearBufferuiv(a, b, C, c >> 2);
        },
        Df: function(a, b, c, d) {
            l.clearColor(a, b, c, d);
        },
        Cf: function(a) {
            l.clearDepth(a);
        },
        Bf: function(a) {
            l.clearStencil(a);
        },
        zb: function(a, b, c, d) {
            return l.clientWaitSync(p.Kh[a], b, (c >>> 0) + 4294967296 * d);
        },
        Af: function(a, b, c, d) {
            l.colorMask(!!a, !!b, !!c, !!d);
        },
        zf: function(a) {
            l.compileShader(p.ah[a]);
        },
        yf: function(a, b, c, d, e, f, h, n) {
            l.qh || !h ? l.compressedTexImage2D(a, b, c, d, e, f, h, n) : l.compressedTexImage2D(a, b, c, d, e, f, P, n, h);
        },
        Rc: function(a, b, c, d, e, f, h, n, q) {
            l.qh ? l.compressedTexImage3D(a, b, c, d, e, f, h, n, q) : l.compressedTexImage3D(a, b, c, d, e, f, h, P, q, n);
        },
        xf: function(a, b, c, d, e, f, h, n, q) {
            l.qh || !n ? l.compressedTexSubImage2D(a, b, c, d, e, f, h, n, q) : l.compressedTexSubImage2D(a, b, c, d, e, f, h, P, q, n);
        },
        Qc: function(a, b, c, d, e, f, h, n, q, t, v) {
            l.qh ? l.compressedTexSubImage3D(a, b, c, d, e, f, h, n, q, t, v) : l.compressedTexSubImage3D(a, b, c, d, e, f, h, n, q, P, v, t);
        },
        Ob: function(a, b, c, d, e) {
            l.copyBufferSubData(a, b, c, d, e);
        },
        wf: function(a, b, c, d, e, f, h, n) {
            l.copyTexImage2D(a, b, c, d, e, f, h, n);
        },
        vf: function(a, b, c, d, e, f, h, n) {
            l.copyTexSubImage2D(a, b, c, d, e, f, h, n);
        },
        Sc: function(a, b, c, d, e, f, h, n, q) {
            l.copyTexSubImage3D(a, b, c, d, e, f, h, n, q);
        },
        uf: function() {
            var a = p.Yh(p.Pg), b = l.createProgram();
            b.name = a;
            b.Yi = b.Wi = b.Xi = 0;
            b.$j = 1;
            p.Pg[a] = b;
            return a;
        },
        tf: function(a) {
            var b = p.Yh(p.ah);
            p.ah[b] = l.createShader(a);
            return b;
        },
        sf: function(a) {
            l.cullFace(a);
        },
        qf: function(a, b) {
            for (var c = 0; c < a; c++) {
                var d = m[b + 4 * c >> 2], e = p.Lh[d];
                e && (l.deleteBuffer(e), e.name = 0, p.Lh[d] = null, d == l.rj && (l.rj = 0), d == l.qh && (l.qh = 0));
            }
        },
        pf: function(a, b) {
            for (var c = 0; c < a; ++c) {
                var d = m[b + 4 * c >> 2], e = p.ti[d];
                e && (l.deleteFramebuffer(e), e.name = 0, p.ti[d] = null);
            }
        },
        of: function(a) {
            if (a) {
                var b = p.Pg[a];
                b ? (l.deleteProgram(b), b.name = 0, p.Pg[a] = null) : p.Jg(1281);
            }
        },
        Nc: function(a, b) {
            for (var c = 0; c < a; c++) {
                var d = m[b + 4 * c >> 2], e = p.Vg[d];
                e && (l.deleteQuery(e), p.Vg[d] = null);
            }
        },
        oa: function(a, b) {
            for (var c = 0; c < a; c++) {
                var d = m[b + 4 * c >> 2], e = p.Vg[d];
                e && (l.eh.deleteQueryEXT(e), p.Vg[d] = null);
            }
        },
        nf: function(a, b) {
            for (var c = 0; c < a; c++) {
                var d = m[b + 4 * c >> 2], e = p.gi[d];
                e && (l.deleteRenderbuffer(e), e.name = 0, p.gi[d] = null);
            }
        },
        sb: function(a, b) {
            for (var c = 0; c < a; c++) {
                var d = m[b + 4 * c >> 2], e = p.nh[d];
                e && (l.deleteSampler(e), e.name = 0, p.nh[d] = null);
            }
        },
        mf: function(a) {
            if (a) {
                var b = p.ah[a];
                b ? (l.deleteShader(b), p.ah[a] = null) : p.Jg(1281);
            }
        },
        Ab: function(a) {
            if (a) {
                var b = p.Kh[a];
                b ? (l.deleteSync(b), b.name = 0, p.Kh[a] = null) : p.Jg(1281);
            }
        },
        lf: function(a, b) {
            for (var c = 0; c < a; c++) {
                var d = m[b + 4 * c >> 2], e = p.Th[d];
                e && (l.deleteTexture(e), e.name = 0, p.Th[d] = null);
            }
        },
        gb: function(a, b) {
            for (var c = 0; c < a; c++) {
                var d = m[b + 4 * c >> 2], e = p.Hi[d];
                e && (l.deleteTransformFeedback(e), e.name = 0, p.Hi[d] = null);
            }
        },
        vc: function(a, b) {
            for (var c = 0; c < a; c++) {
                var d = m[b + 4 * c >> 2];
                l.deleteVertexArray(p.yh[d]);
                p.yh[d] = null;
            }
        },
        ca: function(a, b) {
            for (var c = 0; c < a; c++) {
                var d = m[b + 4 * c >> 2];
                l.deleteVertexArray(p.yh[d]);
                p.yh[d] = null;
            }
        },
        kf: function(a) {
            l.depthFunc(a);
        },
        jf: function(a) {
            l.depthMask(!!a);
        },
        hf: function(a, b) {
            l.depthRange(a, b);
        },
        gf: function(a, b) {
            l.detachShader(p.Pg[a], p.ah[b]);
        },
        ef: function(a) {
            l.disable(a);
        },
        df: function(a) {
            l.disableVertexAttribArray(a);
        },
        cf: function(a, b, c) {
            l.drawArrays(a, b, c);
        },
        Fb: function(a, b, c, d) {
            l.drawArraysInstanced(a, b, c, d);
        },
        _: function(a, b, c, d) {
            l.drawArraysInstanced(a, b, c, d);
        },
        ad: function(a, b, c, d) {
            l.drawArraysInstanced(a, b, c, d);
        },
        bd: function(a, b, c, d) {
            l.drawArraysInstanced(a, b, c, d);
        },
        Sa: function(a, b, c, d) {
            l.drawArraysInstanced(a, b, c, d);
        },
        Hc: function(a, b) {
            for (var c = Ha[a], d = 0; d < a; d++) c[d] = m[b + 4 * d >> 2];
            l.drawBuffers(c);
        },
        Xc: function(a, b) {
            for (var c = Ha[a], d = 0; d < a; d++) c[d] = m[b + 4 * d >> 2];
            l.drawBuffers(c);
        },
        $: function(a, b) {
            for (var c = Ha[a], d = 0; d < a; d++) c[d] = m[b + 4 * d >> 2];
            l.drawBuffers(c);
        },
        bf: function(a, b, c, d) {
            l.drawElements(a, b, c, d);
        },
        Eb: function(a, b, c, d, e) {
            l.drawElementsInstanced(a, b, c, d, e);
        },
        Z: function(a, b, c, d, e) {
            l.drawElementsInstanced(a, b, c, d, e);
        },
        Yc: function(a, b, c, d, e) {
            l.drawElementsInstanced(a, b, c, d, e);
        },
        _c: function(a, b, c, d, e) {
            l.drawElementsInstanced(a, b, c, d, e);
        },
        $c: function(a, b, c, d, e) {
            l.drawElementsInstanced(a, b, c, d, e);
        },
        Vc: function(a, b, c, d, e, f) {
            l.drawElements(a, d, e, f);
        },
        af: function(a) {
            l.enable(a);
        },
        $e: function(a) {
            l.enableVertexAttribArray(a);
        },
        Kc: function(a) {
            l.endQuery(a);
        },
        la: function(a) {
            l.eh.endQueryEXT(a);
        },
        pc: function() {
            l.endTransformFeedback();
        },
        Db: function(a, b) {
            return (a = l.fenceSync(a, b)) ? (b = p.Yh(p.Kh), a.name = b, p.Kh[b] = a, b) : 0;
        },
        _e: function() {
            l.finish();
        },
        Ze: function() {
            l.flush();
        },
        Ye: function(a, b, c, d) {
            l.framebufferRenderbuffer(a, b, c, p.gi[d]);
        },
        Xe: function(a, b, c, d, e) {
            l.framebufferTexture2D(a, b, c, p.Th[d], e);
        },
        xc: function(a, b, c, d, e) {
            l.framebufferTextureLayer(a, b, p.Th[c], d, e);
        },
        Ve: function(a) {
            l.frontFace(a);
        },
        Ue: function(a, b) {
            qa(a, b, "createBuffer", p.Lh);
        },
        Se: function(a, b) {
            qa(a, b, "createFramebuffer", p.ti);
        },
        Pc: function(a, b) {
            qa(a, b, "createQuery", p.Vg);
        },
        pa: function(a, b) {
            for (var c = 0; c < a; c++) {
                var d = l.eh.createQueryEXT();
                if (!d) {
                    for (p.Jg(1282); c < a; ) m[b + 4 * c++ >> 2] = 0;
                    break;
                }
                var e = p.Yh(p.Vg);
                d.name = e;
                p.Vg[e] = d;
                m[b + 4 * c >> 2] = e;
            }
        },
        Re: function(a, b) {
            qa(a, b, "createRenderbuffer", p.gi);
        },
        tb: function(a, b) {
            qa(a, b, "createSampler", p.nh);
        },
        Qe: function(a, b) {
            qa(a, b, "createTexture", p.Th);
        },
        eb: function(a, b) {
            qa(a, b, "createTransformFeedback", p.Hi);
        },
        uc: function(a, b) {
            qa(a, b, "createVertexArray", p.yh);
        },
        ba: function(a, b) {
            qa(a, b, "createVertexArray", p.yh);
        },
        Te: function(a) {
            l.generateMipmap(a);
        },
        Pe: function(a, b, c, d, e, f, h) {
            Yc("getActiveAttrib", a, b, c, d, e, f, h);
        },
        Oe: function(a, b, c, d, e, f, h) {
            Yc("getActiveUniform", a, b, c, d, e, f, h);
        },
        Hb: function(a, b, c, d, e) {
            a = p.Pg[a];
            if (a = l.getActiveUniformBlockName(a, b)) e && 0 < c ? (c = Q(a, e, c), d && (m[d >> 2] = c)) : d && (m[d >> 2] = 0);
        },
        Ib: function(a, b, c, d) {
            if (d) if (a = p.Pg[a], 35393 == c) c = l.getActiveUniformBlockName(a, b), m[d >> 2] = c.length + 1; else {
                if (a = l.getActiveUniformBlockParameter(a, b, c), null !== a) if (35395 == c) for (c = 0; c < a.length; c++) m[d + 4 * c >> 2] = a[c]; else m[d >> 2] = a;
            } else p.Jg(1281);
        },
        Kb: function(a, b, c, d, e) {
            if (e) if (0 < b && 0 == c) p.Jg(1281); else {
                a = p.Pg[a];
                for (var f = [], h = 0; h < b; h++) f.push(m[c + 4 * h >> 2]);
                if (a = l.getActiveUniforms(a, f, d)) for (b = a.length, h = 0; h < b; h++) m[e + 4 * h >> 2] = a[h];
            } else p.Jg(1281);
        },
        Ne: function(a, b, c, d) {
            a = l.getAttachedShaders(p.Pg[a]);
            var e = a.length;
            e > b && (e = b);
            m[c >> 2] = e;
            for (b = 0; b < e; ++b) m[d + 4 * b >> 2] = p.ah.indexOf(a[b]);
        },
        Me: function(a, b) {
            return l.getAttribLocation(p.Pg[a], y(b));
        },
        Ke: function(a, b) {
            ib(a, b, 4);
        },
        ub: function(a, b, c) {
            c ? Ra(c, l.getBufferParameter(a, b)) : p.Jg(1281);
        },
        Je: function(a, b, c) {
            c ? m[c >> 2] = l.getBufferParameter(a, b) : p.Jg(1281);
        },
        Ie: function() {
            var a = l.getError() || p.Ij;
            p.Ij = 0;
            return a;
        },
        He: function(a, b) {
            ib(a, b, 2);
        },
        bc: function(a, b) {
            return l.getFragDataLocation(p.Pg[a], y(b));
        },
        Ge: function(a, b, c, d) {
            a = l.getFramebufferAttachmentParameter(a, b, c);
            if (a instanceof WebGLRenderbuffer || a instanceof WebGLTexture) a = a.name | 0;
            m[d >> 2] = a;
        },
        vb: function(a, b, c) {
            Zc(a, b, c, 1);
        },
        xb: function(a, b) {
            ib(a, b, 1);
        },
        rc: function(a, b, c) {
            Zc(a, b, c, 0);
        },
        Fe: function(a, b) {
            ib(a, b, 0);
        },
        Ua: function(a, b, c, d, e) {
            if (0 > d) p.Jg(1281); else if (e) {
                if (a = l.getInternalformatParameter(a, b, c), null !== a) for (b = 0; b < a.length && b < d; ++b) m[e + 4 * b >> 2] = a[b];
            } else p.Jg(1281);
        },
        ab: function() {
            p.Jg(1282);
        },
        De: function(a, b, c, d) {
            a = l.getProgramInfoLog(p.Pg[a]);
            null === a && (a = "(unknown error)");
            b = 0 < b && d ? Q(a, d, b) : 0;
            c && (m[c >> 2] = b);
        },
        Ee: function(a, b, c) {
            if (c) if (a >= p.counter) p.Jg(1281); else if (a = p.Pg[a], 35716 == b) a = l.getProgramInfoLog(a), 
            null === a && (a = "(unknown error)"), m[c >> 2] = a.length + 1; else if (35719 == b) {
                if (!a.Yi) for (b = 0; b < l.getProgramParameter(a, 35718); ++b) a.Yi = Math.max(a.Yi, l.getActiveUniform(a, b).name.length + 1);
                m[c >> 2] = a.Yi;
            } else if (35722 == b) {
                if (!a.Wi) for (b = 0; b < l.getProgramParameter(a, 35721); ++b) a.Wi = Math.max(a.Wi, l.getActiveAttrib(a, b).name.length + 1);
                m[c >> 2] = a.Wi;
            } else if (35381 == b) {
                if (!a.Xi) for (b = 0; b < l.getProgramParameter(a, 35382); ++b) a.Xi = Math.max(a.Xi, l.getActiveUniformBlockName(a, b).length + 1);
                m[c >> 2] = a.Xi;
            } else m[c >> 2] = l.getProgramParameter(a, b); else p.Jg(1281);
        },
        fa: function(a, b, c) {
            c ? (a = p.Vg[a], b = 2 > p.Xg.version ? l.eh.getQueryObjectEXT(a, b) : l.getQueryParameter(a, b), 
            Ra(c, "boolean" == typeof b ? b ? 1 : 0 : b)) : p.Jg(1281);
        },
        ha: function(a, b, c) {
            c ? (a = l.eh.getQueryObjectEXT(p.Vg[a], b), m[c >> 2] = "boolean" == typeof a ? a ? 1 : 0 : a) : p.Jg(1281);
        },
        ea: function(a, b, c) {
            c ? (a = p.Vg[a], b = 2 > p.Xg.version ? l.eh.getQueryObjectEXT(a, b) : l.getQueryParameter(a, b), 
            Ra(c, "boolean" == typeof b ? b ? 1 : 0 : b)) : p.Jg(1281);
        },
        Ic: function(a, b, c) {
            c ? (a = l.getQueryParameter(p.Vg[a], b), m[c >> 2] = "boolean" == typeof a ? a ? 1 : 0 : a) : p.Jg(1281);
        },
        ga: function(a, b, c) {
            c ? (a = l.eh.getQueryObjectEXT(p.Vg[a], b), m[c >> 2] = "boolean" == typeof a ? a ? 1 : 0 : a) : p.Jg(1281);
        },
        Jc: function(a, b, c) {
            c ? m[c >> 2] = l.getQuery(a, b) : p.Jg(1281);
        },
        ja: function(a, b, c) {
            c ? m[c >> 2] = l.eh.getQueryEXT(a, b) : p.Jg(1281);
        },
        Ce: function(a, b, c) {
            c ? m[c >> 2] = l.getRenderbufferParameter(a, b) : p.Jg(1281);
        },
        jb: function(a, b, c) {
            c ? L[c >> 2] = l.getSamplerParameter(p.nh[a], b) : p.Jg(1281);
        },
        kb: function(a, b, c) {
            c ? m[c >> 2] = l.getSamplerParameter(p.nh[a], b) : p.Jg(1281);
        },
        Ae: function(a, b, c, d) {
            a = l.getShaderInfoLog(p.ah[a]);
            null === a && (a = "(unknown error)");
            b = 0 < b && d ? Q(a, d, b) : 0;
            c && (m[c >> 2] = b);
        },
        ze: function(a, b, c, d) {
            a = l.getShaderPrecisionFormat(a, b);
            m[c >> 2] = a.rangeMin;
            m[c + 4 >> 2] = a.rangeMax;
            m[d >> 2] = a.precision;
        },
        ye: function(a, b, c, d) {
            if (a = l.getShaderSource(p.ah[a])) b = 0 < b && d ? Q(a, d, b) : 0, c && (m[c >> 2] = b);
        },
        Be: function(a, b, c) {
            c ? 35716 == b ? (a = l.getShaderInfoLog(p.ah[a]), null === a && (a = "(unknown error)"), 
            m[c >> 2] = a ? a.length + 1 : 0) : 35720 == b ? (a = l.getShaderSource(p.ah[a]), 
            m[c >> 2] = a ? a.length + 1 : 0) : m[c >> 2] = l.getShaderParameter(p.ah[a], b) : p.Jg(1281);
        },
        xe: function(a) {
            var b = p.ii[a];
            if (!b) {
                switch (a) {
                  case 7939:
                    b = l.getSupportedExtensions() || [];
                    b = b.concat(b.map(function(d) {
                        return "GL_" + d;
                    }));
                    b = Sa(b.join(" "));
                    break;

                  case 7936:
                  case 7937:
                  case 37445:
                  case 37446:
                    (b = l.getParameter(a)) || p.Jg(1280);
                    b = b && Sa(b);
                    break;

                  case 7938:
                    b = Sa("OpenGL ES 3.0 (" + l.getParameter(7938) + ")");
                    break;

                  case 35724:
                    b = l.getParameter(35724);
                    var c = b.match(/^WebGL GLSL ES ([0-9]\.[0-9][0-9]?)(?:$| .*)/);
                    null !== c && (3 == c[1].length && (c[1] += "0"), b = "OpenGL ES GLSL ES " + c[1] + " (" + b + ")");
                    b = Sa(b);
                    break;

                  default:
                    p.Jg(1280);
                }
                p.ii[a] = b;
            }
            return b;
        },
        Pb: function(a, b) {
            if (2 > p.Xg.version) return p.Jg(1282), 0;
            var c = p.Vk[a];
            if (c) return 0 > b || b >= c.length ? (p.Jg(1281), 0) : c[b];
            switch (a) {
              case 7939:
                return c = l.getSupportedExtensions() || [], c = c.concat(c.map(function(d) {
                    return "GL_" + d;
                })), c = c.map(function(d) {
                    return Sa(d);
                }), c = p.Vk[a] = c, 0 > b || b >= c.length ? (p.Jg(1281), 0) : c[b];

              default:
                return p.Jg(1280), 0;
            }
        },
        wb: function(a, b, c, d, e) {
            0 > c ? p.Jg(1281) : e ? (a = l.getSyncParameter(p.Kh[a], b), null !== a && (m[e >> 2] = a, 
            d && (m[d >> 2] = 1))) : p.Jg(1281);
        },
        we: function(a, b, c) {
            c ? L[c >> 2] = l.getTexParameter(a, b) : p.Jg(1281);
        },
        ve: function(a, b, c) {
            c ? m[c >> 2] = l.getTexParameter(a, b) : p.Jg(1281);
        },
        lc: function(a, b, c, d, e, f, h) {
            a = p.Pg[a];
            if (a = l.getTransformFeedbackVarying(a, b)) h && 0 < c ? (c = Q(a.name, h, c), 
            d && (m[d >> 2] = c)) : d && (m[d >> 2] = 0), e && (m[e >> 2] = a.size), f && (m[f >> 2] = a.type);
        },
        Jb: function(a, b) {
            return l.getUniformBlockIndex(p.Pg[a], y(b));
        },
        Lb: function(a, b, c, d) {
            if (d) if (0 < b && (0 == c || 0 == d)) p.Jg(1281); else {
                a = p.Pg[a];
                for (var e = [], f = 0; f < b; f++) e.push(y(m[c + 4 * f >> 2]));
                if (a = l.getUniformIndices(a, e)) for (b = a.length, f = 0; f < b; f++) m[d + 4 * f >> 2] = a[f];
            } else p.Jg(1281);
        },
        se: function(a, b) {
            b = y(b);
            if (a = p.Pg[a]) {
                ad(a);
                var c = a.Ii, d = 0, e = b, f = $c(b);
                0 < f && (d = parseInt(b.slice(f + 1)) >>> 0, e = b.slice(0, f));
                if ((e = a.bl[e]) && d < e[0] && (d += e[1], c[d] = c[d] || l.getUniformLocation(a, b))) return d;
            } else p.Jg(1281);
            return -1;
        },
        ue: function(a, b, c) {
            Mb(a, b, c, 2);
        },
        te: function(a, b, c) {
            Mb(a, b, c, 0);
        },
        cc: function(a, b, c) {
            Mb(a, b, c, 0);
        },
        jc: function(a, b, c) {
            jb(a, b, c, 0);
        },
        ic: function(a, b, c) {
            jb(a, b, c, 0);
        },
        oe: function(a, b, c) {
            c ? m[c >> 2] = l.getVertexAttribOffset(a, b) : p.Jg(1281);
        },
        re: function(a, b, c) {
            jb(a, b, c, 2);
        },
        pe: function(a, b, c) {
            jb(a, b, c, 5);
        },
        ne: function(a, b) {
            l.hint(a, b);
        },
        Za: function(a, b, c) {
            for (var d = Ha[b], e = 0; e < b; e++) d[e] = m[c + 4 * e >> 2];
            l.invalidateFramebuffer(a, d);
        },
        Ya: function(a, b, c, d, e, f, h) {
            for (var n = Ha[b], q = 0; q < b; q++) n[q] = m[c + 4 * q >> 2];
            l.invalidateSubFramebuffer(a, n, d, e, f, h);
        },
        me: function(a) {
            return (a = p.Lh[a]) ? l.isBuffer(a) : 0;
        },
        le: function(a) {
            return l.isEnabled(a);
        },
        ke: function(a) {
            return (a = p.ti[a]) ? l.isFramebuffer(a) : 0;
        },
        je: function(a) {
            return (a = p.Pg[a]) ? l.isProgram(a) : 0;
        },
        Mc: function(a) {
            return (a = p.Vg[a]) ? l.isQuery(a) : 0;
        },
        na: function(a) {
            return (a = p.Vg[a]) ? l.eh.isQueryEXT(a) : 0;
        },
        ie: function(a) {
            return (a = p.gi[a]) ? l.isRenderbuffer(a) : 0;
        },
        rb: function(a) {
            return (a = p.nh[a]) ? l.isSampler(a) : 0;
        },
        he: function(a) {
            return (a = p.ah[a]) ? l.isShader(a) : 0;
        },
        Cb: function(a) {
            return l.isSync(p.Kh[a]);
        },
        ge: function(a) {
            return (a = p.Th[a]) ? l.isTexture(a) : 0;
        },
        db: function(a) {
            return l.isTransformFeedback(p.Hi[a]);
        },
        tc: function(a) {
            return (a = p.yh[a]) ? l.isVertexArray(a) : 0;
        },
        aa: function(a) {
            return (a = p.yh[a]) ? l.isVertexArray(a) : 0;
        },
        ee: function(a) {
            l.lineWidth(a);
        },
        de: function(a) {
            a = p.Pg[a];
            l.linkProgram(a);
            a.Ii = 0;
            a.bl = {};
        },
        cb: function() {
            l.pauseTransformFeedback();
        },
        ce: function(a, b) {
            3317 == a && (p.Gm = b);
            l.pixelStorei(a, b);
        },
        be: function(a, b) {
            l.polygonOffset(a, b);
        },
        $a: function() {
            p.Jg(1280);
        },
        _a: function() {
            p.Jg(1280);
        },
        ka: function(a, b) {
            l.eh.queryCounterEXT(p.Vg[a], b);
        },
        Wc: function(a) {
            l.readBuffer(a);
        },
        ae: function(a, b, c, d, e, f, h) {
            if (l.rj) l.readPixels(a, b, c, d, e, f, h); else {
                var n = Ta(f);
                l.readPixels(a, b, c, d, e, f, n, h >> Ua(n));
            }
        },
        $d: function() {},
        _d: function(a, b, c, d) {
            l.renderbufferStorage(a, b, c, d);
        },
        yc: function(a, b, c, d, e) {
            l.renderbufferStorageMultisample(a, b, c, d, e);
        },
        bb: function() {
            l.resumeTransformFeedback();
        },
        Zd: function(a, b) {
            l.sampleCoverage(a, !!b);
        },
        mb: function(a, b, c) {
            l.samplerParameterf(p.nh[a], b, c);
        },
        lb: function(a, b, c) {
            l.samplerParameterf(p.nh[a], b, L[c >> 2]);
        },
        ob: function(a, b, c) {
            l.samplerParameteri(p.nh[a], b, c);
        },
        nb: function(a, b, c) {
            l.samplerParameteri(p.nh[a], b, m[c >> 2]);
        },
        Yd: function(a, b, c, d) {
            l.scissor(a, b, c, d);
        },
        Xd: function() {
            p.Jg(1280);
        },
        Vd: function(a, b, c, d) {
            b = p.Nl(a, b, c, d);
            l.shaderSource(p.ah[a], b);
        },
        Ud: function(a, b, c) {
            l.stencilFunc(a, b, c);
        },
        Td: function(a, b, c, d) {
            l.stencilFuncSeparate(a, b, c, d);
        },
        Sd: function(a) {
            l.stencilMask(a);
        },
        Rd: function(a, b) {
            l.stencilMaskSeparate(a, b);
        },
        Qd: function(a, b, c) {
            l.stencilOp(a, b, c);
        },
        Pd: function(a, b, c, d) {
            l.stencilOpSeparate(a, b, c, d);
        },
        Od: function(a, b, c, d, e, f, h, n, q) {
            if (l.qh) l.texImage2D(a, b, c, d, e, f, h, n, q); else if (q) {
                var t = Ta(n);
                l.texImage2D(a, b, c, d, e, f, h, n, t, q >> Ua(t));
            } else l.texImage2D(a, b, c, d, e, f, h, n, null);
        },
        Uc: function(a, b, c, d, e, f, h, n, q, t) {
            if (l.qh) l.texImage3D(a, b, c, d, e, f, h, n, q, t); else if (t) {
                var v = Ta(q);
                l.texImage3D(a, b, c, d, e, f, h, n, q, v, t >> Ua(v));
            } else l.texImage3D(a, b, c, d, e, f, h, n, q, null);
        },
        Nd: function(a, b, c) {
            l.texParameterf(a, b, c);
        },
        Md: function(a, b, c) {
            l.texParameterf(a, b, L[c >> 2]);
        },
        Ld: function(a, b, c) {
            l.texParameteri(a, b, c);
        },
        Kd: function(a, b, c) {
            l.texParameteri(a, b, m[c >> 2]);
        },
        Xa: function(a, b, c, d, e) {
            l.texStorage2D(a, b, c, d, e);
        },
        Va: function(a, b, c, d, e, f) {
            l.texStorage3D(a, b, c, d, e, f);
        },
        Jd: function(a, b, c, d, e, f, h, n, q) {
            if (l.qh) l.texSubImage2D(a, b, c, d, e, f, h, n, q); else if (q) {
                var t = Ta(n);
                l.texSubImage2D(a, b, c, d, e, f, h, n, t, q >> Ua(t));
            } else l.texSubImage2D(a, b, c, d, e, f, h, n, null);
        },
        Tc: function(a, b, c, d, e, f, h, n, q, t, v) {
            if (l.qh) l.texSubImage3D(a, b, c, d, e, f, h, n, q, t, v); else if (v) {
                var A = Ta(t);
                l.texSubImage3D(a, b, c, d, e, f, h, n, q, t, A, v >> Ua(A));
            } else l.texSubImage3D(a, b, c, d, e, f, h, n, q, t, null);
        },
        mc: function(a, b, c, d) {
            a = p.Pg[a];
            for (var e = [], f = 0; f < b; f++) e.push(y(m[c + 4 * f >> 2]));
            l.transformFeedbackVaryings(a, e, d);
        },
        Id: function(a, b) {
            l.uniform1f(N(a), b);
        },
        Hd: function(a, b, c) {
            b && l.uniform1fv(N(a), L, c >> 2, b);
        },
        Gd: function(a, b) {
            l.uniform1i(N(a), b);
        },
        Fd: function(a, b, c) {
            b && l.uniform1iv(N(a), m, c >> 2, b);
        },
        ac: function(a, b) {
            l.uniform1ui(N(a), b);
        },
        Xb: function(a, b, c) {
            b && l.uniform1uiv(N(a), C, c >> 2, b);
        },
        Ed: function(a, b, c) {
            l.uniform2f(N(a), b, c);
        },
        Dd: function(a, b, c) {
            b && l.uniform2fv(N(a), L, c >> 2, 2 * b);
        },
        Cd: function(a, b, c) {
            l.uniform2i(N(a), b, c);
        },
        Bd: function(a, b, c) {
            b && l.uniform2iv(N(a), m, c >> 2, 2 * b);
        },
        $b: function(a, b, c) {
            l.uniform2ui(N(a), b, c);
        },
        Wb: function(a, b, c) {
            b && l.uniform2uiv(N(a), C, c >> 2, 2 * b);
        },
        Ad: function(a, b, c, d) {
            l.uniform3f(N(a), b, c, d);
        },
        zd: function(a, b, c) {
            b && l.uniform3fv(N(a), L, c >> 2, 3 * b);
        },
        yd: function(a, b, c, d) {
            l.uniform3i(N(a), b, c, d);
        },
        xd: function(a, b, c) {
            b && l.uniform3iv(N(a), m, c >> 2, 3 * b);
        },
        _b: function(a, b, c, d) {
            l.uniform3ui(N(a), b, c, d);
        },
        Vb: function(a, b, c) {
            b && l.uniform3uiv(N(a), C, c >> 2, 3 * b);
        },
        wd: function(a, b, c, d, e) {
            l.uniform4f(N(a), b, c, d, e);
        },
        vd: function(a, b, c) {
            b && l.uniform4fv(N(a), L, c >> 2, 4 * b);
        },
        ud: function(a, b, c, d, e) {
            l.uniform4i(N(a), b, c, d, e);
        },
        td: function(a, b, c) {
            b && l.uniform4iv(N(a), m, c >> 2, 4 * b);
        },
        Zb: function(a, b, c, d, e) {
            l.uniform4ui(N(a), b, c, d, e);
        },
        Ub: function(a, b, c) {
            b && l.uniform4uiv(N(a), C, c >> 2, 4 * b);
        },
        Gb: function(a, b, c) {
            a = p.Pg[a];
            l.uniformBlockBinding(a, b, c);
        },
        sd: function(a, b, c, d) {
            b && l.uniformMatrix2fv(N(a), !!c, L, d >> 2, 4 * b);
        },
        Gc: function(a, b, c, d) {
            b && l.uniformMatrix2x3fv(N(a), !!c, L, d >> 2, 6 * b);
        },
        Ec: function(a, b, c, d) {
            b && l.uniformMatrix2x4fv(N(a), !!c, L, d >> 2, 8 * b);
        },
        rd: function(a, b, c, d) {
            b && l.uniformMatrix3fv(N(a), !!c, L, d >> 2, 9 * b);
        },
        Fc: function(a, b, c, d) {
            b && l.uniformMatrix3x2fv(N(a), !!c, L, d >> 2, 6 * b);
        },
        Bc: function(a, b, c, d) {
            b && l.uniformMatrix3x4fv(N(a), !!c, L, d >> 2, 12 * b);
        },
        qd: function(a, b, c, d) {
            b && l.uniformMatrix4fv(N(a), !!c, L, d >> 2, 16 * b);
        },
        Cc: function(a, b, c, d) {
            b && l.uniformMatrix4x2fv(N(a), !!c, L, d >> 2, 8 * b);
        },
        Ac: function(a, b, c, d) {
            b && l.uniformMatrix4x3fv(N(a), !!c, L, d >> 2, 12 * b);
        },
        pd: function(a) {
            a = p.Pg[a];
            l.useProgram(a);
            l.ul = a;
        },
        od: function(a) {
            l.validateProgram(p.Pg[a]);
        },
        nd: function(a, b) {
            l.vertexAttrib1f(a, b);
        },
        md: function(a, b) {
            l.vertexAttrib1f(a, L[b >> 2]);
        },
        ld: function(a, b, c) {
            l.vertexAttrib2f(a, b, c);
        },
        kd: function(a, b) {
            l.vertexAttrib2f(a, L[b >> 2], L[b + 4 >> 2]);
        },
        jd: function(a, b, c, d) {
            l.vertexAttrib3f(a, b, c, d);
        },
        id: function(a, b) {
            l.vertexAttrib3f(a, L[b >> 2], L[b + 4 >> 2], L[b + 8 >> 2]);
        },
        hd: function(a, b, c, d, e) {
            l.vertexAttrib4f(a, b, c, d, e);
        },
        gd: function(a, b) {
            l.vertexAttrib4f(a, L[b >> 2], L[b + 4 >> 2], L[b + 8 >> 2], L[b + 12 >> 2]);
        },
        ib: function(a, b) {
            l.vertexAttribDivisor(a, b);
        },
        Y: function(a, b) {
            l.vertexAttribDivisor(a, b);
        },
        cd: function(a, b) {
            l.vertexAttribDivisor(a, b);
        },
        dd: function(a, b) {
            l.vertexAttribDivisor(a, b);
        },
        Ta: function(a, b) {
            l.vertexAttribDivisor(a, b);
        },
        gc: function(a, b, c, d, e) {
            l.vertexAttribI4i(a, b, c, d, e);
        },
        ec: function(a, b) {
            l.vertexAttribI4i(a, m[b >> 2], m[b + 4 >> 2], m[b + 8 >> 2], m[b + 12 >> 2]);
        },
        fc: function(a, b, c, d, e) {
            l.vertexAttribI4ui(a, b, c, d, e);
        },
        dc: function(a, b) {
            l.vertexAttribI4ui(a, C[b >> 2], C[b + 4 >> 2], C[b + 8 >> 2], C[b + 12 >> 2]);
        },
        kc: function(a, b, c, d, e) {
            l.vertexAttribIPointer(a, b, c, d, e);
        },
        fd: function(a, b, c, d, e, f) {
            l.vertexAttribPointer(a, b, c, !!d, e, f);
        },
        ed: function(a, b, c, d) {
            l.viewport(a, b, c, d);
        },
        yb: function(a, b, c, d) {
            l.waitSync(p.Kh[a], b, (c >>> 0) + 4294967296 * d);
        },
        n: function() {
            return 0;
        },
        ra: function() {
            return !0;
        },
        Ka: function(a, b, c) {
            P.copyWithin(a, b, b + c);
        },
        ua: function(a, b, c) {
            return bi(a, {
                Vj: m[c >> 2],
                oj: m[c + 4 >> 2],
                Il: m[c + 8 >> 2],
                Al: b,
                Mi: m[c + 12 >> 2],
                gk: m[c + 16 >> 2]
            });
        },
        J: function(a, b) {
            a = fa(a);
            return a ? a.requestPointerLock || a.bj ? w.nj() ? Lb(a) : b ? (w.pk(Lb, 2, [ a ]), 
            1) : -2 : -1 : -4;
        },
        l: function() {
            ka("OOM");
        },
        We: function() {},
        qe: function() {
            return (w.Ui = navigator.getGamepads ? navigator.getGamepads() : navigator.webkitGetGamepads ? navigator.webkitGetGamepads() : null) ? 0 : -1;
        },
        p: function(a, b, c) {
            if ("undefined" == typeof onbeforeunload) return -1;
            if (1 !== c) return -5;
            ci(2, a, !0, b, 28, "beforeunload");
            return 0;
        },
        B: function(a, b, c, d, e) {
            bd(a, b, c, d, 12, "blur", e);
            return 0;
        },
        g: Vc,
        k: function(a, b, c) {
            a = fa(a);
            if (!a) return -4;
            a.style.width = b + "px";
            a.style.height = c + "px";
            return 0;
        },
        C: function(a, b, c, d, e) {
            bd(a, b, c, d, 13, "focus", e);
            return 0;
        },
        s: function(a, b, c, d, e) {
            if (!w.fullscreenEnabled()) return -1;
            a = fa(a);
            if (!a) return -4;
            cd(a, b, c, d, 19, "fullscreenchange", e);
            cd(a, b, c, d, 19, "webkitfullscreenchange", e);
            return 0;
        },
        j: function(a, b, c, d) {
            if (!navigator.getGamepads && !navigator.webkitGetGamepads) return -1;
            dd(2, a, b, c, 26, "gamepadconnected", d);
            return 0;
        },
        i: function(a, b, c, d) {
            if (!navigator.getGamepads && !navigator.webkitGetGamepads) return -1;
            dd(2, a, b, c, 27, "gamepaddisconnected", d);
            return 0;
        },
        v: function(a, b, c, d, e) {
            Nb(a, b, c, d, 2, "keydown", e);
            return 0;
        },
        t: function(a, b, c, d, e) {
            Nb(a, b, c, d, 1, "keypress", e);
            return 0;
        },
        u: function(a, b, c, d, e) {
            Nb(a, b, c, d, 3, "keyup", e);
            return 0;
        },
        ff: function(a, b, c) {
            a = Y(a);
            Pc(a, b, c);
        },
        H: function(a, b, c, d, e) {
            Va(a, b, c, d, 5, "mousedown", e);
            return 0;
        },
        F: function(a, b, c, d, e) {
            Va(a, b, c, d, 33, "mouseenter", e);
            return 0;
        },
        E: function(a, b, c, d, e) {
            Va(a, b, c, d, 34, "mouseleave", e);
            return 0;
        },
        I: function(a, b, c, d, e) {
            Va(a, b, c, d, 8, "mousemove", e);
            return 0;
        },
        G: function(a, b, c, d, e) {
            Va(a, b, c, d, 6, "mouseup", e);
            return 0;
        },
        w: function(a, b, c, d, e) {
            if (!document || !document.body || !(document.body.requestPointerLock || document.body.pn || document.body.Ln || document.body.bj)) return -1;
            a = fa(a);
            if (!a) return -4;
            kb(a, b, c, d, 20, "pointerlockchange", e);
            kb(a, b, c, d, 20, "mozpointerlockchange", e);
            kb(a, b, c, d, 20, "webkitpointerlockchange", e);
            kb(a, b, c, d, 20, "mspointerlockchange", e);
            return 0;
        },
        r: function(a, b, c, d, e) {
            di(a, b, c, d, 10, "resize", e);
            return 0;
        },
        x: function(a, b, c, d, e) {
            lb(a, b, c, d, 25, "touchcancel", e);
            return 0;
        },
        z: function(a, b, c, d, e) {
            lb(a, b, c, d, 23, "touchend", e);
            return 0;
        },
        y: function(a, b, c, d, e) {
            lb(a, b, c, d, 24, "touchmove", e);
            return 0;
        },
        A: function(a, b, c, d, e) {
            lb(a, b, c, d, 22, "touchstart", e);
            return 0;
        },
        q: function(a, b, c, d) {
            ei(fb[1], a, b, c, 21, "visibilitychange", d);
            return 0;
        },
        D: function(a, b, c, d, e) {
            a = fa(a);
            return "undefined" != typeof a.onwheel ? (fi(a, b, c, d, 9, "wheel", e), 0) : -1;
        },
        va: function(a) {
            mi(y(a));
        },
        qa: function(a, b, c, d, e) {
            function f(T) {
                G ? T() : eb(T);
            }
            var h = a + 112, n = y(h), q = C[h + 36 >> 2], t = C[h + 40 >> 2], v = C[h + 44 >> 2], A = C[h + 48 >> 2], D = C[h + 52 >> 2], r = !!(D & 4), H = !!(D & 32), F = !!(D & 16), G = !!(D & 64), I = T => {
                f(() => {
                    q ? Y(q)(T) : b && b(T);
                });
            }, S = T => {
                f(() => {
                    v ? Y(v)(T) : d && d(T);
                });
            }, B = T => {
                f(() => {
                    t ? Y(t)(T) : c && c(T);
                });
            }, M = T => {
                f(() => {
                    A ? Y(A)(T) : e && e(T);
                });
            };
            D = T => {
                Ob(T, I, B, S, M);
            };
            var W = (T, sb) => {
                fd(U.ri, T, sb.response, va => {
                    f(() => {
                        q ? Y(q)(va) : b && b(va);
                    });
                }, va => {
                    f(() => {
                        q ? Y(q)(va) : b && b(va);
                    });
                });
            }, ha = T => {
                Ob(T, W, B, S, M);
            };
            if ("EM_IDB_STORE" === n) n = C[h + 84 >> 2], fd(U.ri, a, P.slice(n, n + C[h + 88 >> 2]), I, B); else if ("EM_IDB_DELETE" === n) hi(U.ri, a, I, B); else if (F) {
                if (H) return 0;
                Ob(a, r ? W : I, B, S, M);
            } else gi(U.ri, a, I, H ? B : r ? ha : D);
            return a;
        },
        xa: function(a, b) {
            b >>= 2;
            b = {
                alpha: !!m[b + 0],
                depth: !!m[b + 1],
                stencil: !!m[b + 2],
                antialias: !!m[b + 3],
                premultipliedAlpha: !!m[b + 4],
                preserveDrawingBuffer: !!m[b + 5],
                powerPreference: oi[m[b + 6]],
                failIfMajorPerformanceCaveat: !!m[b + 7],
                Kj: m[b + 8],
                bm: m[b + 9],
                rk: m[b + 10],
                Fl: m[b + 11],
                wn: m[b + 12],
                An: m[b + 13]
            };
            a = fa(a);
            return !a || b.Fl ? 0 : p.pi(a, b);
        },
        Aa: function(a) {
            a >>= 2;
            for (var b = 0; 14 > b; ++b) m[a + b] = 0;
            m[a + 0] = m[a + 1] = m[a + 3] = m[a + 4] = m[a + 8] = m[a + 10] = 1;
        },
        wa: function(a) {
            return p.xi(a) ? 0 : -5;
        },
        Ia: function(a, b) {
            var c = 0;
            Wa().forEach(function(d, e) {
                var f = b + c;
                e = C[a + 4 * e >> 2] = f;
                for (f = 0; f < d.length; ++f) X[e++ >> 0] = d.charCodeAt(f);
                X[e >> 0] = 0;
                c += d.length + 1;
            });
            return 0;
        },
        Ja: function(a, b) {
            var c = Wa();
            C[a >> 2] = c.length;
            var d = 0;
            c.forEach(function(e) {
                d += e.length + 1;
            });
            C[b >> 2] = d;
            return 0;
        },
        Nb: Oc,
        L: function(a) {
            try {
                var b = ca.$h(a);
                g.close(b);
                return 0;
            } catch (c) {
                if ("undefined" == typeof g || !(c instanceof g.Ig)) throw c;
                return c.rh;
            }
        },
        Ma: function(a, b, c, d) {
            try {
                a: {
                    var e = ca.$h(a);
                    a = b;
                    for (var f = b = 0; f < c; f++) {
                        var h = C[a >> 2], n = C[a + 4 >> 2];
                        a += 8;
                        var q = g.read(e, X, h, n, void 0);
                        if (0 > q) {
                            var t = -1;
                            break a;
                        }
                        b += q;
                        if (q < n) break;
                    }
                    t = b;
                }
                m[d >> 2] = t;
                return 0;
            } catch (v) {
                if ("undefined" == typeof g || !(v instanceof g.Ig)) throw v;
                return v.rh;
            }
        },
        Ea: function(a, b, c, d, e) {
            try {
                b = c + 2097152 >>> 0 < 4194305 - !!b ? (b >>> 0) + 4294967296 * c : NaN;
                if (isNaN(b)) return 61;
                var f = ca.$h(a);
                g.uh(f, b, d);
                Z = [ f.position >>> 0, (J = f.position, 1 <= +Math.abs(J) ? 0 < J ? (Math.min(+Math.floor(J / 4294967296), 4294967295) | 0) >>> 0 : ~~+Math.ceil((J - +(~~J >>> 0)) / 4294967296) >>> 0 : 0) ];
                m[e >> 2] = Z[0];
                m[e + 4 >> 2] = Z[1];
                f.Bj && 0 === b && 0 === d && (f.Bj = null);
                return 0;
            } catch (h) {
                if ("undefined" == typeof g || !(h instanceof g.Ig)) throw h;
                return h.rh;
            }
        },
        La: function(a, b, c, d) {
            try {
                a: {
                    var e = ca.$h(a);
                    a = b;
                    for (var f = b = 0; f < c; f++) {
                        var h = C[a >> 2], n = C[a + 4 >> 2];
                        a += 8;
                        var q = g.write(e, X, h, n, void 0);
                        if (0 > q) {
                            var t = -1;
                            break a;
                        }
                        b += q;
                    }
                    t = b;
                }
                C[d >> 2] = t;
                return 0;
            } catch (v) {
                if ("undefined" == typeof g || !(v instanceof g.Ig)) throw v;
                return v.rh;
            }
        },
        Ga: mb,
        rf: function(a) {
            l.clear(a);
        },
        ia: function(a, b, c, d) {
            l.clearColor(a, b, c, d);
        },
        Mf: function(a) {
            l.clearDepth(a);
        },
        o: function(a) {
            l.clearStencil(a);
        },
        P: function(a) {
            l.depthMask(!!a);
        },
        sa: function(a, b, c, d) {
            l.viewport(a, b, c, d);
        },
        Ra: Nc,
        K: function() {},
        Ha: function(a, b, c, d) {
            return ii(a, b, c, d);
        }
    };
    (function() {
        function a(e) {
            k.asm = e.exports;
            Ad = k.asm.Nf;
            Bd = e = Ad.buffer;
            k.HEAP8 = X = new Int8Array(e);
            k.HEAP16 = Fa = new Int16Array(e);
            k.HEAP32 = m = new Int32Array(e);
            k.HEAPU8 = P = new Uint8Array(e);
            k.HEAPU16 = V = new Uint16Array(e);
            k.HEAPU32 = C = new Uint32Array(e);
            k.HEAPF32 = L = new Float32Array(e);
            k.HEAPF64 = la = new Float64Array(e);
            Jc = k.asm.yg;
            kd.unshift(k.asm.Of);
            Da("wasm-instantiate");
        }
        function b(e) {
            a(e.instance);
        }
        function c(e) {
            return Vh().then(function(f) {
                return WebAssembly.instantiate(f, d);
            }).then(function(f) {
                return f;
            }).then(e, function(f) {
                ia("failed to asynchronously prepare wasm: " + f);
                ka(f);
            });
        }
        var d = {
            a: pi
        };
        ab("wasm-instantiate");
        if (k.instantiateWasm) try {
            return k.instantiateWasm(d, a);
        } catch (e) {
            return ia("Module.instantiateWasm callback failed with error: " + e), !1;
        }
        (function() {
            return Na || "function" != typeof WebAssembly.instantiateStreaming || Cc(oa) || "function" != typeof fetch ? c(b) : fetch(oa, {
                credentials: "same-origin"
            }).then(function(e) {
                return WebAssembly.instantiateStreaming(e, d).then(b, function(f) {
                    ia("wasm streaming compile failed: " + f);
                    ia("falling back to ArrayBuffer instantiation");
                    return c(b);
                });
            });
        })();
        return {};
    })();
    k.___wasm_call_ctors = function() {
        return (k.___wasm_call_ctors = k.asm.Of).apply(null, arguments);
    };
    var ra = k._free = function() {
        return (ra = k._free = k.asm.Pf).apply(null, arguments);
    }, ba = k._malloc = function() {
        return (ba = k._malloc = k.asm.Qf).apply(null, arguments);
    }, Xa = k._cp6_check_ws = function() {
        return (Xa = k._cp6_check_ws = k.asm.Rf).apply(null, arguments);
    }, Ed = k._florr_fingerprint_audio_done = function() {
        return (Ed = k._florr_fingerprint_audio_done = k.asm.Sf).apply(null, arguments);
    }, bc = k._cp6_canvas_context_lost = function() {
        return (bc = k._cp6_canvas_context_lost = k.asm.Tf).apply(null, arguments);
    }, cc = k._cp6_canvas_context_restored = function() {
        return (cc = k._cp6_canvas_context_restored = k.asm.Uf).apply(null, arguments);
    }, wd = k._cp6_simulate_context_loss = function() {
        return (wd = k._cp6_simulate_context_loss = k.asm.Vf).apply(null, arguments);
    }, qd = k._cp6_browser_quit_confirmation = function() {
        return (qd = k._cp6_browser_quit_confirmation = k.asm.Wf).apply(null, arguments);
    };
    k._cp6_location_hash_changed = function() {
        return (k._cp6_location_hash_changed = k.asm.Xf).apply(null, arguments);
    };
    k._emscripten_sleep = function() {
        return (k._emscripten_sleep = k.asm.Yf).apply(null, arguments);
    };
    k._webRTCProxyOpen = function() {
        return (k._webRTCProxyOpen = k.asm.Zf).apply(null, arguments);
    };
    k._webRTCProxyMessage = function() {
        return (k._webRTCProxyMessage = k.asm._f).apply(null, arguments);
    };
    var xd = k._webRTCProxyClosed = function() {
        return (xd = k._webRTCProxyClosed = k.asm.$f).apply(null, arguments);
    };
    k._Util_GenerateMobImage = function() {
        return (k._Util_GenerateMobImage = k.asm.ag).apply(null, arguments);
    };
    k._Util_GeneratePetalImage = function() {
        return (k._Util_GeneratePetalImage = k.asm.bg).apply(null, arguments);
    };
    k._Util_GetMobs = function() {
        return (k._Util_GetMobs = k.asm.cg).apply(null, arguments);
    };
    k._Util_GetPetals = function() {
        return (k._Util_GetPetals = k.asm.dg).apply(null, arguments);
    };
    k._Util_GetTalents = function() {
        return (k._Util_GetTalents = k.asm.eg).apply(null, arguments);
    };
    k._Util_CalculateDropChance = function() {
        return (k._Util_CalculateDropChance = k.asm.fg).apply(null, arguments);
    };
    k._Util_GetAssemblerMatrix = function() {
        return (k._Util_GetAssemblerMatrix = k.asm.gg).apply(null, arguments);
    };
    var Fd = k._xsolla_close_iframe = function() {
        return (Fd = k._xsolla_close_iframe = k.asm.hg).apply(null, arguments);
    }, Vb = k._cp6_auth_create_done = function() {
        return (Vb = k._cp6_auth_create_done = k.asm.ig).apply(null, arguments);
    }, Wb = k._cp6_auth_get_done = function() {
        return (Wb = k._cp6_auth_get_done = k.asm.jg).apply(null, arguments);
    }, Cd = k._cp6_text_input_focus = function() {
        return (Cd = k._cp6_text_input_focus = k.asm.kg).apply(null, arguments);
    }, pd = k._cp6_on_paste = function() {
        return (pd = k._cp6_on_paste = k.asm.lg).apply(null, arguments);
    }, rd = k._cp6_on_copy = function() {
        return (rd = k._cp6_on_copy = k.asm.mg).apply(null, arguments);
    }, sd = k._cp6_on_cut = function() {
        return (sd = k._cp6_on_cut = k.asm.ng).apply(null, arguments);
    }, Xb = k._le_check = function() {
        return (Xb = k._le_check = k.asm.og).apply(null, arguments);
    }, ud = k._cp6_force_disconnect = function() {
        return (ud = k._cp6_force_disconnect = k.asm.pg).apply(null, arguments);
    }, vd = k._cp6_force_server_id = function() {
        return (vd = k._cp6_force_server_id = k.asm.qg).apply(null, arguments);
    }, Dd = k._cp6_timeout_fire = function() {
        return (Dd = k._cp6_timeout_fire = k.asm.rg).apply(null, arguments);
    }, uc = k._cp6_image_loaded = function() {
        return (uc = k._cp6_image_loaded = k.asm.sg).apply(null, arguments);
    };
    k._aip_complete = function() {
        return (k._aip_complete = k.asm.tg).apply(null, arguments);
    };
    k._main = function() {
        return (k._main = k.asm.ug).apply(null, arguments);
    };
    var Ya = k._cp6_force_jsinterface_flush = function() {
        return (Ya = k._cp6_force_jsinterface_flush = k.asm.vg).apply(null, arguments);
    }, td = k._cp6_mouse_wheel = function() {
        return (td = k._cp6_mouse_wheel = k.asm.wg).apply(null, arguments);
    }, Tb = k._cp6_window_blur = function() {
        return (Tb = k._cp6_window_blur = k.asm.xg).apply(null, arguments);
    }, Hc = k.stackSave = function() {
        return (Hc = k.stackSave = k.asm.zg).apply(null, arguments);
    }, Ic = k.stackRestore = function() {
        return (Ic = k.stackRestore = k.asm.Ag).apply(null, arguments);
    }, Ga = k.stackAlloc = function() {
        return (Ga = k.stackAlloc = k.asm.Bg).apply(null, arguments);
    };
    k.dynCall_jiji = function() {
        return (k.dynCall_jiji = k.asm.Cg).apply(null, arguments);
    };
    k.dynCall_ji = function() {
        return (k.dynCall_ji = k.asm.Dg).apply(null, arguments);
    };
    k.dynCall_viijii = function() {
        return (k.dynCall_viijii = k.asm.Eg).apply(null, arguments);
    };
    k.dynCall_iiiiij = function() {
        return (k.dynCall_iiiiij = k.asm.Fg).apply(null, arguments);
    };
    k.dynCall_iiiiijj = function() {
        return (k.dynCall_iiiiijj = k.asm.Gg).apply(null, arguments);
    };
    k.dynCall_iiiiiijj = function() {
        return (k.dynCall_iiiiiijj = k.asm.Hg).apply(null, arguments);
    };
    var ob;
    Ma = function b() {
        ob || jd();
        ob || (Ma = b);
    };
    if (k.preInit) for ("function" == typeof k.preInit && (k.preInit = [ k.preInit ]); 0 < k.preInit.length; ) k.preInit.pop()();
    var ld = !0;
    k.noInitialRun && (ld = !1);
    jd();
})();