// The derived JS calls these two functions at its existing network bridges.
// These functions never fabricate a response or change a message payload.
(() => {
  'use strict';

  // Shared zero-allocation local-space path bounds tracker + unified single-layer
  // Canvas 2D hook dispatcher. In live gameplay (worldActive=1) when no modal UI
  // panel (Settings/Talents/Guild), chat bar, or squad join/merge popup is active,
  // ALL 19 main Canvas2D methods (14 shape/path methods + fillText, strokeText,
  // roundRect, drawImage, plus never-wrapped arc) and offscreen text/roundRect
  // methods are restored directly to their native prototype implementations,
  // giving zero JS overhead under Super/Eternal/Unique Antennae (+900% FOV).
  const canvasHooks = (() => {
    let minX = Infinity;
    let minY = Infinity;
    let maxX = -Infinity;
    let maxY = -Infinity;
    let radius = 0;
    let pathCanvas = null;
    let pathActive = false;
    let reentrantDepth = 0;
    let mainCanvas = null;
    let worldActiveFlag = false;
    let panelHooksUntil = 0;
    let textHooksUntil = 0;
    let squadPopupHooksUntil = 0;
    let panelMode = true;
    let uiTextMode = true;
    let strokeTextMode = true;
    let squadTextMode = true;

    const trackedOffscreens = new WeakSet();
    const callbacks = {
      guildFillRect: null,
      extFillRect: null,
      extStrokeRect: null,
      guildFill: null,
      extFill: null,
      guildStroke: null,
      extStroke: null,
      guildClip: null,
      extSave: null,
      extRestore: null,
      extClip: null,
      superCraftRoundRect: null,
      guildStrokeTextMain: null,
      guildStrokeTextOff: null,
      guildFillTextMain: null,
      guildFillTextOff: null,
      superCraftFillTextMain: null,
      superCraftFillTextOff: null,
      extFillTextMain: null,
      extFillTextOff: null,
      guildDrawImageMain: null,
      superCraftDrawImageMain: null,
      extDrawImageMain: null,
      clearMain: [],
      clearOff: [],
      resetPanelState: [],
    };

    const isMainCanvas = (ctx) => {
      const c = ctx.canvas;
      if (!c) return false;
      if (c === mainCanvas) return true;
      if (c.id === 'canvas') {
        mainCanvas = c;
        return true;
      }
      return false;
    };

    const resetPath = (c) => {
      minX = Infinity;
      minY = Infinity;
      maxX = -Infinity;
      maxY = -Infinity;
      radius = 0;
      pathCanvas = c;
      pathActive = true;
    };
    const clearPathState = () => {
      minX = Infinity;
      minY = Infinity;
      maxX = -Infinity;
      maxY = -Infinity;
      radius = 0;
      pathCanvas = null;
      pathActive = false;
    };
    const addPt = (x, y) => {
      if (x < minX) minX = x;
      if (x > maxX) maxX = x;
      if (y < minY) minY = y;
      if (y > maxY) maxY = y;
    };

    const projectUiBox = (ctx, x0, y0, x1, y1, localRadius) => {
      const m = typeof ctx.getTransform === 'function'
        ? ctx.getTransform()
        : { a: 1, b: 0, c: 0, d: 1, e: 0, f: 0 };
      if (Math.abs(m.b) > 1e-4 || Math.abs(m.c) > 1e-4 || m.a <= 0 || m.d <= 0) {
        return null;
      }
      const px0 = m.a * x0 + m.e;
      const px1 = m.a * x1 + m.e;
      const py0 = m.d * y0 + m.f;
      const py1 = m.d * y1 + m.f;
      const left = px0 < px1 ? px0 : px1;
      const right = px0 > px1 ? px0 : px1;
      const top = py0 < py1 ? py0 : py1;
      const bottom = py0 > py1 ? py0 : py1;
      const width = right - left;
      const height = bottom - top;
      if (!(width > 0 && height > 0)) return null;
      return {
        left,
        top,
        right,
        bottom,
        width,
        height,
        scaleY: m.d,
        radius: localRadius * m.d,
      };
    };

    const hasPath = (c) => (
      pathActive && pathCanvas === c && minX < maxX && minY < maxY &&
      Number.isFinite(minX) && Number.isFinite(maxX)
    );

    const sharedCanvasPath = {
      enterReentrant() { ++reentrantDepth; },
      leaveReentrant() { if (reentrantDepth > 0) --reentrantDepth; },
      isReentrant() { return reentrantDepth > 0; },
      hasPath,
      projectCurrent(ctx) {
        if (!hasPath(ctx.canvas)) return null;
        return projectUiBox(ctx, minX, minY, maxX, maxY, radius);
      },
      projectRect(ctx, x, y, w, h) {
        return projectUiBox(ctx, x, y, x + w, y + h, 0);
      },
    };

    const callDrawImage = (fn, ctx, argc, img, a1, a2, a3, a4, a5, a6, a7, a8) => {
      if (argc === 3) return fn.call(ctx, img, a1, a2);
      if (argc === 5) return fn.call(ctx, img, a1, a2, a3, a4);
      if (argc === 9) return fn.call(ctx, img, a1, a2, a3, a4, a5, a6, a7, a8);
      return fn.apply(ctx, Array.prototype.slice.call(arguments, 3));
    };

    const mainProto = typeof CanvasRenderingContext2D !== 'undefined'
      ? CanvasRenderingContext2D.prototype
      : null;
    const offProto = typeof OffscreenCanvasRenderingContext2D !== 'undefined'
      ? OffscreenCanvasRenderingContext2D.prototype
      : null;

    const orig = {};
    const panelWrappers = {};
    const textWrappers = {};
    const strokeTextWrappers = {};
    const installed = {};
    const offOrig = {};
    const offTextWrappers = {};
    const offStrokeTextWrappers = {};
    const offInstalled = {};

    const setProtoMethod = (proto, origMap, installedMap, name, fn) => {
      if (!proto || typeof origMap[name] !== 'function') return;
      const prev = installedMap[name] || origMap[name];
      if (proto[name] === prev) {
        proto[name] = fn;
        installedMap[name] = fn;
      }
    };

    const hasActiveChatInput = () => {
      if (typeof document === 'undefined') return false;
      const ae = document.activeElement;
      return Boolean(ae && ae.className === 'textInput');
    };

    const syncModes = (wantPanel, wantText, wantStrokeText, wantSquadText) => {
      squadTextMode = Boolean(wantSquadText);
      if (!mainProto) return;
      if (wantPanel !== panelMode) {
        panelMode = wantPanel;
        for (const name of Object.keys(panelWrappers)) {
          setProtoMethod(mainProto, orig, installed, name, panelMode ? panelWrappers[name] : orig[name]);
        }
        clearPathState();
        for (let i = 0; i < callbacks.resetPanelState.length; ++i) {
          callbacks.resetPanelState[i]();
        }
      }
      if (wantText !== uiTextMode) {
        uiTextMode = wantText;
        for (const name of Object.keys(textWrappers)) {
          setProtoMethod(mainProto, orig, installed, name, uiTextMode ? textWrappers[name] : orig[name]);
        }
        if (offProto) {
          for (const name of Object.keys(offTextWrappers)) {
            setProtoMethod(offProto, offOrig, offInstalled, name, uiTextMode ? offTextWrappers[name] : offOrig[name]);
          }
        }
      }
      if (wantStrokeText !== strokeTextMode) {
        strokeTextMode = wantStrokeText;
        for (const name of Object.keys(strokeTextWrappers)) {
          setProtoMethod(mainProto, orig, installed, name, strokeTextMode ? strokeTextWrappers[name] : orig[name]);
        }
        if (offProto) {
          for (const name of Object.keys(offStrokeTextWrappers)) {
            setProtoMethod(
              offProto, offOrig, offInstalled, name,
              strokeTextMode ? offStrokeTextWrappers[name] : offOrig[name],
            );
          }
        }
      }
    };

    const wakePanelHooks = (now, durationMs = 450) => {
      const target = (Number.isFinite(now) ? now : performance.now()) + durationMs;
      if (target > panelHooksUntil) panelHooksUntil = target;
    };

    const wakeTextHooks = (now, durationMs = 600) => {
      const target = (Number.isFinite(now) ? now : performance.now()) + durationMs;
      if (target > textHooksUntil) textHooksUntil = target;
    };

    const wakeSquadPopupHooks = (now, durationMs = 16000) => {
      const target = (Number.isFinite(now) ? now : performance.now()) + durationMs;
      if (target > squadPopupHooksUntil) squadPopupHooksUntil = target;
    };

    const installTextAndClearOnProto = (proto, isMainProto) => {
      if (!proto) return;
      const origMap = isMainProto ? orig : offOrig;
      const textMap = isMainProto ? textWrappers : offTextWrappers;
      const strokeMap = isMainProto ? strokeTextWrappers : offStrokeTextWrappers;
      const installedMap = isMainProto ? installed : offInstalled;

      const origFillText = proto.fillText;
      if (typeof origFillText === 'function') {
        origMap.fillText = origFillText;
        textMap.fillText = function (rawText, x, y, maxW) {
          const argc = arguments.length;
          if (reentrantDepth > 0 || !this.canvas) {
            return argc <= 3 ? origFillText.call(this, rawText, x, y) : origFillText.call(this, rawText, x, y, maxW);
          }
          if (isMainProto && isMainCanvas(this)) {
            const guildRes = (panelMode || squadTextMode) && callbacks.guildFillTextMain
              ? callbacks.guildFillTextMain(this, rawText, x, y)
              : null;
            if (guildRes && guildRes.skip) return;
            const drawText = guildRes && guildRes.text !== null && guildRes.text !== undefined
              ? guildRes.text
              : rawText;
            const res = argc <= 3
              ? origFillText.call(this, drawText, x, y)
              : origFillText.call(this, drawText, x, y, maxW);
            if (guildRes && guildRes.post) guildRes.post(this);
            if (callbacks.superCraftFillTextMain) callbacks.superCraftFillTextMain(this, rawText, x, y);
            if (panelMode && callbacks.extFillTextMain) callbacks.extFillTextMain(this, rawText, x, y);
            return res;
          }
          const guildOff = (panelMode || squadTextMode) && callbacks.guildFillTextOff
            ? callbacks.guildFillTextOff(this, rawText, x, y, true)
            : null;
          if (guildOff && guildOff.skip) return;
          const drawText = guildOff && guildOff.text !== null && guildOff.text !== undefined
            ? guildOff.text
            : rawText;
          const res = argc <= 3
            ? origFillText.call(this, drawText, x, y)
            : origFillText.call(this, drawText, x, y, maxW);
          if (guildOff && guildOff.post) guildOff.post(this);
          if (callbacks.superCraftFillTextOff) callbacks.superCraftFillTextOff(this, rawText, x, y);
          if (panelMode && callbacks.extFillTextOff) callbacks.extFillTextOff(this, rawText, x, y);
          return res;
        };
        proto.fillText = textMap.fillText;
        installedMap.fillText = textMap.fillText;
      }

      const origStrokeText = proto.strokeText;
      if (typeof origStrokeText === 'function') {
        origMap.strokeText = origStrokeText;
        strokeMap.strokeText = function (rawText, x, y, maxW) {
          const argc = arguments.length;
          if (reentrantDepth > 0 || !this.canvas) {
            return argc <= 3 ? origStrokeText.call(this, rawText, x, y) : origStrokeText.call(this, rawText, x, y, maxW);
          }
          if (isMainProto && isMainCanvas(this)) {
            const guildRes = (panelMode || squadTextMode) && callbacks.guildStrokeTextMain
              ? callbacks.guildStrokeTextMain(this, rawText, x, y)
              : null;
            if (guildRes && guildRes.skip) return;
            const drawText = guildRes && guildRes.text !== null && guildRes.text !== undefined
              ? guildRes.text
              : rawText;
            return argc <= 3
              ? origStrokeText.call(this, drawText, x, y)
              : origStrokeText.call(this, drawText, x, y, maxW);
          }
          const guildOff = (panelMode || squadTextMode) && callbacks.guildStrokeTextOff
            ? callbacks.guildStrokeTextOff(this, rawText, x, y, false)
            : null;
          if (guildOff && guildOff.skip) return;
          const drawText = guildOff && guildOff.text !== null && guildOff.text !== undefined
            ? guildOff.text
            : rawText;
          return argc <= 3
            ? origStrokeText.call(this, drawText, x, y)
            : origStrokeText.call(this, drawText, x, y, maxW);
        };
        proto.strokeText = strokeMap.strokeText;
        installedMap.strokeText = strokeMap.strokeText;
      }

      const origClearRect = proto.clearRect;
      if (typeof origClearRect === 'function') {
        proto.clearRect = function (x, y, w, h) {
          const res = origClearRect.call(this, x, y, w, h);
          if (reentrantDepth > 0 || !this.canvas) return res;
          if (isMainProto && isMainCanvas(this)) {
            if (w >= this.canvas.width * 0.9 && h >= this.canvas.height * 0.9) {
              clearPathState();
              for (let i = 0; i < callbacks.clearMain.length; ++i) {
                callbacks.clearMain[i]();
              }
            }
          } else {
            for (let i = 0; i < callbacks.clearOff.length; ++i) {
              callbacks.clearOff[i](this, x, y, w, h);
            }
          }
          return res;
        };
      }

      const origRoundRect = proto.roundRect;
      if (typeof origRoundRect === 'function') {
        origMap.roundRect = origRoundRect;
        textMap.roundRect = function (x, y, w, h, radii) {
          if (isMainProto && panelMode && reentrantDepth === 0 && isMainCanvas(this)) {
            if (!pathActive || pathCanvas !== this.canvas) {
              pathCanvas = this.canvas;
              pathActive = true;
            }
            addPt(x, y);
            addPt(x + w, y + h);
            const r = radii && typeof radii === 'object' && 'length' in radii
              ? Number(radii[0])
              : Number(radii);
            if (r > 0 && Number.isFinite(r)) radius = r;
          }
          const res = origRoundRect.call(this, x, y, w, h, radii);
          if (reentrantDepth === 0 && this.canvas && callbacks.superCraftRoundRect) {
            callbacks.superCraftRoundRect(this, x, y, w, h, radii, isMainProto && isMainCanvas(this));
          }
          return res;
        };
        proto.roundRect = textMap.roundRect;
        installedMap.roundRect = textMap.roundRect;
      }
    };

    if (mainProto) {
      const names = [
        'beginPath', 'moveTo', 'lineTo', 'quadraticCurveTo', 'bezierCurveTo', 'arcTo',
        'rect', 'save', 'restore', 'clip', 'fillRect', 'strokeRect', 'fill',
        'stroke', 'drawImage',
      ];
      for (const name of names) {
        if (typeof mainProto[name] === 'function') orig[name] = mainProto[name];
      }

      if (orig.beginPath) {
        panelWrappers.beginPath = function () {
          if (reentrantDepth === 0 && isMainCanvas(this)) resetPath(this.canvas);
          return orig.beginPath.call(this);
        };
      }
      if (orig.moveTo) {
        panelWrappers.moveTo = function (x, y) {
          if (reentrantDepth === 0 && pathActive && this.canvas === pathCanvas) addPt(x, y);
          return orig.moveTo.call(this, x, y);
        };
      }
      if (orig.lineTo) {
        panelWrappers.lineTo = function (x, y) {
          if (reentrantDepth === 0 && pathActive && this.canvas === pathCanvas) addPt(x, y);
          return orig.lineTo.call(this, x, y);
        };
      }
      if (orig.quadraticCurveTo) {
        panelWrappers.quadraticCurveTo = function (cpx, cpy, x, y) {
          if (reentrantDepth === 0 && pathActive && this.canvas === pathCanvas) {
            addPt(cpx, cpy);
            addPt(x, y);
            if (radius === 0) {
              const rx = Math.abs(x - cpx);
              const ry = Math.abs(y - cpy);
              const r = rx > ry ? rx : ry;
              if (r > 0 && Number.isFinite(r)) radius = r;
            }
          }
          return orig.quadraticCurveTo.call(this, cpx, cpy, x, y);
        };
      }
      if (orig.bezierCurveTo) {
        panelWrappers.bezierCurveTo = function (cp1x, cp1y, cp2x, cp2y, x, y) {
          if (reentrantDepth === 0 && pathActive && this.canvas === pathCanvas) {
            addPt(cp1x, cp1y);
            addPt(cp2x, cp2y);
            addPt(x, y);
          }
          return orig.bezierCurveTo.call(this, cp1x, cp1y, cp2x, cp2y, x, y);
        };
      }
      if (orig.arcTo) {
        panelWrappers.arcTo = function (x1, y1, x2, y2, r) {
          if (reentrantDepth === 0 && pathActive && this.canvas === pathCanvas) {
            addPt(x1, y1);
            addPt(x2, y2);
            if (radius === 0 && r > 0 && Number.isFinite(r)) radius = r;
          }
          return orig.arcTo.call(this, x1, y1, x2, y2, r);
        };
      }
      if (orig.rect) {
        panelWrappers.rect = function (x, y, w, h) {
          if (reentrantDepth === 0 && isMainCanvas(this)) {
            if (!pathActive || pathCanvas !== this.canvas) {
              pathCanvas = this.canvas;
              pathActive = true;
            }
            addPt(x, y);
            addPt(x + w, y + h);
          }
          return orig.rect.call(this, x, y, w, h);
        };
      }
      if (orig.save) {
        panelWrappers.save = function () {
          if (reentrantDepth === 0 && isMainCanvas(this) && callbacks.extSave) callbacks.extSave();
          return orig.save.call(this);
        };
      }
      if (orig.restore) {
        panelWrappers.restore = function () {
          const res = orig.restore.call(this);
          if (reentrantDepth === 0 && isMainCanvas(this) && callbacks.extRestore) callbacks.extRestore(this);
          return res;
        };
      }
      if (orig.clip) {
        panelWrappers.clip = function (a, b) {
          const argc = arguments.length;
          const res = argc === 0 ? orig.clip.call(this) : argc === 1 ? orig.clip.call(this, a) : orig.clip.call(this, a, b);
          if (reentrantDepth === 0 && isMainCanvas(this)) {
            if (callbacks.guildClip && (argc === 0 || typeof a === 'string')) callbacks.guildClip(this);
            if (callbacks.extClip) callbacks.extClip();
          }
          return res;
        };
      }
      if (orig.fillRect) {
        panelWrappers.fillRect = function (x, y, w, h) {
          const res = orig.fillRect.call(this, x, y, w, h);
          if (reentrantDepth === 0 && isMainCanvas(this)) {
            const style = this.fillStyle;
            if (callbacks.guildFillRect) callbacks.guildFillRect(this, x, y, w, h, style);
            if (callbacks.extFillRect) callbacks.extFillRect(this, x, y, w, h, style);
          }
          return res;
        };
      }
      if (orig.strokeRect) {
        panelWrappers.strokeRect = function (x, y, w, h) {
          const res = orig.strokeRect.call(this, x, y, w, h);
          if (reentrantDepth === 0 && isMainCanvas(this) && callbacks.extStrokeRect) {
            callbacks.extStrokeRect(this, x, y, w, h, this.strokeStyle);
          }
          return res;
        };
      }
      if (orig.stroke) {
        panelWrappers.stroke = function (a) {
          const argc = arguments.length;
          const res = argc === 0 ? orig.stroke.call(this) : orig.stroke.call(this, a);
          if (reentrantDepth === 0 && argc === 0 && isMainCanvas(this) && hasPath(this.canvas)) {
            const style = this.strokeStyle;
            if (callbacks.guildStroke) callbacks.guildStroke(this, style);
            if (callbacks.extStroke) callbacks.extStroke(this, style);
          }
          return res;
        };
      }
      if (orig.fill) {
        const dispatchPanelFill = (ctx) => {
          if (!hasPath(ctx.canvas)) return;
          const style = ctx.fillStyle;
          if (callbacks.guildFill) callbacks.guildFill(ctx, style);
          if (callbacks.extFill) callbacks.extFill(ctx, style);
        };
        panelWrappers.fill = function (a, b) {
          const argc = arguments.length;
          const res = argc === 0 ? orig.fill.call(this) : argc === 1 ? orig.fill.call(this, a) : orig.fill.call(this, a, b);
          if (reentrantDepth === 0 && (argc === 0 || typeof a === 'string') && isMainCanvas(this)) {
            dispatchPanelFill(this);
          }
          return res;
        };
      }

      // Install panel wrappers initially so synchronous unit tests that never
      // invoke preMainLoop work identically out of the box.
      for (const name of Object.keys(panelWrappers)) {
        mainProto[name] = panelWrappers[name];
        installed[name] = panelWrappers[name];
      }

      installTextAndClearOnProto(mainProto, true);
      if (offProto) installTextAndClearOnProto(offProto, false);

      if (orig.drawImage) {
        textWrappers.drawImage = function (img, a1, a2, a3, a4, a5, a6, a7, a8) {
          const argc = arguments.length;
          if (reentrantDepth > 0 || !img || !trackedOffscreens.has(img) || !isMainCanvas(this)) {
            return callDrawImage(orig.drawImage, this, argc, img, a1, a2, a3, a4, a5, a6, a7, a8);
          }
          const srcW = Number(img.width) || 0;
          const srcH = Number(img.height) || 0;
          if (srcW <= 0 || srcH <= 0) {
            return callDrawImage(orig.drawImage, this, argc, img, a1, a2, a3, a4, a5, a6, a7, a8);
          }
          let sx = 0, sy = 0, sw = srcW, sh = srcH, dx, dy, dw, dh;
          if (argc === 3) {
            dx = a1; dy = a2; dw = srcW; dh = srcH;
          } else if (argc === 5) {
            dx = a1; dy = a2; dw = a3; dh = a4;
          } else if (argc >= 9) {
            sx = a1; sy = a2; sw = a3; sh = a4;
            dx = a5; dy = a6; dw = a7; dh = a8;
          } else {
            return callDrawImage(orig.drawImage, this, argc, img, a1, a2, a3, a4, a5, a6, a7, a8);
          }
          if (!(sw > 0 && sh > 0 && dw > 0 && dh > 0)) {
            return callDrawImage(orig.drawImage, this, argc, img, a1, a2, a3, a4, a5, a6, a7, a8);
          }
          const drawOrig = () => callDrawImage(orig.drawImage, this, argc, img, a1, a2, a3, a4, a5, a6, a7, a8);
          let res;
          let handledByGuild = false;
          if ((panelMode || squadTextMode) && callbacks.guildDrawImageMain) {
            const g = callbacks.guildDrawImageMain(this, img, sx, sy, sw, sh, dx, dy, dw, dh, drawOrig);
            if (g && g.handled) {
              handledByGuild = true;
              res = g.res;
            }
          }
          if (!handledByGuild) res = drawOrig();
          if (callbacks.superCraftDrawImageMain) {
            callbacks.superCraftDrawImageMain(this, img, argc, sx, sy, sw, sh, dx, dy, dw, dh);
          }
          if (panelMode && callbacks.extDrawImageMain) {
            callbacks.extDrawImageMain(this, img, sx, sy, sw, sh, dx, dy, dw, dh);
          }
          return res;
        };
        mainProto.drawImage = textWrappers.drawImage;
        installed.drawImage = textWrappers.drawImage;
      }
    }

    // Wake panel or chat text hooks immediately before the next frame ONLY when
    // clicking actual UI corner/rail strips or pressing UI/chat keys, so center
    // playfield combat clicks never wake heavy Canvas2D hooks under Antennae.
    if (typeof window !== 'undefined' && typeof window.addEventListener === 'function') {
      const onUiWakePointer = (event) => {
        if (!worldActiveFlag || (panelMode && uiTextMode)) return;
        const c = mainCanvas || document?.getElementById?.('canvas');
        if (!c) return;
        const pt = sharedEventToCanvasPoint(c, event);
        if (!pt) return;
        const leftRail = pt.x <= Math.max(110, c.width * 0.10);
        const rightEdge = pt.x >= c.width - Math.max(110, c.width * 0.10);
        const topEdge = pt.y <= Math.max(110, c.height * 0.14);
        const bottomEdge = pt.y >= c.height - Math.max(110, c.height * 0.15);
        const bottomLeftPanel = pt.x <= Math.max(180, c.width * 0.16) && bottomEdge;
        if (!panelMode && (leftRail || bottomLeftPanel || (rightEdge && (topEdge || bottomEdge)))) {
          const now = performance.now();
          wakePanelHooks(now, 500);
          syncModes(true, true, true, squadTextMode);
          return;
        }
        const bottomLeftChat = pt.x <= Math.max(420, c.width * 0.36) &&
          pt.y >= c.height - Math.max(140, c.height * 0.18);
        if (!uiTextMode && bottomLeftChat) {
          const now = performance.now();
          wakeTextHooks(now, 800);
          syncModes(panelMode, true, strokeTextMode, squadTextMode);
        }
      };
      const onUiWakeKey = (event) => {
        if (!worldActiveFlag) return;
        const code = String(event?.code || '');
        const key = String(event?.key || '');
        if (!panelMode && (
            code === 'Escape' || code === 'KeyX' || code === 'KeyC' ||
            code === 'KeyZ' || code === 'KeyT' || code === 'KeyG' ||
            code === 'KeyM' || code === 'KeyV' || code === 'KeyP' || code === 'KeyO')) {
          const now = performance.now();
          wakePanelHooks(now, 500);
          syncModes(true, true, true, squadTextMode);
        } else if (!uiTextMode && (code === 'Enter' || key === 'Enter' || event?.keyCode === 13)) {
          const now = performance.now();
          wakeTextHooks(now, 800);
          syncModes(panelMode, true, strokeTextMode, squadTextMode);
        }
      };
      window.addEventListener('pointerdown', onUiWakePointer, { capture: true, passive: true });
      window.addEventListener('touchstart', onUiWakePointer, { capture: true, passive: true });
      window.addEventListener('keydown', onUiWakeKey, { capture: true, passive: true });
    }

    return {
      path: sharedCanvasPath,
      callbacks,
      orig,
      isMainCanvas,
      markOffscreen(c) { if (c) trackedOffscreens.add(c); },
      notifyOffscreenCleared(ctx) {
        const c = ctx?.canvas;
        if (!c) return;
        trackedOffscreens.delete(c);
        if (reentrantDepth > 0) return;
        const w = Number(c.width) || 0;
        const h = Number(c.height) || 0;
        for (let i = 0; i < callbacks.clearOff.length; ++i) {
          callbacks.clearOff[i](ctx, 0, 0, w, h);
        }
      },
      isWorldActive() { return worldActiveFlag; },
      isPanelMode() { return panelMode; },
      isUiTextMode() { return uiTextMode; },
      isSquadPopupMode() { return squadTextMode; },
      isChatActive(now) {
        const t = Number.isFinite(now) ? now : performance.now();
        return !worldActiveFlag || t <= textHooksUntil || hasActiveChatInput();
      },
      wakePanelHooks,
      wakeTextHooks,
      wakeSquadPopupHooks,
      syncFrame(worldActive, now) {
        worldActiveFlag = Boolean(worldActive);
        const wantPanel = !worldActiveFlag || now <= panelHooksUntil;
        const wantSquad = !worldActiveFlag || now <= squadPopupHooksUntil;
        const wantText = wantPanel || wantSquad || now <= textHooksUntil || hasActiveChatInput();
        const wantStrokeText = wantPanel || wantSquad;
        syncModes(wantPanel, wantText, wantStrokeText, wantSquad);
      },
      getStats() {
        return {
          panelMode,
          uiTextMode,
          strokeTextMode,
          squadTextMode,
          minimapMode: false,
          worldActive: worldActiveFlag,
        };
      },
    };
  })();
  const sharedCanvasPath = canvasHooks.path;

  // Convert pointer/touch/mouse client coordinates into canvas backing-store pixels,
  // inverting the 90° clockwise CSS rotation applied in mobile portrait fake-landscape mode
  // (#canvas[data-fake-landscape="true"] { transform: translate(100dvw, 0) rotate(90deg); }).
  function sharedEventToCanvasPoint(canvas, event) {
    if (!canvas || !event) return null;
    const touch = event.changedTouches?.[0] ?? event.touches?.[0];
    const clientX = event.clientX ?? touch?.clientX;
    const clientY = event.clientY ?? touch?.clientY;
    if (!Number.isFinite(clientX) || !Number.isFinite(clientY)) return null;
    const rect = typeof canvas.getBoundingClientRect === 'function' ? canvas.getBoundingClientRect() : null;
    if (!rect || !rect.width || !rect.height) return null;
    const fakeLandscape = canvas.dataset?.fakeLandscape === 'true' ||
      (typeof canvas.getAttribute === 'function' && canvas.getAttribute('data-fake-landscape') === 'true');
    if (fakeLandscape) {
      return {
        canvas,
        x: (clientY - rect.top) * canvas.width / rect.height,
        y: (rect.right - clientX) * canvas.height / rect.width,
      };
    }
    return {
      canvas,
      x: (clientX - rect.left) * canvas.width / rect.width,
      y: (clientY - rect.top) * canvas.height / rect.height,
    };
  }

  // The frozen client draws its account and social controls on the canvas. Keep
  // the original renderer, but remove the Apple/Discord targets from its output
  // and input path before the client can expose them to the player.
  function installSocialUiFilter() {
    const hidden = [];
    let loginBackground;
    let loginBackgroundContext;
    let copying = false;
    const targetText = (value) =>
      /(?:apple|discord|アップル|ディスコード)/i.test(String(value));
    const point = (matrix, x, y) => ({
      x: matrix.a * x + matrix.c * y + matrix.e,
      y: matrix.b * x + matrix.d * y + matrix.f,
    });
    const rememberLoginBackground = (context) => {
      if (copying || !context.canvas || context.canvas.id !== 'canvas') return;
      if (!loginBackground || loginBackground.width !== context.canvas.width ||
          loginBackground.height !== context.canvas.height) {
        loginBackground = document.createElement('canvas');
        loginBackground.width = context.canvas.width;
        loginBackground.height = context.canvas.height;
        loginBackgroundContext = loginBackground.getContext('2d');
      }
      copying = true;
      loginBackgroundContext.setTransform(1, 0, 0, 1, 0, 0);
      loginBackgroundContext.clearRect(0, 0, loginBackground.width, loginBackground.height);
      loginBackgroundContext.drawImage(context.canvas, 0, 0);
      copying = false;
    };
    const captureRegion = (context, region) => {
      const x = Math.max(0, Math.floor(region.x));
      const y = Math.max(0, Math.floor(region.y));
      const right = Math.min(context.canvas.width, Math.ceil(region.x + region.width));
      const bottom = Math.min(context.canvas.height, Math.ceil(region.y + region.height));
      const width = right - x;
      const height = bottom - y;
      if (width <= 0 || height <= 0) return null;
      const snapshot = document.createElement('canvas');
      snapshot.width = width;
      snapshot.height = height;
      snapshot.getContext('2d').drawImage(
        context.canvas, x, y, width, height, 0, 0, width, height,
      );
      return { x, y, width, height, snapshot };
    };
    const restore = (context, region, source) => {
      if (!region || !source) return;
      copying = true;
      try {
        context.save();
        context.setTransform(1, 0, 0, 1, 0, 0);
        context.drawImage(
          source, region.x, region.y, region.width, region.height,
          region.x, region.y, region.width, region.height,
        );
        context.restore();
      } finally {
        copying = false;
      }
    };
    const hideTarget = function (text, x, y) {
      if (this.canvas?.id !== 'canvas') return false;
      const raw = typeof text === 'string' ? text : String(text ?? '');
      if (raw.length < 5 || !targetText(raw)) return false;
      const matrix = this.getTransform();
      const metrics = this.measureText(String(text));
      const center = point(matrix,
        x + (metrics.actualBoundingBoxRight - metrics.actualBoundingBoxLeft) / 2,
        y + (metrics.actualBoundingBoxDescent - metrics.actualBoundingBoxAscent) / 2);
      const scaleX = Math.max(0.01, Math.hypot(matrix.a, matrix.b));
      const scaleY = Math.max(0.01, Math.hypot(matrix.c, matrix.d));
      const loginButton = Boolean(loginBackground) && String(text).length <= 64 &&
        Math.abs(center.x - this.canvas.width / 2) < this.canvas.width * .2 &&
        center.y > this.canvas.height * .45 && center.y < this.canvas.height * .7;
      const width = (loginButton ? 220 : metrics.width + 32) * scaleX;
      const height = (loginButton ? 42 : 28) * scaleY;
      const region = {
        x: Math.max(0, (loginButton ? this.canvas.width / 2 : center.x) - width / 2),
        y: Math.max(0, center.y - height / 2),
        width: Math.min(this.canvas.width, width),
        height: Math.min(this.canvas.height, height),
      };
      const captured = loginButton ? null : captureRegion(this, region);
      if (!loginButton && !captured) return true;
      const target = captured ?? {
        x: Math.max(0, Math.floor(region.x)),
        y: Math.max(0, Math.floor(region.y)),
        width: Math.min(this.canvas.width, Math.ceil(region.x + region.width)) -
          Math.max(0, Math.floor(region.x)),
        height: Math.min(this.canvas.height, Math.ceil(region.y + region.height)) -
          Math.max(0, Math.floor(region.y)),
      };
      hidden.push(target);
      while (hidden.length > 64) hidden.shift();
      restore(this, target, loginButton ? loginBackground : captured.snapshot);
      return true;
    };
    const fillText = CanvasRenderingContext2D.prototype.fillText;
    const strokeText = CanvasRenderingContext2D.prototype.strokeText;
    const clearRect = CanvasRenderingContext2D.prototype.clearRect;
    CanvasRenderingContext2D.prototype.clearRect = function (...args) {
      if (this.canvas?.id === 'canvas' && args[2] >= this.canvas.width * .9 &&
          args[3] >= this.canvas.height * .9) {
        hidden.length = 0;
        loginBackground = undefined;
        loginBackgroundContext = undefined;
      }
      return clearRect.apply(this, args);
    };
    CanvasRenderingContext2D.prototype.fillText = function (text, x, y, ...rest) {
      if (hideTarget.call(this, text, x, y)) return;
      if (String(text) === 'florr.io') rememberLoginBackground(this);
      return fillText.call(this, text, x, y, ...rest);
    };
    CanvasRenderingContext2D.prototype.strokeText = function (text, x, y, ...rest) {
      if (hideTarget.call(this, text, x, y)) return;
      if (String(text) === 'florr.io') rememberLoginBackground(this);
      return strokeText.call(this, text, x, y, ...rest);
    };
    const block = (event) => {
      const pt = sharedEventToCanvasPoint(event.currentTarget, event);
      if (!pt) return;
      const { x, y } = pt;
      if (!hidden.some((region) => x >= region.x && x <= region.x + region.width &&
          y >= region.y && y <= region.y + region.height)) return;
      event.preventDefault();
      event.stopImmediatePropagation();
    };
    const canvas = document.getElementById('canvas');
    if (!canvas) return;
    for (const type of [
      'pointerdown', 'pointerup', 'pointercancel', 'mousedown', 'mouseup', 'click',
      'touchstart', 'touchend',
    ]) canvas.addEventListener(type, block, { capture: true, passive: false });
    Object.defineProperty(window, '__worldSocialUiFilter', {
      value: Object.freeze({ hidden }),
      configurable: false,
    });
  }
  // installSocialUiFilter();
  if (window.__worldLocal) throw new Error('World local adapter already installed');
  const local = new URL(window.location.href);
  if (!['http:', 'https:'].includes(local.protocol)) {
    throw new Error('World local adapter requires HTTP or HTTPS');
  }
  // Apply before the frozen runtime reads its tutorial state.
  window.localStorage?.setItem('florrio_tutorial', 'complete');
  const runtime = window.Module;

  // Draw a native-styled "Super Craft" filter checkbox right after the chat
  // channel toggles (Local / Squad / Guild / Whisper), filter Super craft
  // notices live in the client chat buffer (matching Local/Squad/Guild/Whisper
  // behavior), and sync the preference with /world/accounts/chat-preferences.
  let syncSuperCraftChatEntries = () => {};
  let getSquadRequestFromChat = () => null;
  let recordSquadNoticeFallback = () => {};
  function installSuperCraftChatToggle() {
    if (typeof CanvasRenderingContext2D === 'undefined') return;
    const storagePrefix = 'world_chat_super_craft';
    const tokenPattern = /^[0-9a-f]{64}$/;
    const channelRoles = new Map([
      ['Local', 0], ['附近', 0], ['地域', 0], ['Окр.', 0], ['Lân cận', 0],
      ['Squad', 1], ['小队', 1], ['小隊', 1], ['スクワッド', 1], ['Time', 1], ['Команда', 1], ['Đội', 1],
      ['Guild', 2], ['公会', 2], ['公會', 2], ['ギルド', 2], ['Clã', 2], ['Гильдия', 2], ['Hội', 2],
      ['Whisper', 3], ['密语', 3], ['密語', 3], ['囁き', 3], ['Sussurro', 3], ['Шёпот', 3], ['Thì thầm', 3],
    ]);
    const labelByWhisper = new Map([
      ['Whisper', 'Super Craft'],
      ['密语', '超级合成'],
      ['密語', '超級合成'],
      ['囁き', 'スーパークラフト'],
      ['Sussurro', 'Combinar Supremo'],
      ['Шёпот', 'Супер крафт'],
      ['Thì thầm', 'Chế tạo Siêu Đẳng'],
    ]);
    const labelByLang = new Map([
      ['zh-cn', '超级合成'],
      ['zh-tw', '超級合成'],
      ['ja-jp', 'スーパークラフト'],
      ['pt-br', 'Combinar Supremo'],
      ['ru-ru', 'Супер крафт'],
      ['vi-vn', 'Chế tạo Siêu Đẳng'],
    ]);
    const superCraftNoticePattern =
      /(?:has been crafted|合成了|合成出了|クラフトされた|foi combinad[oa]|был[аои]?\s+скрафчен|đã được chế tạo)/i;
    const resolveLabel = (whisperText) => {
      const fromWhisper = labelByWhisper.get(whisperText);
      if (fromWhisper) return fromWhisper;
      const lang = String(document?.documentElement?.lang || '').toLowerCase();
      return labelByLang.get(lang) || 'Super Craft';
    };

    const readStorage = (key) => {
      try {
        return typeof window.localStorage?.getItem === 'function'
          ? window.localStorage.getItem(key)
          : null;
      } catch {
        return null;
      }
    };
    const writeStorage = (key, value) => {
      try {
        window.localStorage?.setItem(key, value);
      } catch {}
    };

    // Lock this tab's account token from the initial URL (?token=...) before
    // bootstrap.js strips it, or from the first cp6_player_id read, so opening
    // two accounts in separate tabs never cross-contaminates preferences.
    const initialUrlToken = local.searchParams.get('token');
    let tabToken = typeof initialUrlToken === 'string' && tokenPattern.test(initialUrlToken)
      ? initialUrlToken
      : '';
    const readToken = () => {
      if (tabToken) return tabToken;
      const value = readStorage('cp6_player_id');
      if (typeof value === 'string' && tokenPattern.test(value)) {
        tabToken = value;
        return tabToken;
      }
      return '';
    };
    const storageKeyFor = (token) => (token ? `${storagePrefix}:${token}` : storagePrefix);

    const initialToken = readToken();
    const initialStored = readStorage(storageKeyFor(initialToken));
    let superCraftEnabled = initialStored !== null
      ? initialStored !== '0'
      : readStorage(storagePrefix) !== '0';
    let syncedToken = '';
    let lastSyncAttempt = 0;
    let syncInFlight = false;
    let postInFlight = false;
    let dirtySync = false;
    let toggleVersion = 0;

    // Native f2224 checkbox transition state (progress in [0, 1]).
    let checkProgress = superCraftEnabled ? 1 : 0;
    let checkAnimInit = false;
    let lastAnimAt = 0;

    const hiddenChatEntries = new Map();
    const utf8Decoder = typeof TextDecoder !== 'undefined' ? new TextDecoder('utf-8') : null;
    const decodeUtf8 = (bytes, ptr, len) => {
      if (len === 0 || ptr <= 0 || ptr + len > bytes.length) return '';
      const slice = bytes.subarray(ptr, ptr + len);
      if (utf8Decoder) return utf8Decoder.decode(slice);
      let out = '';
      for (let i = 0; i < slice.length; ++i) out += String.fromCharCode(slice[i]);
      return out;
    };
    const readSsoString = (bytes, words, addr) => {
      if (addr <= 0 || addr + 12 > bytes.length) return '';
      const tag = bytes[addr + 11];
      if (tag & 0x80) {
        const ptr = words[addr >>> 2];
        const len = words[(addr + 4) >>> 2];
        if (len > 4096) return '';
        return decodeUtf8(bytes, ptr, len);
      }
      return decodeUtf8(bytes, addr, tag);
    };
    const isSuperCraftChatEntry = (bytes, words, entry, lineCount) => {
      // Build 52618cae f521 (opcode 78 localized notice) sets entry+19=1 and channel
      // (entry+44)=6 while leaving entry+17=0; player chat uses channels 0..3.
      if (bytes[entry + 19] !== 1 || words[(entry + 44) >>> 2] !== 6) return false;
      const linesPtr = words[(entry + 12) >>> 2];
      if (!linesPtr || lineCount === 0 || lineCount > 16 || linesPtr + lineCount * 32 > bytes.length) {
        return false;
      }
      let hasSuperGreen = false;
      let rawText = '';
      let spacedText = '';
      for (let lineIdx = 0; lineIdx < lineCount; ++lineIdx) {
        const line = linesPtr + lineIdx * 32;
        const spanCount = words[line >>> 2];
        const spansPtr = words[(line + 8) >>> 2];
        if (!spansPtr || spanCount === 0 || spanCount > 64 || spansPtr + spanCount * 56 > bytes.length) {
          continue;
        }
        if (lineIdx > 0 && spacedText && !spacedText.endsWith(' ')) {
          spacedText += ' ';
        }
        for (let spanIdx = 0; spanIdx < spanCount; ++spanIdx) {
          const span = spansPtr + spanIdx * 56;
          if (bytes[span + 52] !== 0) continue;
          const textSpan = span + 4;
          const r = bytes[textSpan + 32];
          const g = bytes[textSpan + 33];
          const b = bytes[textSpan + 34];
          const chunk = readSsoString(bytes, words, textSpan + 20);
          if (!chunk) continue;
          if (r === 0x2b && g === 0xff && b === 0xa3) {
            hasSuperGreen = true;
          } else if (chunk.trim().length > 0) {
            return false;
          }
          rawText += chunk;
          spacedText += chunk;
        }
      }
      return hasSuperGreen &&
        (superCraftNoticePattern.test(spacedText) || superCraftNoticePattern.test(rawText));
    };

    // Build 52618cae. Chat history lives at 5818040 (stride 1632, count u8 at
    // 5818032). Toggle entry.lines_size (+4) to 0 while Super Craft is off so
    // f1959/f612/f3969 collapse the row to 0px immediately, and restore it when
    // re-enabled (or right before ring-buffer eviction at slot 0 of 100).
    let lastSyncedChatCount = -1;
    let lastSyncedChatTailPtr = -1;
    let lastSyncedChatEnabled = null;
    let seenChatPtrs = new Set();
    syncSuperCraftChatEntries = (now) => {
      const bytes = runtime.HEAPU8;
      const words = runtime.HEAPU32;
      if (!bytes || !words || bytes.length < 5818040 + 1632 * 100) return;
      const count = bytes[5818032];
      if (count === 0 || count > 100) {
        hiddenChatEntries.clear();
        seenChatPtrs.clear();
        lastSyncedChatCount = count;
        lastSyncedChatTailPtr = -1;
        lastSyncedChatEnabled = superCraftEnabled;
        return;
      }
      const tailEntry = 5818040 + (count - 1) * 1632;
      const tailPtr = words[(tailEntry + 12) >>> 2];
      const chatChanged = count !== lastSyncedChatCount || tailPtr !== lastSyncedChatTailPtr;
      if (!chatChanged && superCraftEnabled === lastSyncedChatEnabled) {
        return;
      }
      lastSyncedChatCount = count;
      lastSyncedChatTailPtr = tailPtr;
      lastSyncedChatEnabled = superCraftEnabled;
      const livePtrs = new Set();
      let wokeSquadPopup = false;
      const recentStart = Math.max(0, count - 6);
      for (let i = 0; i < count; ++i) {
        const entry = 5818040 + i * 1632;
        const linesPtr = words[(entry + 12) >>> 2];
        if (!linesPtr) continue;
        livePtrs.add(linesPtr);
        const lineCountAddr = (entry + 4) >>> 2;
        const lineCount = words[lineCountAddr];
        if (chatChanged && !wokeSquadPopup && i >= recentStart && lineCount > 0 && !seenChatPtrs.has(linesPtr)) {
          const squadTexts = readSquadNoticeEntryText(bytes, words, entry, lineCount);
          if (squadTexts) {
            const parsed = parseSquadNoticeText(squadTexts.spacedText) ||
              parseSquadNoticeText(squadTexts.rawText);
            if (parsed && (parsed.kind === 'join' || parsed.kind === 'merge')) {
              canvasHooks.wakeSquadPopupHooks(Number.isFinite(now) ? now : performance.now(), 16000);
              wokeSquadPopup = true;
            }
          }
        }
        if (hiddenChatEntries.has(linesPtr)) {
          if (superCraftEnabled || (count === 100 && i === 0)) {
            words[lineCountAddr] = hiddenChatEntries.get(linesPtr);
            hiddenChatEntries.delete(linesPtr);
          }
          continue;
        }
        if (!superCraftEnabled && lineCount > 0 && !(count === 100 && i === 0) &&
            isSuperCraftChatEntry(bytes, words, entry, lineCount)) {
          hiddenChatEntries.set(linesPtr, lineCount);
          words[lineCountAddr] = 0;
        }
      }
      seenChatPtrs = livePtrs;
      for (const ptr of hiddenChatEntries.keys()) {
        if (!livePtrs.has(ptr)) hiddenChatEntries.delete(ptr);
      }
    };

    // Parse native squad invite/join-request/merge-request chat notices (all 7
    // client languages) so the native Squad Invite popup card can distinguish
    // "Join Request" and "Squad Merge" from a regular "Squad Invite".
    const squadJoinReceivedSuffixes = [
      ' requested to join your squad.',
      '申请加入你的小队。',
      '申請加入你的小隊。',
      'がスクワッドへの参加を申請しています。',
      ' pediu para entrar no seu time.',
      ' просит принять в вашу команду.',
      ' xin vào đội của bạn.',
    ];
    const squadMergeReceivedPatterns = [
      /^(.+) requested to merge squads \((\d+\+\d+)\)\.$/,
      /^(.+)申请合并小队（(\d+\+\d+)）。$/,
      /^(.+)申請合併小隊（(\d+\+\d+)）。$/,
      /^(.+)がスクワッドの統合を申請しています（(\d+\+\d+)）。$/,
      /^(.+) pediu para mesclar os times \((\d+\+\d+)\)\.$/,
      /^(.+) предлагает объединить команды \((\d+\+\d+)\)\.$/,
      /^(.+) xin gộp đội \((\d+\+\d+)\)\.$/,
    ];
    const squadInvitedByMatchers = [
      { prefix: 'Invited by: ', suffix: '' },
      { prefix: '邀请者：', suffix: '' },
      { prefix: '來自: ', suffix: ' 的小隊邀請' },
      { prefix: '招待元: ', suffix: '' },
      { prefix: 'Convidado por: ', suffix: '' },
      { prefix: 'От игрока ', suffix: '' },
      { prefix: 'Bạn được mời bởi: ', suffix: '' },
    ];
    const parseSquadNoticeText = (text) => {
      if (!text) return null;
      for (let i = 0; i < squadJoinReceivedSuffixes.length; ++i) {
        const suffix = squadJoinReceivedSuffixes[i];
        if (text.endsWith(suffix) && text.length > suffix.length) {
          return { kind: 'join', sender: text.slice(0, text.length - suffix.length), sizes: '' };
        }
      }
      for (let i = 0; i < squadMergeReceivedPatterns.length; ++i) {
        const m = squadMergeReceivedPatterns[i].exec(text);
        if (m && m[1]) return { kind: 'merge', sender: m[1], sizes: m[2] || '' };
      }
      for (let i = 0; i < squadInvitedByMatchers.length; ++i) {
        const { prefix, suffix } = squadInvitedByMatchers[i];
        if (text.startsWith(prefix) && (!suffix || text.endsWith(suffix)) &&
            text.length > prefix.length + suffix.length) {
          return {
            kind: 'invite',
            sender: text.slice(prefix.length, suffix ? text.length - suffix.length : text.length),
            sizes: '',
          };
        }
      }
      return null;
    };
    const readSquadNoticeEntryText = (bytes, words, entry, lineCount) => {
      if (bytes[entry + 19] !== 1 || words[(entry + 44) >>> 2] !== 6) return null;
      const linesPtr = words[(entry + 12) >>> 2];
      if (!linesPtr || lineCount === 0 || lineCount > 16 || linesPtr + lineCount * 32 > bytes.length) {
        return null;
      }
      let hasSquadPink = false;
      let rawText = '';
      let spacedText = '';
      for (let lineIdx = 0; lineIdx < lineCount; ++lineIdx) {
        const line = linesPtr + lineIdx * 32;
        const spanCount = words[line >>> 2];
        const spansPtr = words[(line + 8) >>> 2];
        if (!spansPtr || spanCount === 0 || spanCount > 64 || spansPtr + spanCount * 56 > bytes.length) {
          continue;
        }
        if (lineIdx > 0 && spacedText && !spacedText.endsWith(' ')) spacedText += ' ';
        for (let spanIdx = 0; spanIdx < spanCount; ++spanIdx) {
          const span = spansPtr + spanIdx * 56;
          if (bytes[span + 52] !== 0) continue;
          const textSpan = span + 4;
          const r = bytes[textSpan + 32];
          const g = bytes[textSpan + 33];
          const b = bytes[textSpan + 34];
          const chunk = readSsoString(bytes, words, textSpan + 20);
          if (!chunk) continue;
          if (r === 255 && g === 148 && b === 201) {
            hasSquadPink = true;
          } else if (chunk.trim().length > 0) {
            return null;
          }
          rawText += chunk;
          spacedText += chunk;
        }
      }
      if (!hasSquadPink) return null;
      return { rawText: rawText.trim(), spacedText: spacedText.trim() };
    };
    let squadScanCount = -1;
    let squadScanTailPtr = -1;
    const squadLatestBySender = new Map();
    let squadLatestOverall = null;
    const squadFallbackBySender = new Map();
    let squadFallbackOverall = null;
    recordSquadNoticeFallback = (text) => {
      const parsed = parseSquadNoticeText(text);
      if (!parsed || parsed.kind === 'invite') return;
      squadFallbackBySender.set(parsed.sender, parsed);
      squadFallbackOverall = parsed;
    };
    getSquadRequestFromChat = (senderName) => {
      const bytes = runtime.HEAPU8;
      const words = runtime.HEAPU32;
      if (bytes && words && bytes.length >= 5818040 + 1632 * 100) {
        const count = bytes[5818032];
        if (count > 0 && count <= 100) {
          const tailEntry = 5818040 + (count - 1) * 1632;
          const tailPtr = words[(tailEntry + 12) >>> 2];
          if (count !== squadScanCount || tailPtr !== squadScanTailPtr) {
            squadScanCount = count;
            squadScanTailPtr = tailPtr;
            squadLatestBySender.clear();
            squadLatestOverall = null;
            const first = Math.max(0, count - 24);
            for (let i = count - 1; i >= first; --i) {
              const entry = 5818040 + i * 1632;
              const lineCount = words[(entry + 4) >>> 2];
              const texts = readSquadNoticeEntryText(bytes, words, entry, lineCount);
              if (!texts) continue;
              const parsed = parseSquadNoticeText(texts.spacedText) ||
                parseSquadNoticeText(texts.rawText);
              if (!parsed) continue;
              if (!squadLatestOverall) squadLatestOverall = parsed;
              if (!squadLatestBySender.has(parsed.sender)) {
                squadLatestBySender.set(parsed.sender, parsed);
              }
            }
          }
          if (senderName) return squadLatestBySender.get(senderName) || null;
          return squadLatestOverall;
        }
      }
      if (senderName) return squadFallbackBySender.get(senderName) || null;
      return squadFallbackOverall;
    };

    async function flushPost() {
      if (postInFlight || typeof window.fetch !== 'function') return;
      const token = readToken();
      if (!token) return;
      postInFlight = true;
      try {
        while (true) {
          const version = toggleVersion;
          const desired = superCraftEnabled;
          dirtySync = false;
          const response = await window.fetch('/world/accounts/chat-preferences', {
            method: 'POST',
            headers: {
              Authorization: 'Bearer ' + token,
              'Content-Type': 'application/json',
            },
            body: JSON.stringify({ superCraft: desired }),
            cache: 'no-store',
            credentials: 'omit',
            referrerPolicy: 'no-referrer',
          });
          if (response.ok) {
            syncedToken = token;
          } else {
            dirtySync = true;
            break;
          }
          if (toggleVersion === version) break;
        }
      } catch {
        dirtySync = true;
      } finally {
        postInFlight = false;
      }
    }

    async function ensureSynced() {
      if (typeof window.fetch !== 'function') return;
      const token = readToken();
      if (!token) return;
      if (dirtySync) {
        if (!postInFlight) void flushPost();
        return;
      }
      if (token === syncedToken || syncInFlight) return;
      const now = performance.now();
      if (now - lastSyncAttempt < 2000) return;
      lastSyncAttempt = now;
      syncInFlight = true;
      const version = toggleVersion;
      try {
        const response = await window.fetch('/world/accounts/chat-preferences', {
          headers: { Authorization: 'Bearer ' + token },
          cache: 'no-store',
          credentials: 'omit',
          referrerPolicy: 'no-referrer',
        });
        if (!response.ok) return;
        const data = await response.json();
        if (typeof data?.superCraft !== 'boolean') return;
        syncedToken = token;
        if (toggleVersion === version) {
          superCraftEnabled = data.superCraft;
          if (!checkAnimInit) checkProgress = superCraftEnabled ? 1 : 0;
          writeStorage(storageKeyFor(token), superCraftEnabled ? '1' : '0');
          syncSuperCraftChatEntries();
        } else {
          dirtySync = true;
          void flushPost();
        }
      } catch {}
      finally {
        syncInFlight = false;
      }
    }

    function togglePreference() {
      superCraftEnabled = !superCraftEnabled;
      toggleVersion += 1;
      dirtySync = true;
      const token = readToken();
      writeStorage(storageKeyFor(token), superCraftEnabled ? '1' : '0');
      syncSuperCraftChatEntries();
      void flushPost();
    }

    let reentrant = false;
    let activeBoxRect = null;
    let activePillRect = null;
    let pointerX = -1;
    let pointerY = -1;
    let pointerOnCanvas = false;
    let cursorForced = false;
    let lastPointerDownAt = -1e9;
    let lastPointerDownType = '';
    let lastTouchStartAt = -1e9;
    const recentRoundRects = [];
    const offscreenLabels = new WeakMap();
    const offscreenRoundRects = new WeakMap();
    const row = {
      count: 0,
      lastRole: -1,
      firstLeft: 0,
      lastRight: 0,
      centerY: 0,
      lastPill: null,
      gap: 0,
      time: -1e9,
    };

    const parseFontSize = (font) => {
      const match = /(\d+(?:\.\d+)?)px/.exec(String(font || ''));
      const size = match ? Number(match[1]) : 14;
      return Number.isFinite(size) && size > 0 ? size : 14;
    };
    const transformPoint = (m, x, y) => ({
      x: m.a * x + m.c * y + m.e,
      y: m.b * x + m.d * y + m.f,
    });
    const getMatrix = (ctx) => (
      typeof ctx.getTransform === 'function'
        ? ctx.getTransform()
        : { a: 1, b: 0, c: 0, d: 1, e: 0, f: 0 }
    );
    const measureTextBox = (ctx, text, x, y, fontSize) => {
      const m = getMatrix(ctx);
      const scaleX = Math.max(0.01, Math.hypot(m.a, m.b));
      const scaleY = Math.max(0.01, Math.hypot(m.c, m.d));
      const metrics = typeof ctx.measureText === 'function' ? ctx.measureText(text) : null;
      const width = Number.isFinite(metrics?.width) ? metrics.width : text.length * fontSize * 0.6;
      let leftLocal = x;
      if (ctx.textAlign === 'center') leftLocal = x - width / 2;
      else if (ctx.textAlign === 'right' || ctx.textAlign === 'end') leftLocal = x - width;
      const rightLocal = leftLocal + width;
      const ascent = Number.isFinite(metrics?.actualBoundingBoxAscent) && metrics.actualBoundingBoxAscent > 0
        ? metrics.actualBoundingBoxAscent
        : fontSize * 0.75;
      const descent = Number.isFinite(metrics?.actualBoundingBoxDescent) && metrics.actualBoundingBoxDescent >= 0
        ? metrics.actualBoundingBoxDescent
        : fontSize * 0.25;
      let topLocal = y - ascent;
      let bottomLocal = y + descent;
      if (ctx.textBaseline === 'top' || ctx.textBaseline === 'hanging') {
        topLocal = y;
        bottomLocal = y + ascent + descent;
      } else if (ctx.textBaseline === 'middle') {
        const half = (ascent + descent) / 2;
        topLocal = y - half;
        bottomLocal = y + half;
      } else if (ctx.textBaseline === 'bottom') {
        topLocal = y - ascent - descent;
        bottomLocal = y;
      }
      const p0 = transformPoint(m, leftLocal, topLocal);
      const p1 = transformPoint(m, rightLocal, bottomLocal);
      const left = Math.min(p0.x, p1.x);
      const right = Math.max(p0.x, p1.x);
      const top = Math.min(p0.y, p1.y);
      const bottom = Math.max(p0.y, p1.y);
      return {
        left,
        top,
        right,
        bottom,
        width: right - left,
        height: bottom - top,
        cx: (left + right) / 2,
        cy: (top + bottom) / 2,
        scaleX,
        scaleY,
      };
    };

    const drawRoundedPath = (ctx, x, y, w, h, r) => {
      const radius = Math.max(0, Math.min(r, w / 2, h / 2));
      ctx.beginPath();
      if (typeof ctx.roundRect === 'function') {
        ctx.roundRect(x, y, w, h, radius);
      } else {
        ctx.moveTo(x + radius, y);
        ctx.lineTo(x + w - radius, y);
        ctx.quadraticCurveTo(x + w, y, x + w, y + radius);
        ctx.lineTo(x + w, y + h - radius);
        ctx.quadraticCurveTo(x + w, y + h, x + w - radius, y + h);
        ctx.lineTo(x + radius, y + h);
        ctx.quadraticCurveTo(x, y + h, x, y + h - radius);
        ctx.lineTo(x, y + radius);
        ctx.quadraticCurveTo(x, y, x + radius, y);
        ctx.closePath();
      }
    };

    const isTouchEvent = (event) => (
      event.type === 'touchstart' || event.type === 'touchend' || event.pointerType === 'touch'
    );

    const hitTest = (x, y, touch = false) => {
      const rect = touch ? (activePillRect || activeBoxRect) : activeBoxRect;
      if (!rect) return false;
      if (performance.now() - rect.time > 500) return false;
      const padX = touch ? Math.max(2, (rect.bottom - rect.top) * 0.15) : 0;
      const padY = touch ? Math.max(4, (rect.bottom - rect.top) * 0.25) : 0;
      return x >= rect.left - padX && x <= rect.right + padX &&
        y >= rect.top - padY && y <= rect.bottom + padY;
    };

    const findEnclosingPill = (textBox, scale, now, blitRect) => {
      const minH = Math.max(10, 14 * scale);
      const maxH = Math.max(36, 42 * scale);
      for (let i = recentRoundRects.length - 1; i >= 0; --i) {
        const rect = recentRoundRects[i];
        if (now - rect.time > 35) break;
        if (rect.height < minH || rect.height > maxH) continue;
        if (textBox.cx >= rect.left && textBox.cx <= rect.right &&
            textBox.cy >= rect.top && textBox.cy <= rect.bottom) {
          return rect;
        }
      }
      if (blitRect && blitRect.height >= minH && blitRect.height <= maxH &&
          blitRect.width >= textBox.width + 12 * scale &&
          textBox.cx >= blitRect.left && textBox.cx <= blitRect.right &&
          textBox.cy >= blitRect.top && textBox.cy <= blitRect.bottom) {
        return blitRect;
      }
      return null;
    };

    const drawSuperCraftPill = (ctx, pillRect, textBox, scale, now, whisperText) => {
      const labelText = resolveLabel(whisperText);
      let u;
      let pillTop;
      let pillHeight;
      let pillRadius;
      let pillLeft;
      if (pillRect) {
        pillHeight = pillRect.height;
        u = Math.max(0.25, pillHeight / 24);
        pillTop = pillRect.top;
        pillRadius = pillRect.radius > 0 ? pillRect.radius : 3 * u;
        const gap = row.gap > 0 ? row.gap : 8 * u;
        pillLeft = pillRect.right + gap;
      } else {
        u = Math.max(0.25, scale);
        pillHeight = 24 * u;
        pillTop = textBox.cy - pillHeight / 2;
        pillRadius = 3 * u;
        const gap = 8 * u;
        pillLeft = textBox.right + 6 * u + gap;
      }

      const alpha = Number.isFinite(ctx.globalAlpha) ? Math.max(0, Math.min(1, ctx.globalAlpha)) : 1;
      if (alpha <= 0.01) return;

      reentrant = true;
      sharedCanvasPath.enterReentrant();
      try {
        const target = superCraftEnabled ? 1 : 0;
        if (!checkAnimInit) {
          checkProgress = target;
          checkAnimInit = true;
        } else {
          const dt = Math.max(0, Math.min(250, now - lastAnimAt));
          const decay = Math.exp(-0.030649537425959442 * dt);
          checkProgress += (target - checkProgress) * (1 - decay);
          if (Math.abs(target - checkProgress) < 0.0005) checkProgress = target;
        }
        lastAnimAt = now;

        ctx.save();
        ctx.setTransform(1, 0, 0, 1, 0, 0);
        const fontSize = 14 * u;
        ctx.font = `700 ${fontSize}px Game, Microsoft YaHei, sans-serif`;
        const measured = typeof ctx.measureText === 'function' ? ctx.measureText(labelText) : null;
        const labelWidth = Number.isFinite(measured?.width) ? measured.width : labelText.length * fontSize * 0.58;
        const padLeft = 4 * u;
        const boxOuter = 16 * u;
        const textGap = 4.5 * u;
        const padRight = 6 * u;
        const pillWidth = padLeft + boxOuter + textGap + labelWidth + padRight;

        if (pillLeft + pillWidth > ctx.canvas.width - 2 * u) {
          const wrapGap = row.gap > 0 ? row.gap : 6 * u;
          const wrappedLeft = row.firstLeft > 0 ? row.firstLeft : Math.max(2 * u, ctx.canvas.width - pillWidth - 2 * u);
          const wrappedTop = pillTop - pillHeight - wrapGap;
          if (wrappedTop < 2 * u || wrappedLeft + pillWidth > ctx.canvas.width - 2 * u) {
            ctx.restore();
            return;
          }
          pillLeft = wrappedLeft;
          pillTop = wrappedTop;
        }

        // Native f2224 checkbox: 25x25 square with lineWidth=4 (total 29 units),
        // #666666 background, #333333 stroke, and 20*progress #dddddd center square.
        // Only the checkbox square itself is interactive (no pill hover highlight).
        const cbScale = boxOuter / 29;
        const boxCx = pillLeft + padLeft + boxOuter / 2;
        const boxCy = pillTop + pillHeight / 2;
        const halfBox = 12.5 * cbScale;
        activePillRect = {
          left: pillLeft,
          top: pillTop,
          right: pillLeft + pillWidth,
          bottom: pillTop + pillHeight,
          time: now,
        };
        activeBoxRect = {
          left: boxCx - halfBox,
          top: boxCy - halfBox,
          right: boxCx + halfBox,
          bottom: boxCy + halfBox,
          time: now,
        };

        // Keep cursor in sync with checkbox hover (WASM resets cursor on canvas).
        if (ctx.canvas.style) {
          const overBox = pointerOnCanvas &&
            pointerX >= activeBoxRect.left && pointerX <= activeBoxRect.right &&
            pointerY >= activeBoxRect.top && pointerY <= activeBoxRect.bottom;
          if (overBox) {
            ctx.canvas.style.cursor = 'pointer';
            cursorForced = true;
          } else if (cursorForced) {
            if (ctx.canvas.style.cursor === 'pointer') ctx.canvas.style.cursor = 'default';
            cursorForced = false;
          }
        }

        // Static pill background matching native Local / Squad / Guild / Whisper.
        ctx.globalAlpha = alpha;
        drawRoundedPath(ctx, pillLeft, pillTop, pillWidth, pillHeight, pillRadius);
        ctx.fillStyle = 'rgba(0, 0, 0, 0.30)';
        ctx.fill();

        // Native f2224 square checkbox with smooth center-scale transition.
        ctx.beginPath();
        if (typeof ctx.rect === 'function') {
          ctx.rect(boxCx - halfBox, boxCy - halfBox, 25 * cbScale, 25 * cbScale);
        } else {
          drawRoundedPath(ctx, boxCx - halfBox, boxCy - halfBox, 25 * cbScale, 25 * cbScale, 0);
        }
        ctx.fillStyle = '#666666';
        ctx.fill();
        ctx.lineWidth = 4 * cbScale;
        ctx.lineJoin = 'round';
        ctx.strokeStyle = '#333333';
        ctx.stroke();
        const inner = 20 * cbScale * checkProgress;
        if (inner > 0.25) {
          ctx.fillStyle = '#dddddd';
          if (typeof ctx.fillRect === 'function') {
            ctx.fillRect(boxCx - inner / 2, boxCy - inner / 2, inner, inner);
          } else {
            drawRoundedPath(ctx, boxCx - inner / 2, boxCy - inner / 2, inner, inner, 0);
            ctx.fill();
          }
        }

        // Label in Super rarity green with pure black outline (matching f401/f5306).
        const textX = pillLeft + padLeft + boxOuter + textGap;
        const textY = pillTop + pillHeight / 2 + 0.5 * u;
        ctx.textAlign = 'left';
        ctx.textBaseline = 'middle';
        ctx.lineJoin = 'round';
        ctx.miterLimit = 2;
        ctx.lineWidth = Math.max(1.5, Math.trunc(fontSize * 0.24));
        ctx.strokeStyle = '#000000';
        ctx.strokeText(labelText, textX, textY);
        ctx.fillStyle = '#2bffa3';
        ctx.fillText(labelText, textX, textY);
        ctx.restore();
      } finally {
        reentrant = false;
        sharedCanvasPath.leaveReentrant();
      }
    };

    const onChannelDrawn = (ctx, role, text, textBox, scale, blitRect = null) => {
      const canvas = ctx.canvas;
      if (!canvas || canvas.id !== 'canvas') return;
      if (textBox.cy < 0 || textBox.left > canvas.width * 0.95) return;
      const now = performance.now();
      chatBarActiveUntil = Math.max(chatBarActiveUntil, now + 600);
      canvasHooks.wakeTextHooks(now, 600);
      const pillRect = findEnclosingPill(textBox, scale, now, blitRect);
      const cy = pillRect ? (pillRect.top + pillRect.bottom) / 2 : textBox.cy;
      const left = pillRect ? pillRect.left : textBox.left;
      const right = pillRect ? pillRect.right : textBox.right;

      if (role === 0) {
        row.count = 1;
        row.lastRole = 0;
        row.firstLeft = left;
        row.lastRight = right;
        row.centerY = cy;
        row.lastPill = pillRect;
        row.gap = 0;
        row.time = now;
        return;
      }

      const aligned = row.count > 0 &&
        now - row.time <= 45 &&
        role > row.lastRole &&
        Math.abs(cy - row.centerY) <= Math.max(10, 14 * scale) &&
        left >= row.lastRight - Math.max(8, 10 * scale) &&
        left - row.lastRight <= Math.max(80, 140 * scale);
      if (!aligned) return;

      if (pillRect && row.lastPill) {
        const measuredGap = pillRect.left - row.lastPill.right;
        if (measuredGap > 0 && measuredGap < 36 * scale) row.gap = measuredGap;
      }
      row.count += 1;
      row.lastRole = role;
      row.lastRight = right;
      row.lastPill = pillRect;
      row.time = now;

      if (role === 3 && row.count >= 3) {
        void ensureSynced();
        drawSuperCraftPill(ctx, pillRect, textBox, scale, now, text);
      }
    };

    let chatBarActiveUntil = 0;
    if (typeof window !== 'undefined' && typeof window.addEventListener === 'function') {
      window.addEventListener('keydown', (event) => {
        if (event.key === 'Enter' || event.keyCode === 13) {
          chatBarActiveUntil = Math.max(chatBarActiveUntil, performance.now() + 800);
        }
      }, { capture: true, passive: true });
    }

    const fastTrim = (raw) => {
      if (typeof raw !== 'string') raw = String(raw ?? '');
      const len = raw.length;
      if (len === 0) return '';
      return (raw.charCodeAt(0) <= 32 || raw.charCodeAt(len - 1) <= 32) ? raw.trim() : raw;
    };

    canvasHooks.callbacks.superCraftFillTextMain = (ctx, text, x, y) => {
      if (reentrant) return;
      const trimmed = fastTrim(text);
      if (!trimmed) return;
      const role = channelRoles.get(trimmed);
      if (role === undefined) return;
      chatBarActiveUntil = Math.max(chatBarActiveUntil, performance.now() + 600);
      const fontSize = parseFontSize(ctx.font);
      const box = measureTextBox(ctx, trimmed, x, y, fontSize);
      const scale = box.scaleY * (fontSize / 14);
      onChannelDrawn(ctx, role, trimmed, box, scale);
    };

    canvasHooks.callbacks.superCraftFillTextOff = (ctx, text, x, y) => {
      if (reentrant) return;
      const trimmed = fastTrim(text);
      const role = trimmed ? channelRoles.get(trimmed) : undefined;
      let entries = offscreenLabels.get(ctx.canvas);
      if (role === undefined && !entries) return;
      const fontSize = parseFontSize(ctx.font);
      const box = measureTextBox(ctx, trimmed, x, y, fontSize);
      if (entries) {
        if (ctx.canvas.width <= 256 && ctx.canvas.height <= 64) {
          entries.length = 0;
        } else {
          for (let i = entries.length - 1; i >= 0; --i) {
            const prev = entries[i];
            if (prev.cx >= box.left - 2 && prev.cx <= box.right + 2 &&
                prev.cy >= box.top - 2 && prev.cy <= box.bottom + 2) {
              entries.splice(i, 1);
            }
          }
        }
      }
      if (role !== undefined) {
        if (!entries) {
          entries = [];
          offscreenLabels.set(ctx.canvas, entries);
        }
        canvasHooks.markOffscreen(ctx.canvas);
        let attachedPill = null;
        const offRects = offscreenRoundRects.get(ctx.canvas);
        if (offRects) {
          const minH = Math.max(10, 14 * box.scaleY * (fontSize / 14));
          const maxH = Math.max(36, 42 * box.scaleY * (fontSize / 14));
          for (let i = offRects.length - 1; i >= 0; --i) {
            const r = offRects[i];
            if (r.height < minH || r.height > maxH) continue;
            if (box.cx >= r.left && box.cx <= r.right && box.cy >= r.top && box.cy <= r.bottom) {
              attachedPill = r;
              break;
            }
          }
        }
        entries.push({
          role,
          text: trimmed,
          left: box.left,
          top: box.top,
          right: box.right,
          bottom: box.bottom,
          cx: box.cx,
          cy: box.cy,
          fontSize,
          scaleX: box.scaleX,
          scaleY: box.scaleY,
          pill: attachedPill,
        });
        if (entries.length > 64) entries.shift();
      } else if (entries && entries.length === 0) {
        offscreenLabels.delete(ctx.canvas);
      }
    };

    canvasHooks.callbacks.clearMain.push(() => {
      recentRoundRects.length = 0;
      row.count = 0;
    });

    canvasHooks.callbacks.clearOff.push((ctx, x, y, w, h) => {
      const full = w >= ctx.canvas.width * 0.9 && h >= ctx.canvas.height * 0.9;
      if (full) {
        offscreenLabels.delete(ctx.canvas);
        offscreenRoundRects.delete(ctx.canvas);
      } else {
        const entries = offscreenLabels.get(ctx.canvas);
        if (entries) {
          const m = getMatrix(ctx);
          const p0x = m.a * x + m.c * y + m.e;
          const p0y = m.b * x + m.d * y + m.f;
          const p1x = m.a * (x + w) + m.c * (y + h) + m.e;
          const p1y = m.b * (x + w) + m.d * (y + h) + m.f;
          const left = p0x < p1x ? p0x : p1x;
          const right = p0x > p1x ? p0x : p1x;
          const top = p0y < p1y ? p0y : p1y;
          const bottom = p0y > p1y ? p0y : p1y;
          for (let i = entries.length - 1; i >= 0; --i) {
            const item = entries[i];
            if (item.cx >= left && item.cx <= right && item.cy >= top && item.cy <= bottom) {
              entries.splice(i, 1);
            }
          }
          if (entries.length === 0) offscreenLabels.delete(ctx.canvas);
        }
      }
    });

    canvasHooks.callbacks.superCraftRoundRect = (ctx, x, y, w, h, radii, isMain) => {
      if (reentrant) return;
      if (isMain) {
        const now = performance.now();
        if (canvasHooks.isWorldActive() && now > chatBarActiveUntil && !canvasHooks.isChatActive(now)) return;
      } else if (ctx.canvas.width > 640 || ctx.canvas.height > 200) {
        return;
      }
      const m = getMatrix(ctx);
      const p0x = m.a * x + m.c * y + m.e;
      const p0y = m.b * x + m.d * y + m.f;
      const p1x = m.a * (x + w) + m.c * (y + h) + m.e;
      const p1y = m.b * (x + w) + m.d * (y + h) + m.f;
      const left = p0x < p1x ? p0x : p1x;
      const right = p0x > p1x ? p0x : p1x;
      const top = p0y < p1y ? p0y : p1y;
      const bottom = p0y > p1y ? p0y : p1y;
      const width = right - left;
      const height = bottom - top;
      if (height >= 10 && height <= 120 && width >= 20 && width <= 480) {
        const rawRadius = radii && typeof radii === 'object' && 'length' in radii ? Number(radii[0]) : Number(radii);
        const scaleY = Math.max(0.01, Math.hypot(m.c, m.d));
        const record = {
          left,
          top,
          right,
          bottom,
          width,
          height,
          radius: Number.isFinite(rawRadius) && rawRadius > 0 ? rawRadius * scaleY : 0,
          time: performance.now(),
        };
        if (isMain) {
          recentRoundRects.push(record);
          if (recentRoundRects.length > 32) recentRoundRects.shift();
        } else {
          let list = offscreenRoundRects.get(ctx.canvas);
          if (!list) {
            list = [];
            offscreenRoundRects.set(ctx.canvas, list);
          }
          list.push(record);
          if (list.length > 32) list.shift();
        }
      }
    };

    canvasHooks.callbacks.superCraftDrawImageMain = (ctx, source, argc, sx, sy, sw, sh, dx, dy, dw, dh) => {
      if (reentrant) return;
      const entries = offscreenLabels.get(source);
      if (!entries || entries.length === 0) return;

      const matchedList = [];
      for (let i = 0; i < entries.length; ++i) {
        const entry = entries[i];
        if (entry.cx < sx - 4 || entry.cx > sx + sw + 4 ||
            entry.cy < sy - 4 || entry.cy > sy + sh + 4) continue;
        matchedList.push(entry);
      }
      if (matchedList.length === 0) return;
      if (matchedList.length === 1 && argc >= 9) {
        const entry = matchedList[0];
        const ew = Math.max(1, entry.right - entry.left);
        const eh = Math.max(1, entry.bottom - entry.top);
        if (sw > ew * 4 + 48 || sh > eh * 4 + 48) return;
      }

      const m = getMatrix(ctx);
      const rx = dw / sw;
      const ry = dh / sh;
      const blitP0 = transformPoint(m, dx, dy);
      const blitP1 = transformPoint(m, dx + dw, dy + dh);
      const bLeft = Math.min(blitP0.x, blitP1.x);
      const bRight = Math.max(blitP0.x, blitP1.x);
      const bTop = Math.min(blitP0.y, blitP1.y);
      const bBottom = Math.max(blitP0.y, blitP1.y);
      const blitRect = matchedList.length === 1 ? {
        left: bLeft,
        top: bTop,
        right: bRight,
        bottom: bBottom,
        width: bRight - bLeft,
        height: bBottom - bTop,
        radius: 0,
      } : null;

      for (let i = 0; i < matchedList.length; ++i) {
        const matched = matchedList[i];
        const textP0 = transformPoint(m, dx + (matched.left - sx) * rx, dy + (matched.top - sy) * ry);
        const textP1 = transformPoint(m, dx + (matched.right - sx) * rx, dy + (matched.bottom - sy) * ry);
        const tLeft = Math.min(textP0.x, textP1.x);
        const tRight = Math.max(textP0.x, textP1.x);
        const tTop = Math.min(textP0.y, textP1.y);
        const tBottom = Math.max(textP0.y, textP1.y);
        const textBox = {
          left: tLeft,
          top: tTop,
          right: tRight,
          bottom: tBottom,
          width: tRight - tLeft,
          height: tBottom - tTop,
          cx: (tLeft + tRight) / 2,
          cy: (tTop + tBottom) / 2,
        };
        let mappedPill = blitRect;
        if (matched.pill) {
          const p0 = transformPoint(m, dx + (matched.pill.left - sx) * rx, dy + (matched.pill.top - sy) * ry);
          const p1 = transformPoint(m, dx + (matched.pill.right - sx) * rx, dy + (matched.pill.bottom - sy) * ry);
          const pLeft = Math.min(p0.x, p1.x);
          const pRight = Math.max(p0.x, p1.x);
          const pTop = Math.min(p0.y, p1.y);
          const pBottom = Math.max(p0.y, p1.y);
          mappedPill = {
            left: pLeft,
            top: pTop,
            right: pRight,
            bottom: pBottom,
            width: pRight - pLeft,
            height: pBottom - pTop,
            radius: matched.pill.radius * Math.hypot(m.c, m.d) * ry,
          };
        }
        const scale = Math.max(0.01, Math.hypot(m.c, m.d) * ry * matched.scaleY * (matched.fontSize / 14));
        onChannelDrawn(ctx, matched.role, matched.text, textBox, scale, mappedPill);
      }
    };

    const eventToCanvasPoint = (event) => (
      sharedEventToCanvasPoint(document.getElementById('canvas'), event)
    );

    const handleMove = (event) => {
      if (!activePillRect && !cursorForced) return;
      const pt = eventToCanvasPoint(event);
      if (!pt) {
        pointerOnCanvas = false;
        return;
      }
      pointerOnCanvas = true;
      pointerX = pt.x;
      pointerY = pt.y;
      const over = hitTest(pt.x, pt.y);
      if (over) {
        if (pt.canvas.style) pt.canvas.style.cursor = 'pointer';
        cursorForced = true;
      } else if (cursorForced) {
        if (pt.canvas.style && pt.canvas.style.cursor === 'pointer') pt.canvas.style.cursor = '';
        cursorForced = false;
      }
    };

    const handlePress = (event) => {
      if (!activePillRect) return;
      const pt = eventToCanvasPoint(event);
      if (!pt) return;
      const now = performance.now();
      const touch = isTouchEvent(event);
      const recentTouch = now - lastTouchStartAt <= 500 ||
        (lastPointerDownType === 'touch' && now - lastPointerDownAt <= 500);
      const useTouchHitbox = touch ||
        (recentTouch && (event.type === 'mousedown' || event.type === 'mouseup' || event.type === 'click'));
      if (!hitTest(pt.x, pt.y, useTouchHitbox)) return;

      const isPrimary = event.type === 'touchstart' || event.button === undefined || event.button === 0;
      if (isPrimary) {
        if (event.type === 'pointerdown') {
          const duplicateTouch = touch && now - lastTouchStartAt <= 80;
          lastPointerDownAt = now;
          lastPointerDownType = event.pointerType || 'mouse';
          if (!duplicateTouch) togglePreference();
        } else if (event.type === 'touchstart') {
          const duplicatePointer = lastPointerDownType === 'touch' && now - lastPointerDownAt <= 80;
          lastTouchStartAt = now;
          if (!duplicatePointer) togglePreference();
        } else if (event.type === 'mousedown' &&
            now - lastPointerDownAt > 500 && now - lastTouchStartAt > 500) {
          lastPointerDownAt = now;
          lastPointerDownType = 'mouse';
          togglePreference();
        }
      }
      if (typeof event.preventDefault === 'function') event.preventDefault();
      if (typeof event.stopImmediatePropagation === 'function') event.stopImmediatePropagation();
    };

    if (typeof window.addEventListener === 'function') {
      window.addEventListener('pointermove', handleMove, { capture: true, passive: true });
      window.addEventListener('mousemove', handleMove, { capture: true, passive: true });
      window.addEventListener('blur', () => { pointerOnCanvas = false; }, { passive: true });
      for (const type of [
        'pointerdown', 'pointerup', 'pointercancel',
        'mousedown', 'mouseup', 'click',
        'touchstart', 'touchend',
      ]) {
        window.addEventListener(type, handlePress, { capture: true, passive: false });
      }
    }

    void ensureSynced();
    Object.defineProperty(window, '__worldSuperCraftChatToggle', {
      value: Object.freeze({
        isEnabled: () => superCraftEnabled,
        getBoxRect: () => (activeBoxRect ? { ...activeBoxRect } : null),
        getRect: () => (activePillRect ? { ...activePillRect } : null),
      }),
      configurable: false,
    });
  }
  installSuperCraftChatToggle();

  // Guild UI enhancer:
  // 1. Replaces native UI/Guild/Leader text on Officer rows with localized "(Officer)"
  //    across all 7 client languages while preserving exact native layout/outline/scroll.
  // 2. Replaces native UI/Guild/Members count with the real total out of 200 and draws
  //    native-styled "◀ 1/2 ▶" pagination controls when totalMembers > 100.
  function installGuildUiEnhancer() {
    if (typeof CanvasRenderingContext2D === 'undefined') return;
    const tokenPattern = /^[0-9a-f]{64}$/;
    const initialUrlToken = local.searchParams.get('token');
    let tabToken = typeof initialUrlToken === 'string' && tokenPattern.test(initialUrlToken)
      ? initialUrlToken
      : '';
    const readToken = () => {
      if (tabToken) return tabToken;
      try {
        const value = window.localStorage?.getItem('cp6_player_id');
        if (typeof value === 'string' && tokenPattern.test(value)) {
          tabToken = value;
          return tabToken;
        }
      } catch {}
      return '';
    };

    const leaderToOfficer = new Map([
      ['(Leader)', { officer: '(Officer)', lang: 'en_US' }],
      ['（会长）', { officer: '（官员）', lang: 'zh_CN' }],
      ['(公會會長)', { officer: '(公會官員)', lang: 'zh_TW' }],
      ['（リーダー）', { officer: '（オフィサー）', lang: 'ja_JP' }],
      ['(Líder)', { officer: '(Oficial)', lang: 'pt_BR' }],
      ['(Лидер)', { officer: '(Офицер)', lang: 'ru_RU' }],
      ['(Thủ Lĩnh)', { officer: '(Sĩ Quan)', lang: 'vi_VN' }],
    ]);
    const officerButtonLabelByLang = new Map([
      ['en_US', 'Officer'],
      ['zh_CN', '官员'],
      ['zh_TW', '官員'],
      ['ja_JP', '役員'],
      ['pt_BR', 'Oficial'],
      ['ru_RU', 'Офицер'],
      ['vi_VN', 'Sĩ Quan'],
    ]);
    let activeGuildLang = 'en_US';
    const leaderLabels = [...leaderToOfficer.keys()];
    const memberHeaderPatterns = [
      { lang: 'en_US', re: /^Members? \(\d+\)$/, format: (n, max) => `Members (${n}/${max})` },
      { lang: 'zh_CN', re: /^共有\d+个成员$/, format: (n, max) => `共有${n}/${max}个成员` },
      { lang: 'zh_TW', re: /^成員數量 \(\d+\)$/, format: (n, max) => `成員數量 (${n}/${max})` },
      { lang: 'ja_JP', re: /^メンバー（\d+）$/, format: (n, max) => `メンバー（${n}/${max}）` },
      { lang: 'pt_BR', re: /^Membros \(\d+\)$/, format: (n, max) => `Membros (${n}/${max})` },
      { lang: 'ru_RU', re: /^Участник(?:и)? \(\d+\)$/, format: (n, max) => `Участники (${n}/${max})` },
      { lang: 'vi_VN', re: /^Thành viên \(\d+\)$/, format: (n, max) => `Thành viên (${n}/${max})` },
    ];

    const leaveButtonLabels = new Set([
      'Leave',
      '离开',
      '退出',
      '脱退',
      'Sair',
      'Покинуть',
      'Rời',
    ]);
    const guildSlashCommandRe =
      /^\/(officer|officers|promote|demote|gkick|guild-page|guild-leave|gleave|guild-merge|gmerge|guild-merge-accept|gmerge-accept|guild-merge-decline|gmerge-decline|guild-merge-cancel|gmerge-cancel|guild-unmerge|gunmerge|guild-squad|gsquad)(?:\s|$)/i;

    const matchMembersHeader = (text) => {
      for (let i = 0; i < memberHeaderPatterns.length; ++i) {
        if (memberHeaderPatterns[i].re.test(text)) return memberHeaderPatterns[i];
      }
      return null;
    };

    const matchLeaderSuffix = (text) => {
      for (let i = 0; i < leaderLabels.length; ++i) {
        const label = leaderLabels[i];
        if (text.endsWith(label)) {
          const info = leaderToOfficer.get(label);
          return {
            prefix: text.slice(0, text.length - label.length).trim(),
            leaderLabel: label,
            officerLabel: info.officer,
            lang: info.lang,
          };
        }
      }
      return null;
    };

    let guildState = {
      inGuild: false,
      name: '',
      tag: '',
      leaderName: '',
      parentGuildName: '',
      parentGuildTag: '',
      totalMembers: 0,
      ownMembers: 0,
      maxMembers: 200,
      page: 0,
      pageCount: 1,
      pageSize: 100,
      officerCount: 0,
      maxOfficers: 10,
      isLeader: false,
      isOfficer: false,
      subGuildNames: [],
      leaderNames: [],
      officerNames: [],
      memberNames: [],
      memberRawNames: [],
    };
    let leaderNameSet = new Set();
    let officerNameSet = new Set();
    let memberNameMap = new Map();
    let knownRowNameSet = new Set();
    let leaderNameLower = '';
    let guildStateLoaded = false;
    let lastFetchAt = 0;
    let fetchInFlight = false;
    let pagePostInFlight = false;
    let pendingGuildPage = null;
    let officerPostInFlight = false;
    let guildMutationSeq = 0;
    let lastGuildHeaderSeenAt = -Infinity;

    const applyGuildState = (data) => {
      if (!data || typeof data !== 'object') return;
      guildStateLoaded = true;
      const memberNames = Array.isArray(data.memberNames) ? data.memberNames.map(String) : [];
      const memberRawNames = Array.isArray(data.memberRawNames) ? data.memberRawNames.map(String) : [];
      const leaderNames = Array.isArray(data.leaderNames) && data.leaderNames.length > 0
        ? data.leaderNames.map(String)
        : (data.leaderName ? [String(data.leaderName)] : []);
      const totalMembers = Number(data.totalMembers) || 0;
      const ownMembers = data.ownMembers !== undefined ? (Number(data.ownMembers) || 0) : totalMembers;
      guildState = {
        inGuild: Boolean(data.inGuild),
        name: String(data.name || ''),
        tag: String(data.tag || ''),
        leaderName: String(data.leaderName || ''),
        parentGuildName: String(data.parentGuildName || ''),
        parentGuildTag: String(data.parentGuildTag || ''),
        totalMembers,
        ownMembers,
        maxMembers: Number(data.maxMembers) || 200,
        page: Number(data.page) || 0,
        pageCount: Math.max(1, Number(data.pageCount) || 1),
        pageSize: Number(data.pageSize) || 100,
        officerCount: Number(data.officerCount) || 0,
        maxOfficers: Number(data.maxOfficers) || 10,
        isLeader: Boolean(data.isLeader),
        isOfficer: Boolean(data.isOfficer),
        subGuildNames: Array.isArray(data.subGuildNames) ? data.subGuildNames.map(String) : [],
        leaderNames,
        officerNames: Array.isArray(data.officerNames) ? data.officerNames.map(String) : [],
        memberNames,
        memberRawNames,
      };
      leaderNameSet = new Set(guildState.leaderNames.map((n) => n.toLowerCase()));
      officerNameSet = new Set(guildState.officerNames.map((n) => n.toLowerCase()));
      memberNameMap = new Map();
      for (let i = 0; i < guildState.memberNames.length; ++i) {
        const shown = guildState.memberNames[i];
        const raw = guildState.memberRawNames[i] || shown;
        if (shown) memberNameMap.set(shown.toLowerCase(), raw);
      }
      knownRowNameSet = new Set(memberNameMap.keys());
      for (const n of leaderNameSet) if (n) knownRowNameSet.add(n);
      for (const n of officerNameSet) if (n) knownRowNameSet.add(n);
      leaderNameLower = guildState.leaderName.toLowerCase();
      window.__worldGuildOfficerCanLeave = Boolean(
        guildState.inGuild && (
          (guildState.isOfficer && !guildState.isLeader) ||
          (guildState.isLeader && guildState.ownMembers <= 1)
        ),
      );
    };

    async function refreshGuildState(force = false) {
      if (fetchInFlight || pagePostInFlight || pendingGuildPage !== null || officerPostInFlight ||
          typeof window.fetch !== 'function') return;
      const now = performance.now();
      if (!force && now - lastFetchAt < 1500) return;
      const token = readToken();
      if (!token) {
        window.__worldGuildOfficerCanLeave = false;
        return;
      }
      const seq = guildMutationSeq;
      lastFetchAt = now;
      fetchInFlight = true;
      try {
        const resp = await window.fetch('/world/accounts/guild-ui', {
          headers: { Authorization: 'Bearer ' + token },
          cache: 'no-store',
          credentials: 'omit',
          referrerPolicy: 'no-referrer',
        });
        if (resp.ok) {
          const data = await resp.json();
          if (seq === guildMutationSeq && !pagePostInFlight && pendingGuildPage === null && !officerPostInFlight) {
            applyGuildState(data);
          }
        }
      } catch {}
      finally {
        fetchInFlight = false;
      }
    }
    let lastLeavePredicateAt = -Infinity;
    window.__worldGuildOfficerCanLeave = false;
    window.__worldRefreshGuildState = (force = false) => {
      const now = performance.now();
      const justWoke = now - lastLeavePredicateAt > 500;
      lastLeavePredicateAt = now;
      const panelVisible = now - lastGuildHeaderSeenAt <= 500;
      if (force || !guildStateLoaded || justWoke || panelVisible) {
        void refreshGuildState(Boolean(force || justWoke));
      }
    };

    async function requestGuildPage(targetPage, fromQueue = false) {
      if (typeof window.fetch !== 'function') return;
      const token = readToken();
      if (!token) return;
      const clamped = Math.max(0, Math.min(guildState.pageCount - 1, targetPage));
      if (!fromQueue && clamped === guildState.page && pendingGuildPage === null) return;
      ++guildMutationSeq;
      lastFetchAt = performance.now();
      if (pagePostInFlight) {
        pendingGuildPage = clamped;
        guildState = { ...guildState, page: clamped };
        return;
      }
      pagePostInFlight = true;
      const seq = guildMutationSeq;
      const prevPage = guildState.page;
      guildState = { ...guildState, page: clamped };
      try {
        const resp = await window.fetch('/world/accounts/guild-ui', {
          method: 'POST',
          headers: {
            Authorization: 'Bearer ' + token,
            'Content-Type': 'application/json',
          },
          body: JSON.stringify({ page: clamped }),
          cache: 'no-store',
          credentials: 'omit',
          referrerPolicy: 'no-referrer',
        });
        if (resp.ok) {
          const data = await resp.json();
          if (pendingGuildPage !== null) {
            applyGuildState({ ...data, page: pendingGuildPage });
          } else if (seq === guildMutationSeq) {
            applyGuildState(data);
          }
        } else if (seq === guildMutationSeq && pendingGuildPage === null) {
          guildState = { ...guildState, page: prevPage };
        }
      } catch {
        if (seq === guildMutationSeq && pendingGuildPage === null) {
          guildState = { ...guildState, page: prevPage };
        }
      } finally {
        pagePostInFlight = false;
        lastFetchAt = performance.now();
        if (pendingGuildPage !== null) {
          const nextPage = pendingGuildPage;
          pendingGuildPage = null;
          if (nextPage !== clamped) {
            void requestGuildPage(nextPage, true);
          }
        }
      }
    }

    async function requestSetOfficer(targetName, promote, displayName = targetName) {
      if (officerPostInFlight || typeof window.fetch !== 'function' || !targetName) return;
      const token = readToken();
      if (!token) return;
      ++guildMutationSeq;
      lastFetchAt = performance.now();
      officerPostInFlight = true;
      const seq = guildMutationSeq;
      const shown = displayName || targetName;
      const lower = shown.toLowerCase();
      const prevOfficers = [...guildState.officerNames];
      const prevCount = guildState.officerCount;
      const already = officerNameSet.has(lower);
      const nextOfficers = promote
        ? (already ? prevOfficers : [...prevOfficers, shown])
        : prevOfficers.filter((n) => n.toLowerCase() !== lower);
      const nextCount = promote
        ? (already ? prevCount : prevCount + 1)
        : (already ? Math.max(0, prevCount - 1) : prevCount);
      applyGuildState({
        ...guildState,
        officerNames: nextOfficers,
        officerCount: nextCount,
      });
      try {
        const resp = await window.fetch('/world/accounts/guild-ui', {
          method: 'POST',
          headers: {
            Authorization: 'Bearer ' + token,
            'Content-Type': 'application/json',
          },
          body: JSON.stringify({ action: 'set-officer', name: targetName, officer: Boolean(promote) }),
          cache: 'no-store',
          credentials: 'omit',
          referrerPolicy: 'no-referrer',
        });
        if (resp.ok) {
          const data = await resp.json();
          if (seq === guildMutationSeq && !pagePostInFlight && pendingGuildPage === null) {
            applyGuildState(data);
          }
        } else if (seq === guildMutationSeq) {
          applyGuildState({
            ...guildState,
            officerNames: prevOfficers,
            officerCount: prevCount,
          });
        }
      } catch {
        if (seq === guildMutationSeq) {
          applyGuildState({
            ...guildState,
            officerNames: prevOfficers,
            officerCount: prevCount,
          });
        }
      } finally {
        officerPostInFlight = false;
        lastFetchAt = performance.now();
      }
    }

    async function requestGuildCommand(command) {
      if (typeof window.fetch !== 'function' || !command) return;
      const token = readToken();
      if (!token) return;
      ++guildMutationSeq;
      const seq = guildMutationSeq;
      lastFetchAt = performance.now();
      try {
        const resp = await window.fetch('/world/accounts/guild-ui', {
          method: 'POST',
          headers: {
            Authorization: 'Bearer ' + token,
            'Content-Type': 'application/json',
          },
          body: JSON.stringify({ action: 'command', command }),
          cache: 'no-store',
          credentials: 'omit',
          referrerPolicy: 'no-referrer',
        });
        if (resp.ok) {
          const data = await resp.json();
          if (seq === guildMutationSeq && !pagePostInFlight && pendingGuildPage === null) {
            applyGuildState(data);
          }
        }
      } catch {}
    }

    let reentrant = false;
    let pointerX = -1;
    let pointerY = -1;
    let pointerOnCanvas = false;
    let cursorForced = false;
    let prevBtnRect = null;
    let nextBtnRect = null;
    let officerBtnRects = [];
    let lastGuildHeader = null;
    let lastScrollBox = null;
    let lastScrollClip = null;
    let lastLeaderColOffset = null;
    let lastKickBtn = null;
    let lastKickStroke = null;
    let lastKickFont = null;
    const kickButtonLabels = new Set([
      'Kick', '踢出', '踢', '踢除', '追放', '추방', 'Expulsar', 'Exclure', 'Выгнать', 'Rauswerfen',
    ]);
    let lastFooterHeader = null;
    let lastPointerDownAt = -1e9;
    let lastPressAt = -1e9;
    const recentRowNames = [];
    const frameMemberRows = [];
    const offscreenTexts = new WeakMap();
    const offscreenRowNames = new WeakMap();

    const parseRgb = (color) => {
      const s = String(color || '').trim().toLowerCase();
      if (s.startsWith('#')) {
        let hex = s.slice(1);
        if (hex.length === 3) hex = hex[0] + hex[0] + hex[1] + hex[1] + hex[2] + hex[2];
        if (hex.length >= 6) {
          return [
            parseInt(hex.slice(0, 2), 16),
            parseInt(hex.slice(2, 4), 16),
            parseInt(hex.slice(4, 6), 16),
          ];
        }
      }
      const m = /^rgba?\(\s*([0-9.]+)\s*,\s*([0-9.]+)\s*,\s*([0-9.]+)/.exec(s);
      if (m) return [Number(m[1]), Number(m[2]), Number(m[3])];
      return null;
    };
    const isGuildScrollboxColor = (color) => {
      const rgb = parseRgb(color);
      if (!rgb) return false;
      const [r, g, b] = rgb;
      return r <= 48 && g >= 140 && g <= 195 && b >= 140 && b <= 195 && Math.abs(g - b) <= 18;
    };
    const classifyKickButtonColor = (color) => {
      const rgb = parseRgb(color);
      if (!rgb) return null;
      const [r, g, b] = rgb;
      if (r >= 130 && r <= 230 && r > g * 1.4 && r > b * 1.4 && Math.abs(g - b) <= 22) return 'red';
      if (r >= 80 && r <= 150 && Math.abs(r - g) <= 8 && Math.abs(g - b) <= 8) return 'gray';
      return null;
    };

    const parseFontSize = (font) => {
      const m = /(\d+(?:\.\d+)?)px/.exec(String(font || ''));
      const sz = m ? Number(m[1]) : 14;
      return Number.isFinite(sz) && sz > 0 ? sz : 14;
    };
    const getMatrix = (ctx) => (
      typeof ctx.getTransform === 'function'
        ? ctx.getTransform()
        : { a: 1, b: 0, c: 0, d: 1, e: 0, f: 0 }
    );
    const transformPt = (m, x, y) => ({
      x: m.a * x + m.c * y + m.e,
      y: m.b * x + m.d * y + m.f,
    });
    const measureBox = (ctx, text, x, y, fontSize) => {
      const m = getMatrix(ctx);
      const scaleX = Math.max(0.01, Math.hypot(m.a, m.b));
      const scaleY = Math.max(0.01, Math.hypot(m.c, m.d));
      const metrics = typeof ctx.measureText === 'function' ? ctx.measureText(text) : null;
      const width = Number.isFinite(metrics?.width) ? metrics.width : text.length * fontSize * 0.6;
      let leftLocal = x;
      if (ctx.textAlign === 'center') leftLocal = x - width / 2;
      else if (ctx.textAlign === 'right' || ctx.textAlign === 'end') leftLocal = x - width;
      const rightLocal = leftLocal + width;
      const ascent = Number.isFinite(metrics?.actualBoundingBoxAscent) && metrics.actualBoundingBoxAscent > 0
        ? metrics.actualBoundingBoxAscent
        : fontSize * 0.75;
      const descent = Number.isFinite(metrics?.actualBoundingBoxDescent) && metrics.actualBoundingBoxDescent >= 0
        ? metrics.actualBoundingBoxDescent
        : fontSize * 0.25;
      let topLocal = y - ascent;
      let bottomLocal = y + descent;
      if (ctx.textBaseline === 'top' || ctx.textBaseline === 'hanging') {
        topLocal = y;
        bottomLocal = y + ascent + descent;
      } else if (ctx.textBaseline === 'middle') {
        const half = (ascent + descent) / 2;
        topLocal = y - half;
        bottomLocal = y + half;
      } else if (ctx.textBaseline === 'bottom') {
        topLocal = y - ascent - descent;
        bottomLocal = y;
      }
      const p0 = transformPt(m, leftLocal, topLocal);
      const p1 = transformPt(m, rightLocal, bottomLocal);
      const left = Math.min(p0.x, p1.x);
      const right = Math.max(p0.x, p1.x);
      const top = Math.min(p0.y, p1.y);
      const bottom = Math.max(p0.y, p1.y);
      return {
        left, top, right, bottom,
        width: right - left,
        height: bottom - top,
        cx: (left + right) / 2,
        cy: (top + bottom) / 2,
        scaleX, scaleY,
      };
    };

    const drawRoundedPath = (ctx, x, y, w, h, r) => {
      const radius = Math.max(0, Math.min(r, w / 2, h / 2));
      ctx.beginPath();
      if (typeof ctx.roundRect === 'function') {
        ctx.roundRect(x, y, w, h, radius);
      } else {
        ctx.moveTo(x + radius, y);
        ctx.lineTo(x + w - radius, y);
        ctx.quadraticCurveTo(x + w, y, x + w, y + radius);
        ctx.lineTo(x + w, y + h - radius);
        ctx.quadraticCurveTo(x + w, y + h, x + w - radius, y + h);
        ctx.lineTo(x + radius, y + h);
        ctx.quadraticCurveTo(x, y + h, x, y + h - radius);
        ctx.lineTo(x, y + radius);
        ctx.quadraticCurveTo(x, y, x + radius, y);
        ctx.closePath();
      }
    };

    const recordRowName = (list, text, cy, right, now) => {
      const lower = text.toLowerCase();
      const isLeader = leaderNameSet.has(lower);
      const isOfficer = !isLeader && officerNameSet.has(lower);
      const isManageable = memberNameMap.has(lower) && lower !== leaderNameLower;
      if (!isLeader && !isOfficer && !isManageable) return;
      list.push({ isOfficer, isLeader, isManageable, cy, right, time: now });
      if (list.length > 96) list.shift();
    };

    const recordMainMemberRow = (text, box, now) => {
      if (!guildState.inGuild || !lastGuildHeader || now - lastGuildHeader.time > 80) return;
      const lower = text.toLowerCase();
      if (!knownRowNameSet.has(lower)) return;
      if (box.cy <= lastGuildHeader.cy + 4) return;
      if (box.left >= lastGuildHeader.cx - 8) return;
      if (lastScrollBox && now - lastScrollBox.time <= 80) {
        if (box.left < lastScrollBox.left - 4 || box.left > lastScrollBox.left + lastScrollBox.width * 0.55) return;
        if (box.bottom < lastScrollBox.top - 4 || box.top > lastScrollBox.bottom + 4) return;
      }
      const isLeader = leaderNameSet.has(lower);
      const isOfficer = !isLeader && officerNameSet.has(lower);
      const canonical = memberNameMap.get(lower);
      const isManageable = Boolean(canonical) && lower !== leaderNameLower;
      recentRowNames.push({ isOfficer, isLeader, isManageable, cy: box.cy, right: box.right, time: now });
      if (recentRowNames.length > 96) recentRowNames.shift();
      if (!canonical) return;
      for (let i = frameMemberRows.length - 1; i >= 0; --i) {
        if (frameMemberRows[i].lower === lower && Math.abs(frameMemberRows[i].cy - box.cy) < 10) {
          frameMemberRows[i].cy = box.cy;
          frameMemberRows[i].time = now;
          return;
        }
      }
      frameMemberRows.push({
        name: canonical,
        displayName: text,
        lower,
        cy: box.cy,
        height: box.height,
        isLeader: lower === leaderNameLower,
        isOfficer,
        time: now,
      });
    };

    const findRowEntry = (list, cy, fontSize, now) => {
      const tol = Math.max(12, fontSize * 1.35);
      let best = null;
      let bestDist = Infinity;
      for (let i = list.length - 1; i >= 0; --i) {
        const entry = list[i];
        if (now - entry.time > 60) break;
        const dist = Math.abs(entry.cy - cy);
        if (dist <= tol && dist < bestDist) {
          best = entry;
          bestDist = dist;
        }
      }
      return best;
    };

    const isRowActualLeader = (list, cy, fontSize, now) => {
      if (!guildState.inGuild) return true;
      if (leaderNameSet.size === 0) return true;
      const best = findRowEntry(list, cy, fontSize, now);
      return Boolean(best && best.isLeader);
    };

    const isRowOfficer = (list, cy, fontSize, now) => {
      if (!guildState.inGuild || officerNameSet.size === 0) return false;
      const best = findRowEntry(list, cy, fontSize, now);
      return Boolean(best && best.isOfficer && !best.isLeader);
    };

    const isRowManageable = (list, cy, fontSize, now) => {
      if (!guildState.inGuild || !guildState.isLeader) return false;
      const best = findRowEntry(list, cy, fontSize, now);
      return Boolean(best && best.isManageable);
    };

    const drawOfficerToggleButtons = (ctx, leaveBox, now) => {
      officerBtnRects = [];
      if (!guildState.inGuild || !guildState.isLeader || !lastGuildHeader || frameMemberRows.length === 0) {
        return false;
      }
      const alpha = Number.isFinite(ctx.globalAlpha) ? Math.max(0, Math.min(1, ctx.globalAlpha)) : 1;
      if (alpha <= 0.05) return false;

      const u = Math.max(0.45, lastGuildHeader.fontSize / 16);
      const scrollValid = lastScrollBox && now - lastScrollBox.time <= 80 &&
        lastScrollBox.top >= lastGuildHeader.cy && lastScrollBox.bottom <= leaveBox.top + 8 * u;
      const clipValid = scrollValid && lastScrollClip && now - lastScrollClip.time <= 80 &&
        lastScrollClip.top >= lastScrollBox.top - 4 && lastScrollClip.bottom <= lastScrollBox.bottom + 4;
      const clipLeft = clipValid ? lastScrollClip.left : (scrollValid ? lastScrollBox.left : 0);
      const clipTop = clipValid ? lastScrollClip.top : (scrollValid ? lastScrollBox.top : lastGuildHeader.cy + 11 * u);
      const clipRight = clipValid ? lastScrollClip.right : (scrollValid ? lastScrollBox.right : ctx.canvas.width);
      const clipBottom = clipValid ? lastScrollClip.bottom : (scrollValid ? lastScrollBox.bottom : leaveBox.top - 10 * u);
      if (clipBottom <= clipTop + 10) return false;

      const colCx = lastLeaderColOffset !== null
        ? lastGuildHeader.cx + lastLeaderColOffset
        : scrollValid
          ? lastScrollBox.left + lastScrollBox.width * 0.672
          : lastGuildHeader.cx + 60 * u;
      const kickValid = lastKickBtn && now - lastKickBtn.time <= 80;
      const kickFontValid = lastKickFont && now - lastKickFont.time <= 80;
      const label = officerButtonLabelByLang.get(activeGuildLang) || 'Officer';
      const labelSize = kickFontValid
        ? Math.max(10, Math.round(lastKickFont.size))
        : Math.max(10, Math.round(13.5 * u));
      // Native florr.io buttons draw fill(), clip() to the rounded rect, then stroke() inward
      // with lineWidth = 2 * visibleBorder so outer dimensions equal (btnW x btnH) exactly.
      const borderW = kickValid && lastKickBtn.lineWidth > 0
        ? lastKickBtn.lineWidth
        : Math.max(4, 6.5 * u);
      let minRowStep = Infinity;
      let prevCy = NaN;
      for (let i = 0; i < frameMemberRows.length; ++i) {
        const cy = frameMemberRows[i].cy;
        if (Number.isFinite(prevCy)) {
          const dy = Math.abs(cy - prevCy);
          if (dy > 8 * u && dy < minRowStep) minRowStep = dy;
        }
        prevCy = cy;
      }
      const maxRowBtnH = Number.isFinite(minRowStep)
        ? Math.max(14, minRowStep - 4 * u)
        : Math.round(26 * u);
      const rawBtnH = kickValid
        ? Math.max(16, lastKickBtn.height)
        : Math.max(18, Math.round(21 * u));
      const btnH = Math.min(rawBtnH, maxRowBtnH);
      const btnR = kickValid && lastKickBtn.radius > 0
        ? Math.min(lastKickBtn.radius, btnH * 0.5)
        : Math.max(4, 5.5 * u);
      const rects = [];
      let anyHovered = false;

      reentrant = true;
      sharedCanvasPath.enterReentrant();
      try {
        ctx.save();
        ctx.setTransform(1, 0, 0, 1, 0, 0);
        ctx.globalAlpha = alpha;
        ctx.beginPath();
        ctx.rect(clipLeft, clipTop, clipRight - clipLeft, clipBottom - clipTop);
        ctx.clip();

        ctx.font = `700 ${labelSize}px Game, Ubuntu, Microsoft YaHei, sans-serif`;
        const textW = ctx.measureText(label).width;
        const minKickW = kickValid ? lastKickBtn.width : Math.round(56 * u);
        const btnW = Math.max(minKickW, Math.ceil(textW + borderW + 12 * u));
        const textStrokeW = kickFontValid && lastKickFont.lineWidth > 0
          ? lastKickFont.lineWidth
          : Math.max(1.8, labelSize * 0.22);

        for (let i = 0; i < frameMemberRows.length; ++i) {
          const row = frameMemberRows[i];
          if (row.isLeader || now - row.time > 80) continue;
          const left = colCx - btnW / 2;
          const top = row.cy - btnH / 2;
          const right = left + btnW;
          const bottom = top + btnH;
          if (bottom <= clipTop || top >= clipBottom) continue;

          const hitLeft = left;
          const hitRight = right;
          const hitTop = Math.max(top, clipTop);
          const hitBottom = Math.min(bottom, clipBottom);
          const canToggle = row.isOfficer || guildState.officerCount < guildState.maxOfficers;
          const hovered = pointerOnCanvas && canToggle &&
            pointerX >= hitLeft && pointerX <= hitRight &&
            pointerY >= hitTop && pointerY <= hitBottom;
          if (hovered) anyHovered = true;

          // Match native florr.io Kick button palette ratio (border ~= 0.805x fill).
          const fill = row.isOfficer
            ? (hovered ? '#efc44c' : '#e3b536')
            : canToggle
              ? (hovered ? '#6da9ae' : '#5d979c')
              : '#777777';
          const border = row.isOfficer
            ? '#b7922b'
            : canToggle
              ? '#4b7a7e'
              : '#606060';

          ctx.save();
          drawRoundedPath(ctx, left, top, btnW, btnH, btnR);
          ctx.fillStyle = fill;
          ctx.fill();
          ctx.clip();
          ctx.lineWidth = borderW;
          ctx.lineJoin = 'round';
          ctx.strokeStyle = border;
          ctx.stroke();
          ctx.restore();

          ctx.textAlign = 'center';
          ctx.textBaseline = 'middle';
          ctx.lineJoin = 'round';
          ctx.miterLimit = 2;
          ctx.lineWidth = textStrokeW;
          ctx.strokeStyle = '#000000';
          ctx.fillStyle = row.isOfficer || canToggle ? '#ffffff' : '#d8d8d8';
          ctx.strokeText(label, colCx, row.cy + 0.5 * u);
          ctx.fillText(label, colCx, row.cy + 0.5 * u);

          rects.push({
            name: row.name,
            displayName: row.displayName || row.name,
            isOfficer: row.isOfficer,
            enabled: canToggle,
            left: hitLeft,
            top: hitTop,
            right: hitRight,
            bottom: hitBottom,
            time: now,
          });
        }
        ctx.restore();
      } finally {
        reentrant = false;
        sharedCanvasPath.leaveReentrant();
      }
      officerBtnRects = rects;
      return anyHovered;
    };

    const drawPagerControls = (ctx, centerX, anchorCy, fontSize, now, leaveLeft = Infinity) => {
      if (!guildState.inGuild || guildState.pageCount <= 1) {
        prevBtnRect = null;
        nextBtnRect = null;
        return false;
      }
      const alpha = Number.isFinite(ctx.globalAlpha) ? Math.max(0, Math.min(1, ctx.globalAlpha)) : 1;
      if (alpha <= 0.01) return false;
      const u = Math.max(0.45, fontSize / 16);
      const btnW = 25 * u;
      const btnH = 22 * u;
      const btnR = 4 * u;
      const gap = 6 * u;
      const pageLabel = `${guildState.page + 1}/${guildState.pageCount}`;
      let anyHovered = false;

      reentrant = true;
      sharedCanvasPath.enterReentrant();
      try {
        ctx.save();
        ctx.setTransform(1, 0, 0, 1, 0, 0);
        ctx.globalAlpha = alpha;
        const labelSize = Math.max(10, 13 * u);
        ctx.font = `700 ${labelSize}px Game, Ubuntu, Microsoft YaHei, sans-serif`;
        const labelW = ctx.measureText(pageLabel).width;

        const totalW = btnW + gap + labelW + gap + btnW;
        let leftStart = centerX - totalW / 2;
        if (Number.isFinite(leaveLeft)) {
          const maxRight = leaveLeft - 28 * u;
          if (leftStart + totalW > maxRight) {
            leftStart = maxRight - totalW;
          }
        }
        const top = anchorCy - btnH / 2;
        const prevLeft = leftStart;
        const textCx = prevLeft + btnW + gap + labelW / 2;
        const nextLeft = prevLeft + btnW + gap + labelW + gap;

        const canPrev = guildState.page > 0;
        const canNext = guildState.page + 1 < guildState.pageCount;

        prevBtnRect = {
          left: prevLeft,
          top,
          right: prevLeft + btnW,
          bottom: top + btnH,
          enabled: canPrev,
          time: now,
        };
        nextBtnRect = {
          left: nextLeft,
          top,
          right: nextLeft + btnW,
          bottom: top + btnH,
          enabled: canNext,
          time: now,
        };

        const overPrev = pointerOnCanvas && canPrev &&
          pointerX >= prevBtnRect.left && pointerX <= prevBtnRect.right &&
          pointerY >= prevBtnRect.top && pointerY <= prevBtnRect.bottom;
        const overNext = pointerOnCanvas && canNext &&
          pointerX >= nextBtnRect.left && pointerX <= nextBtnRect.right &&
          pointerY >= nextBtnRect.top && pointerY <= nextBtnRect.bottom;
        anyHovered = overPrev || overNext;

        const drawBtn = (rect, glyph, enabled, hovered) => {
          drawRoundedPath(ctx, rect.left, rect.top, btnW, btnH, btnR);
          ctx.lineWidth = Math.max(2, 3 * u);
          ctx.lineJoin = 'round';
          ctx.strokeStyle = !enabled ? '#38585a' : '#3d8f94';
          ctx.stroke();
          ctx.fillStyle = !enabled ? '#4e777a' : hovered ? '#6fd6dc' : '#58c4ca';
          ctx.fill();

          ctx.textAlign = 'center';
          ctx.textBaseline = 'middle';
          ctx.lineJoin = 'round';
          ctx.lineWidth = Math.max(1.5, labelSize * 0.2);
          ctx.strokeStyle = '#000000';
          ctx.fillStyle = enabled ? '#ffffff' : '#b8cccc';
          const cx = rect.left + btnW / 2;
          const cy = rect.top + btnH / 2 + 0.5 * u;
          ctx.strokeText(glyph, cx, cy);
          ctx.fillText(glyph, cx, cy);
        };

        drawBtn(prevBtnRect, '◀', canPrev, overPrev);
        ctx.textAlign = 'center';
        ctx.textBaseline = 'middle';
        ctx.lineJoin = 'round';
        ctx.lineWidth = Math.max(1.5, labelSize * 0.2);
        ctx.strokeStyle = '#000000';
        ctx.fillStyle = '#ffffff';
        ctx.strokeText(pageLabel, textCx, anchorCy + 0.5 * u);
        ctx.fillText(pageLabel, textCx, anchorCy + 0.5 * u);
        drawBtn(nextBtnRect, '▶', canNext, overNext);
        ctx.restore();
      } finally {
        reentrant = false;
        sharedCanvasPath.leaveReentrant();
      }
      return anyHovered;
    };

    const maybeDrawGuildOverlays = (ctx, leaveBox, now) => {
      if (!guildState.inGuild || !lastGuildHeader || now - lastGuildHeader.time > 100) return;
      if (lastFooterHeader === lastGuildHeader) return;
      const u = Math.max(0.45, lastGuildHeader.fontSize / 16);
      if (leaveBox.cy <= lastGuildHeader.cy + 80 * u) return;
      if (leaveBox.left <= lastGuildHeader.cx + 20 * u) return;
      if (leaveBox.right > lastGuildHeader.cx + 380 * u) return;
      lastFooterHeader = lastGuildHeader;
      const overOfficer = drawOfficerToggleButtons(ctx, leaveBox, now);
      const overPager = drawPagerControls(ctx, lastGuildHeader.cx, leaveBox.cy, lastGuildHeader.fontSize, now, leaveBox.left);
      if (ctx.canvas?.style) {
        if (overOfficer || overPager) {
          ctx.canvas.style.cursor = 'pointer';
          cursorForced = true;
        } else if (cursorForced) {
          if (ctx.canvas.style.cursor === 'pointer') ctx.canvas.style.cursor = 'default';
          cursorForced = false;
        }
      }
    };

    const drawStyledReplacement = (ctx, text, box, font, fillStyle, strokeStyle, lineWidth, align = 'left') => {
      reentrant = true;
      sharedCanvasPath.enterReentrant();
      try {
        ctx.save();
        ctx.setTransform(1, 0, 0, 1, 0, 0);
        const fontSize = Math.max(9, box.height * 0.92);
        const family = font && font.includes('px') ? font.slice(font.indexOf('px') + 2).trim() : 'Game, Ubuntu, Microsoft YaHei, sans-serif';
        ctx.font = `700 ${fontSize}px ${family || 'Game, Ubuntu, Microsoft YaHei, sans-serif'}`;
        ctx.textAlign = align;
        ctx.textBaseline = 'middle';
        ctx.lineJoin = 'round';
        ctx.miterLimit = 2;
        const drawX = align === 'center' ? box.cx : box.left;
        const drawY = box.cy;
        ctx.lineWidth = Number.isFinite(lineWidth) && lineWidth > 0
          ? lineWidth
          : Math.max(1.5, fontSize * 0.22);
        ctx.strokeStyle = strokeStyle || '#000000';
        ctx.strokeText(text, drawX, drawY);
        ctx.fillStyle = fillStyle || '#ffffff';
        ctx.fillText(text, drawX, drawY);
        const newWidth = ctx.measureText(text).width;
        ctx.restore();
        return {
          right: align === 'center' ? box.cx + newWidth / 2 : box.left + newWidth,
          fontSize,
        };
      } finally {
        reentrant = false;
        sharedCanvasPath.leaveReentrant();
      }
    };

    const squadTitleToLang = new Map([
      ['Squad Invite', 'en_US'],
      ['小队邀请', 'zh_CN'],
      ['小隊邀請', 'zh_TW'],
      ['スクワッドの招待', 'ja_JP'],
      ['Convite pro Time', 'pt_BR'],
      ['Приглашение в Команду', 'ru_RU'],
      ['Lời mời nhập đội', 'vi_VN'],
    ]);
    const squadInvitedByRules = [
      { lang: 'en_US', prefix: 'Invited by: ', suffix: '' },
      { lang: 'zh_CN', prefix: '邀请者：', suffix: '' },
      { lang: 'zh_TW', prefix: '來自: ', suffix: ' 的小隊邀請' },
      { lang: 'ja_JP', prefix: '招待元: ', suffix: '' },
      { lang: 'pt_BR', prefix: 'Convidado por: ', suffix: '' },
      { lang: 'ru_RU', prefix: 'От игрока ', suffix: '' },
      { lang: 'vi_VN', prefix: 'Bạn được mời bởi: ', suffix: '' },
    ];
    const squadJoinBtnToLang = new Map([
      ['Join', 'en_US'],
      ['加入', 'zh_CN'],
      ['参加', 'ja_JP'],
      ['Entrar', 'pt_BR'],
      ['Зайти', 'ru_RU'],
      ['Tham gia', 'vi_VN'],
    ]);
    const squadPopupLabels = {
      join: {
        en_US: { title: 'Join Request', sub: (s) => `Applicant: ${s}`, btn: 'Accept' },
        zh_CN: { title: '入队申请', sub: (s) => `申请人：${s}`, btn: '同意' },
        zh_TW: { title: '入隊申請', sub: (s) => `申請人：${s}`, btn: '同意' },
        ja_JP: { title: '参加申請', sub: (s) => `申請者: ${s}`, btn: '承認' },
        pt_BR: { title: 'Pedido de Entrada', sub: (s) => `Solicitante: ${s}`, btn: 'Aceitar' },
        ru_RU: { title: 'Запрос в Команду', sub: (s) => `Запрос от: ${s}`, btn: 'Принять' },
        vi_VN: { title: 'Xin vào Đội', sub: (s) => `Người xin: ${s}`, btn: 'Chấp nhận' },
      },
      merge: {
        en_US: { title: 'Squad Merge', sub: (s, sz) => sz ? `Merge with: ${s} (${sz})` : `Merge with: ${s}`, btn: 'Merge' },
        zh_CN: { title: '合并小队', sub: (s, sz) => sz ? `申请合并：${s}（${sz}）` : `申请合并：${s}`, btn: '合并' },
        zh_TW: { title: '合併小隊', sub: (s, sz) => sz ? `申請合併：${s}（${sz}）` : `申請合併：${s}`, btn: '合併' },
        ja_JP: { title: 'スクワッド統合', sub: (s, sz) => sz ? `統合申請: ${s}（${sz}）` : `統合申請: ${s}`, btn: '統合' },
        pt_BR: { title: 'Mesclar Times', sub: (s, sz) => sz ? `Mesclar com: ${s} (${sz})` : `Mesclar com: ${s}`, btn: 'Mesclar' },
        ru_RU: { title: 'Слияние Команд', sub: (s, sz) => sz ? `Слияние: ${s} (${sz})` : `Слияние: ${s}`, btn: 'Слить' },
        vi_VN: { title: 'Gộp Đội', sub: (s, sz) => sz ? `Xin gộp: ${s} (${sz})` : `Xin gộp: ${s}`, btn: 'Gộp' },
      },
    };
    const matchSquadInvitedBy = (text) => {
      for (let i = 0; i < squadInvitedByRules.length; ++i) {
        const rule = squadInvitedByRules[i];
        if (text.startsWith(rule.prefix) && (!rule.suffix || text.endsWith(rule.suffix)) &&
            text.length > rule.prefix.length + rule.suffix.length) {
          return {
            lang: rule.lang,
            sender: text.slice(rule.prefix.length, rule.suffix ? text.length - rule.suffix.length : text.length),
          };
        }
      }
      return null;
    };
    let activeSquadPopup = null;
    const resolveSquadPopupText = (trimmed, box, now) => {
      const titleLang = squadTitleToLang.get(trimmed);
      if (titleLang) {
        const latest = getSquadRequestFromChat(null);
        const ctx = (activeSquadPopup && now - activeSquadPopup.time <= 80 &&
          (!latest || latest.sender === activeSquadPopup.sender))
          ? activeSquadPopup
          : latest;
        if (ctx && (ctx.kind === 'join' || ctx.kind === 'merge')) {
          const table = squadPopupLabels[ctx.kind];
          return (table[titleLang] || table.en_US).title;
        }
        return null;
      }
      const invitedBy = matchSquadInvitedBy(trimmed);
      if (invitedBy) {
        const ctx = getSquadRequestFromChat(invitedBy.sender);
        if (ctx && (ctx.kind === 'join' || ctx.kind === 'merge')) {
          activeSquadPopup = {
            kind: ctx.kind,
            lang: invitedBy.lang,
            sender: invitedBy.sender,
            sizes: ctx.sizes || '',
            cx: box.cx,
            cy: box.cy,
            scaleX: box.scaleX || 1,
            scaleY: box.scaleY || 1,
            time: now,
          };
          const table = squadPopupLabels[ctx.kind];
          return (table[invitedBy.lang] || table.en_US).sub(invitedBy.sender, ctx.sizes || '');
        }
        activeSquadPopup = null;
        return null;
      }
      if (activeSquadPopup && now - activeSquadPopup.time <= 40 && squadJoinBtnToLang.has(trimmed)) {
        const sx = activeSquadPopup.scaleX || 1;
        const sy = activeSquadPopup.scaleY || 1;
        if (box.cy >= activeSquadPopup.cy + 4 * sy &&
            box.cy <= activeSquadPopup.cy + 140 * sy &&
            Math.abs(box.cx - activeSquadPopup.cx) <= 180 * sx) {
          const table = squadPopupLabels[activeSquadPopup.kind];
          return (table[activeSquadPopup.lang] || table.en_US).btn;
        }
      }
      return null;
    };

    const fastTrim = (raw) => {
      if (typeof raw !== 'string') raw = String(raw ?? '');
      const len = raw.length;
      if (len === 0) return '';
      return (raw.charCodeAt(0) <= 32 || raw.charCodeAt(len - 1) <= 32) ? raw.trim() : raw;
    };
    const isInvitedByStart = (c0) => (
      c0 === 73 || c0 === 36992 || c0 === 20358 || c0 === 25307 || c0 === 67 || c0 === 1054 || c0 === 66
    );
    const isHeaderEnd = (ch) => ch === 41 || ch === 65289 || ch === 21592;
    const isLeaderEnd = (ch) => ch === 41 || ch === 65289;

    const resolveMainTextReplacement = (ctx, trimmed, x, y, isFill) => {
      const len = trimmed.length;
      const lastCh = trimmed.charCodeAt(len - 1);
      if (isFill && len >= 12 && (lastCh === 46 || lastCh === 12290)) {
        recordSquadNoticeFallback(trimmed);
      }

      const isSquadTitle = squadTitleToLang.has(trimmed);
      const isSquadJoin = activeSquadPopup !== null && squadJoinBtnToLang.has(trimmed);
      const invitedBy = len >= 6 && isInvitedByStart(trimmed.charCodeAt(0))
        ? matchSquadInvitedBy(trimmed)
        : null;
      if (isSquadTitle || isSquadJoin || invitedBy) {
        const now = performance.now();
        let box = null;
        if (isSquadJoin || invitedBy) {
          const fontSize = parseFontSize(ctx.font);
          box = measureBox(ctx, trimmed, x, y, fontSize);
        }
        const squadReplacement = resolveSquadPopupText(trimmed, box, now);
        if (squadReplacement !== null) {
          return { text: squadReplacement };
        }
      }

      if (len >= 6 && isHeaderEnd(lastCh)) {
        const headerMatch = matchMembersHeader(trimmed);
        if (headerMatch) {
          const now = performance.now();
          canvasHooks.wakePanelHooks(now);
          activeGuildLang = headerMatch.lang;
          const panelJustOpened = now - lastGuildHeaderSeenAt > 500;
          lastGuildHeaderSeenAt = now;
          void refreshGuildState(panelJustOpened);
          if (guildState.inGuild && guildState.totalMembers > 0) {
            const fontSize = parseFontSize(ctx.font);
            const box = measureBox(ctx, trimmed, x, y, fontSize);
            const replacement = headerMatch.format(guildState.totalMembers, guildState.maxMembers);
            const replacedBox = measureBox(ctx, replacement, x, y, fontSize);
            return {
              text: replacement,
              post: isFill
                ? () => {
                    lastGuildHeader = { cx: replacedBox.cx, cy: replacedBox.cy, fontSize: fontSize * box.scaleY, time: now };
                    frameMemberRows.length = 0;
                  }
                : null,
            };
          }
          return null;
        }
      }

      if (!canvasHooks.isPanelMode()) return null;

      if (isFill && leaveButtonLabels.has(trimmed)) {
        const now = performance.now();
        canvasHooks.wakePanelHooks(now);
        if (guildState.inGuild && lastGuildHeader && now - lastGuildHeader.time <= 100) {
          const fontSize = parseFontSize(ctx.font);
          const box = measureBox(ctx, trimmed, x, y, fontSize);
          return {
            text: null,
            post: (drawCtx) => { maybeDrawGuildOverlays(drawCtx, box, now); },
          };
        }
        return null;
      }

      if (!guildState.inGuild) return null;

      let now = -1;
      let fontSize = 0;
      let box = null;
      const ensureBox = () => {
        if (box === null) {
          now = performance.now();
          fontSize = parseFontSize(ctx.font);
          box = measureBox(ctx, trimmed, x, y, fontSize);
        }
        return box;
      };

      if (isFill && lastGuildHeader !== null) {
        const lower = trimmed.toLowerCase();
        if (knownRowNameSet.has(lower)) {
          // Fast-reject scrolled-out Guild rows before invoking expensive ctx.measureText().
          let skipOffscreenRow = false;
          if (lastScrollBox !== null) {
            const m = getMatrix(ctx);
            const approxY = m.b * x + m.d * y + m.f;
            if (approxY < lastScrollBox.top - 32 || approxY > lastScrollBox.bottom + 32) {
              skipOffscreenRow = true;
            }
          }
          if (!skipOffscreenRow) {
            ensureBox();
            recordMainMemberRow(trimmed, box, now);
          }
        } else if (lastScrollBox !== null && kickButtonLabels.has(trimmed)) {
          ensureBox();
          if (now - lastScrollBox.time <= 80 && box.cx > lastScrollBox.left + lastScrollBox.width * 0.52) {
            lastKickFont = {
              size: fontSize * box.scaleY,
              lineWidth: (Number(ctx.lineWidth) || 0) * box.scaleY,
              time: now,
            };
          }
        }
      }

      if (len >= 4 && isLeaderEnd(lastCh)) {
        const suffix = matchLeaderSuffix(trimmed);
        if (suffix) {
          ensureBox();
          canvasHooks.wakePanelHooks(now);
          activeGuildLang = suffix.lang;
          const prefixLower = suffix.prefix.length > 0 ? suffix.prefix.toLowerCase() : '';
          const actualLeader = prefixLower
            ? leaderNameSet.has(prefixLower)
            : isRowActualLeader(recentRowNames, box.cy, fontSize * box.scaleY, now);
          const isOfficer = prefixLower
            ? (officerNameSet.has(prefixLower) && !leaderNameSet.has(prefixLower))
            : isRowOfficer(recentRowNames, box.cy, fontSize * box.scaleY, now);
          if (actualLeader && lastGuildHeader && now - lastGuildHeader.time <= 80) {
            lastLeaderColOffset = box.cx - lastGuildHeader.cx;
          }
          if (guildState.isLeader && suffix.prefix.length === 0 && !actualLeader &&
              isRowManageable(recentRowNames, box.cy, fontSize * box.scaleY, now)) {
            return { skip: true };
          }
          if (isOfficer) {
            return {
              text: suffix.prefix.length > 0
                ? trimmed.slice(0, trimmed.length - suffix.leaderLabel.length) + suffix.officerLabel
                : suffix.officerLabel,
            };
          }
        }
      }
      return null;
    };

    const guildStyleCache = new Map();
    const classifyGuildStyle = (style) => {
      if (typeof style !== 'string' || style.length === 0) return 0;
      let tag = guildStyleCache.get(style);
      if (tag !== undefined) return tag;
      tag = 0;
      if (isGuildScrollboxColor(style)) tag |= 1;
      const kick = classifyKickButtonColor(style);
      if (kick === 'red') tag |= 2;
      else if (kick === 'gray') tag |= 4;
      if (guildStyleCache.size > 512) guildStyleCache.clear();
      guildStyleCache.set(style, tag);
      return tag;
    };

    const maybeRecordScrollBox = (box) => {
      if (!box || box.width < 180 || box.height < 100) return;
      lastScrollBox = {
        left: box.left, top: box.top, right: box.right, bottom: box.bottom,
        width: box.width, height: box.height, time: performance.now(),
      };
    };
    const maybeRecordKickBtn = (ctx, box, isStroke, styleTag) => {
      if (!box || !lastScrollBox) return;
      const now = performance.now();
      if (now - lastScrollBox.time > 80) return;
      const { left, top, right, bottom, width: w, height: h } = box;
      const cy = (top + bottom) / 2;
      const uScroll = Math.max(0.5, lastScrollBox.width / 360);
      if (w < 20 * uScroll || w > 110 * uScroll || h < 10 * uScroll || h > 30 * uScroll) return;
      if (left < lastScrollBox.left + lastScrollBox.width * 0.52 || right > lastScrollBox.right + 8) return;
      // Strictly inside the member scrollbox so the taller gray Leave button below the list is never captured.
      if (cy < lastScrollBox.top || cy > lastScrollBox.bottom) return;
      if (top < lastScrollBox.top - 6 || bottom > lastScrollBox.bottom + 6) return;
      const isRed = (styleTag & 2) !== 0;
      const lw = (Number(ctx.lineWidth) || 0) * box.scaleY;
      const rad = box.radius;
      if (isStroke) {
        if (!isRed && lastKickStroke && now - lastKickStroke.time <= 40 && lastKickStroke.isRed) return;
        lastKickStroke = { left, top, width: w, height: h, lineWidth: lw, radius: rad, isRed, time: now };
        if (lastKickBtn && now - lastKickBtn.time <= 25 &&
            Math.abs(lastKickBtn.left - left) <= 2 && Math.abs(lastKickBtn.top - top) <= 2 &&
            Math.abs(lastKickBtn.width - w) <= 2 && Math.abs(lastKickBtn.height - h) <= 2) {
          lastKickBtn.lineWidth = lw;
          lastKickBtn.strokeBeforeFill = false;
          if (rad > 0 && !(lastKickBtn.radius > 0)) lastKickBtn.radius = rad;
        }
      } else {
        if (!isRed && lastKickBtn && now - lastKickBtn.time <= 40 && lastKickBtn.isRed) return;
        const matchedStroke = lastKickStroke && now - lastKickStroke.time <= 25 &&
          Math.abs(lastKickStroke.left - left) <= 2 && Math.abs(lastKickStroke.top - top) <= 2 &&
          Math.abs(lastKickStroke.width - w) <= 2 && Math.abs(lastKickStroke.height - h) <= 2;
        lastKickBtn = {
          left, top, width: w, height: h,
          radius: rad > 0 ? rad : (matchedStroke ? lastKickStroke.radius : 0),
          lineWidth: matchedStroke ? lastKickStroke.lineWidth : lw,
          strokeBeforeFill: true,
          isRed,
          time: now,
        };
      }
    };

    canvasHooks.callbacks.guildFillRect = (ctx, x, y, w, h, style) => {
      if (reentrant) return;
      const tag = classifyGuildStyle(style);
      if (tag & 1) {
        maybeRecordScrollBox(sharedCanvasPath.projectRect(ctx, x, y, w, h));
      }
    };
    canvasHooks.callbacks.guildFill = (ctx, style) => {
      if (reentrant) return;
      const tag = classifyGuildStyle(style);
      if (tag === 0) return;
      const needScroll = (tag & 1) !== 0;
      const needKick = (tag & 6) !== 0 && lastScrollBox !== null;
      if (needScroll || needKick) {
        const box = sharedCanvasPath.projectCurrent(ctx);
        if (box) {
          if (needScroll) maybeRecordScrollBox(box);
          if (needKick) maybeRecordKickBtn(ctx, box, false, tag);
        }
      }
    };
    canvasHooks.callbacks.guildStroke = (ctx, style) => {
      if (reentrant || lastScrollBox === null) return;
      const tag = classifyGuildStyle(style);
      if (tag & 6) {
        const box = sharedCanvasPath.projectCurrent(ctx);
        if (box) maybeRecordKickBtn(ctx, box, true, tag);
      }
    };
    canvasHooks.callbacks.guildClip = (ctx) => {
      if (reentrant || lastScrollBox === null || !sharedCanvasPath.hasPath(ctx.canvas)) return;
      const now = performance.now();
      if (now - lastScrollBox.time <= 80) {
        const box = sharedCanvasPath.projectCurrent(ctx);
        if (box && box.width >= lastScrollBox.width * 0.8 && box.height >= lastScrollBox.height * 0.65 &&
            box.left >= lastScrollBox.left - 8 && box.right <= lastScrollBox.right + 8 &&
            box.top >= lastScrollBox.top - 4 && box.bottom <= lastScrollBox.bottom + 4) {
          lastScrollClip = { left: box.left, top: box.top, right: box.right, bottom: box.bottom, time: now };
        }
      }
    };

    canvasHooks.callbacks.guildFillTextMain = (ctx, rawText, x, y) => {
      if (reentrant) return null;
      const trimmed = fastTrim(rawText);
      if (!trimmed) return null;
      return resolveMainTextReplacement(ctx, trimmed, x, y, true);
    };
    canvasHooks.callbacks.guildStrokeTextMain = (ctx, rawText, x, y) => {
      if (reentrant) return null;
      const trimmed = fastTrim(rawText);
      if (!trimmed) return null;
      return resolveMainTextReplacement(ctx, trimmed, x, y, false);
    };

    const handleOffscreenText = (ctx, rawText, x, y, isFill) => {
      if (reentrant) return null;
      const trimmed = fastTrim(rawText);
      if (!trimmed) return null;
      const len = trimmed.length;
      const lastCh = trimmed.charCodeAt(len - 1);
      const isSmallCache = ctx.canvas.width <= 320 && ctx.canvas.height <= 80;
      const headerMatch = len >= 6 && isHeaderEnd(lastCh) ? matchMembersHeader(trimmed) : null;
      const suffix = len >= 4 && isLeaderEnd(lastCh) ? matchLeaderSuffix(trimmed) : null;
      const isLeaveButton = isFill && leaveButtonLabels.has(trimmed);
      const isSquadTitle = isFill && squadTitleToLang.has(trimmed);
      const isSquadInvitedBy = isFill && !isSquadTitle && len >= 6 && isInvitedByStart(trimmed.charCodeAt(0)) &&
        matchSquadInvitedBy(trimmed) !== null;
      const isSquadJoinBtn = isFill && !isSquadTitle && !isSquadInvitedBy && squadJoinBtnToLang.has(trimmed);
      const lower = (guildState.inGuild && knownRowNameSet.size > 0 && len <= 40)
        ? trimmed.toLowerCase()
        : '';
      const isRowName = lower.length > 0 && knownRowNameSet.has(lower);
      const isSquadPopupText = (isSquadTitle || isSquadInvitedBy || isSquadJoinBtn) &&
        ctx.canvas.width <= 640 && ctx.canvas.height <= 120;
      const isPreloadShortLabel = isFill && !guildStateLoaded && !canvasHooks.isWorldActive() &&
        isSmallCache && len >= 1 && len <= 32;

      const needLargePanelRow = !isSmallCache && guildState.inGuild && (isRowName || suffix !== null);
      if (!needLargePanelRow && !headerMatch && !suffix && !isLeaveButton &&
          !isRowName && !isPreloadShortLabel && !isSquadPopupText) {
        return null;
      }

      const now = performance.now();
      const fontSize = parseFontSize(ctx.font);
      const box = measureBox(ctx, trimmed, x, y, fontSize);

      if (needLargePanelRow) {
        let rowList = offscreenRowNames.get(ctx.canvas);
        if (!rowList) {
          rowList = [];
          offscreenRowNames.set(ctx.canvas, rowList);
        }
        recordRowName(rowList, trimmed, box.cy, box.right, now);
        if (suffix) {
          if (suffix.prefix.length > 0) {
            const pLower = suffix.prefix.toLowerCase();
            if (officerNameSet.has(pLower) && !leaderNameSet.has(pLower)) {
              return {
                text: trimmed.slice(0, trimmed.length - suffix.leaderLabel.length) + suffix.officerLabel,
              };
            }
          } else if (guildState.isLeader &&
                     !isRowActualLeader(rowList, box.cy, fontSize * box.scaleY, now) &&
                     isRowManageable(rowList, box.cy, fontSize * box.scaleY, now)) {
            return { skip: true };
          } else if (isRowOfficer(rowList, box.cy, fontSize * box.scaleY, now)) {
            return { text: suffix.officerLabel };
          }
        }
      }

      if (!isFill) return null;
      if (headerMatch || suffix || isLeaveButton || isRowName || isPreloadShortLabel || isSquadPopupText) {
        return {
          text: null,
          post: (drawCtx) => {
            let list = offscreenTexts.get(drawCtx.canvas);
            if (!list) {
              list = [];
              offscreenTexts.set(drawCtx.canvas, list);
            }
            canvasHooks.markOffscreen(drawCtx.canvas);
            if (isSmallCache || isSquadPopupText) {
              list.length = 0;
            } else if (headerMatch) {
              for (let i = list.length - 1; i >= 0; --i) {
                if (list[i].kind === 'members-header' &&
                    Math.abs(list[i].cx - box.cx) <= 12 && Math.abs(list[i].cy - box.cy) <= 12) {
                  list.splice(i, 1);
                }
              }
            }
            list.push({
              kind: headerMatch
                ? 'members-header'
                : suffix
                  ? 'leader-badge'
                  : isLeaveButton
                    ? 'leave-button'
                    : isSquadPopupText
                      ? 'squad-popup'
                      : 'text',
              text: trimmed,
              lower,
              headerMatch,
              suffix,
              font: drawCtx.font,
              fillStyle: typeof drawCtx.fillStyle === 'string' ? drawCtx.fillStyle : '#ffffff',
              strokeStyle: typeof drawCtx.strokeStyle === 'string' ? drawCtx.strokeStyle : '#000000',
              lineWidth: drawCtx.lineWidth,
              left: box.left,
              top: box.top,
              right: box.right,
              bottom: box.bottom,
              cx: box.cx,
              cy: box.cy,
              fontSize,
              scaleX: box.scaleX,
              scaleY: box.scaleY,
            });
            if (list.length > 96) list.shift();
          },
        };
      }
      return null;
    };
    canvasHooks.callbacks.guildFillTextOff = handleOffscreenText;
    canvasHooks.callbacks.guildStrokeTextOff = handleOffscreenText;

    canvasHooks.callbacks.clearMain.push(() => {
      recentRowNames.length = 0;
      frameMemberRows.length = 0;
      lastGuildHeader = null;
    });
    canvasHooks.callbacks.clearOff.push((ctx, x, y, w, h) => {
      if (w >= ctx.canvas.width * 0.9 && h >= ctx.canvas.height * 0.9) {
        offscreenTexts.delete(ctx.canvas);
        offscreenRowNames.delete(ctx.canvas);
        return;
      }
      const list = offscreenTexts.get(ctx.canvas);
      if (list && list.length > 0) {
        for (let i = list.length - 1; i >= 0; --i) {
          const e = list[i];
          if (e.cx >= x - 2 && e.cx <= x + w + 2 && e.cy >= y - 2 && e.cy <= y + h + 2) {
            list.splice(i, 1);
          }
        }
      }
    });

    canvasHooks.callbacks.guildDrawImageMain = (ctx, source, sx, sy, sw, sh, dx, dy, dw, dh, drawOrig) => {
      if (reentrant) return null;
      const entries = offscreenTexts.get(source);
      if (!entries || entries.length === 0) return null;

      let singleMatch = null;
      let matched = null;
      if (entries.length === 1) {
        const e = entries[0];
        if (e.cx >= sx - 4 && e.cx <= sx + sw + 4 && e.cy >= sy - 4 && e.cy <= sy + sh + 4) {
          singleMatch = e;
        } else {
          return null;
        }
      } else {
        for (let i = 0; i < entries.length; ++i) {
          const e = entries[i];
          if (e.cx >= sx - 4 && e.cx <= sx + sw + 4 && e.cy >= sy - 4 && e.cy <= sy + sh + 4) {
            if (singleMatch === null && matched === null) {
              singleMatch = e;
            } else {
              if (matched === null) matched = [singleMatch];
              matched.push(e);
              singleMatch = null;
            }
          }
        }
        if (singleMatch === null && matched === null) return null;
      }
      if (singleMatch !== null && singleMatch.kind === 'text' &&
          (!guildState.inGuild || !lastGuildHeader || !knownRowNameSet.has(singleMatch.lower))) {
        return null;
      }

      const m = getMatrix(ctx);
      const rx = dw / sw;
      const ry = dh / sh;
      const now = performance.now();
      const mapBox = (entry) => {
        const p0 = transformPt(m, dx + (entry.left - sx) * rx, dy + (entry.top - sy) * ry);
        const p1 = transformPt(m, dx + (entry.right - sx) * rx, dy + (entry.bottom - sy) * ry);
        const left = Math.min(p0.x, p1.x);
        const right = Math.max(p0.x, p1.x);
        const top = Math.min(p0.y, p1.y);
        const bottom = Math.max(p0.y, p1.y);
        return { left, top, right, bottom, width: right - left, height: bottom - top, cx: (left + right) / 2, cy: (top + bottom) / 2 };
      };

      if (singleMatch !== null) {
        const entry = singleMatch;
        const box = mapBox(entry);
        if (entry.kind === 'text') {
          if (guildState.inGuild && knownRowNameSet.has(entry.lower)) {
            recordMainMemberRow(entry.text, box, now);
          }
          return null;
        }
        if (entry.kind === 'squad-popup') {
          const replacement = resolveSquadPopupText(entry.text, box, now);
          if (replacement !== null) {
            drawStyledReplacement(
              ctx, replacement, box, entry.font, entry.fillStyle, entry.strokeStyle, 0, 'center',
            );
            return { handled: true, res: undefined };
          }
          return null;
        }
        if (entry.kind === 'members-header') {
          canvasHooks.wakePanelHooks(now);
          activeGuildLang = entry.headerMatch.lang;
          const panelJustOpened = now - lastGuildHeaderSeenAt > 500;
          lastGuildHeaderSeenAt = now;
          void refreshGuildState(panelJustOpened);
          if (guildState.inGuild && guildState.totalMembers > 0) {
            const replacement = entry.headerMatch.format(guildState.totalMembers, guildState.maxMembers);
            const drawn = drawStyledReplacement(
              ctx, replacement, box, entry.font, entry.fillStyle, entry.strokeStyle, 0, 'center',
            );
            lastGuildHeader = { cx: box.cx, cy: box.cy, fontSize: drawn.fontSize, time: now };
            frameMemberRows.length = 0;
            return { handled: true, res: undefined };
          }
          return null;
        }
        if (entry.kind === 'leave-button') {
          canvasHooks.wakePanelHooks(now);
          const res = drawOrig();
          maybeDrawGuildOverlays(ctx, box, now);
          return { handled: true, res };
        }
        if (entry.kind === 'leader-badge' && guildState.inGuild) {
          canvasHooks.wakePanelHooks(now);
          activeGuildLang = entry.suffix.lang;
          const prefixLower = entry.suffix.prefix.length > 0 ? entry.suffix.prefix.toLowerCase() : '';
          const actualLeader = prefixLower
            ? leaderNameSet.has(prefixLower)
            : isRowActualLeader(recentRowNames, box.cy, box.height, now);
          const isOfficer = prefixLower
            ? (officerNameSet.has(prefixLower) && !leaderNameSet.has(prefixLower))
            : isRowOfficer(recentRowNames, box.cy, box.height, now);
          if (actualLeader && lastGuildHeader && now - lastGuildHeader.time <= 80) {
            lastLeaderColOffset = box.cx - lastGuildHeader.cx;
          }
          if (guildState.isLeader && entry.suffix.prefix.length === 0 && !actualLeader &&
              isRowManageable(recentRowNames, box.cy, box.height, now)) {
            return { handled: true, res: undefined };
          }
          if (isOfficer) {
            const replacement = entry.suffix.prefix.length > 0
              ? entry.text.slice(0, entry.text.length - entry.suffix.leaderLabel.length) + entry.suffix.officerLabel
              : entry.suffix.officerLabel;
            drawStyledReplacement(
              ctx, replacement, box, entry.font, entry.fillStyle, entry.strokeStyle, 0, 'left',
            );
            return { handled: true, res: undefined };
          }
        }
      } else {
        const res = drawOrig();
        for (let i = 0; i < matched.length; ++i) {
          if (matched[i].kind === 'text') {
            if (guildState.inGuild && knownRowNameSet.has(matched[i].lower)) {
              recordMainMemberRow(matched[i].text, mapBox(matched[i]), now);
            }
          } else if (matched[i].kind === 'leave-button') {
            canvasHooks.wakePanelHooks(now);
            maybeDrawGuildOverlays(ctx, mapBox(matched[i]), now);
          }
        }
        return { handled: true, res };
      }
      return null;
    };

    const eventToPoint = (event) => (
      sharedEventToCanvasPoint(document.getElementById('canvas'), event)
    );

    const hitBtn = (rect, x, y, touch) => {
      if (!rect || performance.now() - rect.time > 500) return false;
      const pad = touch ? 6 : 2;
      return x >= rect.left - pad && x <= rect.right + pad &&
        y >= rect.top - pad && y <= rect.bottom + pad;
    };

    const handleMove = (event) => {
      if (!canvasHooks.isPanelMode() && !prevBtnRect && !nextBtnRect && officerBtnRects.length === 0) return;
      const pt = eventToPoint(event);
      if (!pt) {
        pointerOnCanvas = false;
        return;
      }
      pointerOnCanvas = true;
      pointerX = pt.x;
      pointerY = pt.y;
    };

    const handlePress = (event) => {
      if (!prevBtnRect && !nextBtnRect && officerBtnRects.length === 0) return;
      const pt = eventToPoint(event);
      if (!pt) return;
      const touch = event.type === 'touchstart' || event.type === 'touchend' || event.pointerType === 'touch';
      const hitPrev = hitBtn(prevBtnRect, pt.x, pt.y, touch);
      const hitNext = !hitPrev && hitBtn(nextBtnRect, pt.x, pt.y, touch);
      let hitOfficer = null;
      if (!hitPrev && !hitNext && officerBtnRects.length > 0) {
        for (let i = 0; i < officerBtnRects.length; ++i) {
          if (hitBtn(officerBtnRects[i], pt.x, pt.y, touch)) {
            hitOfficer = officerBtnRects[i];
            break;
          }
        }
      }
      if (!hitPrev && !hitNext && !hitOfficer) return;
      const now = performance.now();
      let shouldTrigger = false;
      if (event.type === 'pointerdown') {
        lastPointerDownAt = now;
        shouldTrigger = now - lastPressAt > 25;
      } else if (event.type === 'touchstart' || event.type === 'mousedown') {
        const ptrWindow = typeof window.PointerEvent === 'function' ? 500 : 80;
        shouldTrigger = now - lastPointerDownAt > ptrWindow && now - lastPressAt > 25;
      }
      if (shouldTrigger) {
        lastPressAt = now;
        if (hitPrev && prevBtnRect?.enabled) void requestGuildPage(guildState.page - 1);
        else if (hitNext && nextBtnRect?.enabled) void requestGuildPage(guildState.page + 1);
        else if (hitOfficer && hitOfficer.enabled) {
          void requestSetOfficer(hitOfficer.name, !hitOfficer.isOfficer, hitOfficer.displayName);
        }
      }
      if (typeof event.preventDefault === 'function') event.preventDefault();
      if (typeof event.stopImmediatePropagation === 'function') event.stopImmediatePropagation();
    };

    const handleSlashKeydown = (event) => {
      if (event.key !== 'Enter' && event.keyCode !== 13) return;
      const target = event.target;
      if (!target || target.className !== 'textInput') return;
      const trimmed = String(target.value || '').trim();
      if (!guildSlashCommandRe.test(trimmed)) return;
      if (typeof event.preventDefault === 'function') event.preventDefault();
      if (typeof event.stopImmediatePropagation === 'function') event.stopImmediatePropagation();
      target.value = '';
      try {
        if (typeof Event === 'function' && typeof target.dispatchEvent === 'function') {
          target.dispatchEvent(new Event('input', { bubbles: true }));
        }
      } catch {}
      void requestGuildCommand(trimmed);
      // Wait two animation frames so client.wasm polls the cleared DOM input even at low FPS,
      // then submit Enter on the empty input so native chat closes cleanly
      // without ever dispatching Escape (which toggles the Settings menu).
      if (typeof requestAnimationFrame === 'function') {
        requestAnimationFrame(() => {
          requestAnimationFrame(() => {
            setTimeout(() => {
              if (!target.isConnected || target.value !== '') return;
              if (typeof document !== 'undefined' && document.activeElement !== target) return;
              try {
                const init = { key: 'Enter', code: 'Enter', keyCode: 13, which: 13, bubbles: true, cancelable: true };
                target.dispatchEvent(new KeyboardEvent('keydown', init));
                target.dispatchEvent(new KeyboardEvent('keyup', init));
              } catch {}
            }, 0);
          });
        });
      }
    };

    if (typeof window.addEventListener === 'function') {
      window.addEventListener('pointermove', handleMove, { capture: true, passive: true });
      window.addEventListener('mousemove', handleMove, { capture: true, passive: true });
      window.addEventListener('keydown', handleSlashKeydown, { capture: true, passive: false });
      for (const type of [
        'pointerdown', 'pointerup', 'pointercancel',
        'mousedown', 'mouseup', 'click',
        'touchstart', 'touchend',
      ]) {
        window.addEventListener(type, handlePress, { capture: true, passive: false });
      }
    }

    Object.defineProperty(window, '__worldGuildUi', {
      value: Object.freeze({
        getState: () => ({ ...guildState }),
        refresh: () => refreshGuildState(true),
        setPage: (p) => requestGuildPage(Number(p)),
        setOfficer: (name, promote) => requestSetOfficer(String(name || ''), Boolean(promote)),
        runCommand: (cmd) => requestGuildCommand(String(cmd || '')),
        getPrevRect: () => (prevBtnRect ? { ...prevBtnRect } : null),
        getNextRect: () => (nextBtnRect ? { ...nextBtnRect } : null),
        getOfficerButtons: () => officerBtnRects.map((r) => ({ ...r })),
      }),
      configurable: false,
    });
  }
  installGuildUiEnhancer();

  let resetReportedClientLang = null;

  function installExtendedSettingsAndTalentPresets() {
    if (typeof CanvasRenderingContext2D === 'undefined') return;

    const settingsI18n = [
      {
        lang: 'en_US',
        hideOther: 'Hide other petals',
        equipDrops: 'Equip drops',
        autoSwitch: 'Auto-switch talents',
        hideDrops: 'Hide drops below Legendary',
        presetTitle: (n) => `Talent Preset ${n}`,
        savedHint: (c) => `${c} talents · Click: Load · Right-click: Save`,
        emptyHint: 'Empty · Click to save current talents',
        loadedMsg: (n) => `Loaded Talent Preset ${n}`,
        savedMsg: (n) => `Saved Talent Preset ${n}`,
        deletedMsg: (n) => `Cleared Talent Preset ${n}`,
        tpErrMsg: 'Not enough TP for this preset',
      },
      {
        lang: 'zh_CN',
        hideOther: '隐藏其他人的花瓣',
        equipDrops: '自动装备掉落物',
        autoSwitch: '联动切换天赋',
        hideDrops: '隐藏传奇以下花瓣掉落',
        presetTitle: (n) => `天赋预设 ${n}`,
        savedHint: (c) => `已存 ${c} 项 · 左键加载 / 右键覆盖保存`,
        emptyHint: '空槽位 · 点击保存当前天赋',
        loadedMsg: (n) => `已切换天赋预设 ${n}`,
        savedMsg: (n) => `已保存天赋预设 ${n}`,
        deletedMsg: (n) => `已清空天赋预设 ${n}`,
        tpErrMsg: '当前等级天赋点不足，无法应用预设',
      },
      {
        lang: 'zh_TW',
        hideOther: '隱藏其他玩家的花瓣',
        equipDrops: '裝備掉落物',
        autoSwitch: '連動切換天賦',
        hideDrops: '隱藏傳奇以下花瓣掉落',
        presetTitle: (n) => `天賦預設 ${n}`,
        savedHint: (c) => `已存 ${c} 項 · 左鍵載入 / 右鍵覆蓋保存`,
        emptyHint: '空槽位 · 點擊保存目前天賦',
        loadedMsg: (n) => `已切換天賦預設 ${n}`,
        savedMsg: (n) => `已保存天賦預設 ${n}`,
        deletedMsg: (n) => `已清空天賦預設 ${n}`,
        tpErrMsg: '目前等級天賦點不足',
      },
      {
        lang: 'ja_JP',
        hideOther: '他のプレイヤーの花びらを表示しない',
        equipDrops: '拾得物を装備する',
        autoSwitch: '装備切替時にタレント連動',
        hideDrops: 'レジェンダリー未満の花びらドロップを非表示',
        presetTitle: (n) => `能力プリセット ${n}`,
        savedHint: (c) => `${c}件保存 · 左クリック:適用 / 右クリック:保存`,
        emptyHint: '空き · クリックで現在の能力を保存',
        loadedMsg: (n) => `能力プリセット ${n} を適用しました`,
        savedMsg: (n) => `能力プリセット ${n} を保存しました`,
        deletedMsg: (n) => `能力プリセット ${n} を削除しました`,
        tpErrMsg: 'TPが不足しています',
      },
      {
        lang: 'pt_BR',
        hideOther: 'Esconder pétalas dos outros',
        equipDrops: 'Equipar drops',
        autoSwitch: 'Trocar talentos com loadout',
        hideDrops: 'Esconder drops abaixo de Lendário',
        presetTitle: (n) => `Preset de Talentos ${n}`,
        savedHint: (c) => `${c} talentos · Clique: Carregar · Direito: Salvar`,
        emptyHint: 'Vazio · Clique para salvar talentos atuais',
        loadedMsg: (n) => `Preset ${n} carregado`,
        savedMsg: (n) => `Preset ${n} salvo`,
        deletedMsg: (n) => `Preset ${n} limpo`,
        tpErrMsg: 'TP insuficiente para este preset',
      },
      {
        lang: 'ru_RU',
        hideOther: 'Скрыть чужие лепестки',
        equipDrops: 'Надевать подобранные лепестки',
        autoSwitch: 'Авто-смена талантов',
        hideDrops: 'Скрыть дроп ниже Легендарного',
        presetTitle: (n) => `Пресет талантов ${n}`,
        savedHint: (c) => `${c} талантов · ЛКМ: Загрузить / ПКМ: Сохранить`,
        emptyHint: 'Пусто · Нажмите для сохранения',
        loadedMsg: (n) => `Пресет ${n} загружен`,
        savedMsg: (n) => `Пресет ${n} сохранён`,
        deletedMsg: (n) => `Пресет ${n} очищен`,
        tpErrMsg: 'Недостаточно очков талантов',
      },
      {
        lang: 'vi_VN',
        hideOther: 'Ẩn cánh hoa bên ngoài',
        equipDrops: 'Tự động trang bị',
        autoSwitch: 'Tự đổi thiên phú theo bộ',
        hideDrops: 'Ẩn cánh hoa dưới Truyền Thuyết',
        presetTitle: (n) => `Bộ Thiên Phú ${n}`,
        savedHint: (c) => `${c} điểm · Nhấn: Nạp / Chuột phải: Lưu`,
        emptyHint: 'Trống · Nhấn để lưu thiên phú hiện tại',
        loadedMsg: (n) => `Đã nạp bộ thiên phú ${n}`,
        savedMsg: (n) => `Đã lưu bộ thiên phú ${n}`,
        deletedMsg: (n) => `Đã xóa bộ thiên phú ${n}`,
        tpErrMsg: 'Không đủ điểm thiên phú',
      },
    ];

    const talentTitleToLang = new Map([
      ['Talents', 'en_US'],
      ['天赋', 'zh_CN'],
      ['天賦', 'zh_TW'],
      ['能力', 'ja_JP'],
      ['Talentos', 'pt_BR'],
      ['Таланты', 'ru_RU'],
      ['Thiên Phú', 'vi_VN'],
    ]);
    const normalizeClientLang = (raw) => {
      const lower = String(raw || '').trim().toLowerCase().replace(/_/g, '-');
      if (!lower) return '';
      if (lower.startsWith('zh-tw') || lower.startsWith('zh-hk') || lower.startsWith('zh-mo') ||
          lower.startsWith('zh-hant')) return 'zh_TW';
      if (lower.startsWith('zh')) return 'zh_CN';
      if (lower.startsWith('ja')) return 'ja_JP';
      if (lower.startsWith('pt')) return 'pt_BR';
      if (lower.startsWith('ru')) return 'ru_RU';
      if (lower.startsWith('vi')) return 'vi_VN';
      if (lower.startsWith('en')) return 'en_US';
      return 'en_US';
    };
    // Build 52618cae. Native client.wasm stores its live active i18n locale in a
    // 12-byte libc++ SSO std::string at 5989556 (initialized when u8[5989568] != 0),
    // and also mirrors it onto document.documentElement.lang (with region subtag,
    // e.g. "en-US", "zh-CN"). Read WASM memory first, falling back to <html lang>
    // while ignoring the static <html lang="en"> shell tag (no hyphen/underscore).
    const readWasmLiveLang = () => {
      const bytes = runtime?.HEAPU8;
      const words = runtime?.HEAPU32;
      if (!bytes || !words || bytes.length <= 5989568 || bytes[5989568] === 0) return '';
      const flag = bytes[5989567];
      let start;
      let len;
      if (flag & 0x80) {
        start = words[5989556 >>> 2];
        len = words[(5989556 + 4) >>> 2];
      } else {
        start = 5989556;
        len = flag;
      }
      if (!len || len < 2 || len > 32 || !start || start + len > bytes.length) return '';
      let raw = '';
      for (let i = 0; i < len; ++i) {
        const ch = bytes[start + i];
        if (ch < 0x21 || ch > 0x7e) return '';
        raw += String.fromCharCode(ch);
      }
      if (!raw.includes('-') && !raw.includes('_')) return '';
      return normalizeClientLang(raw);
    };
    const readAuthoritativeClientLang = () => {
      const wasmLang = readWasmLiveLang();
      if (wasmLang) return wasmLang;
      const raw = String(document?.documentElement?.lang || '').trim();
      if (!raw || (!raw.includes('-') && !raw.includes('_'))) return '';
      return normalizeClientLang(raw);
    };
    const guessBrowserLang = () => (
      normalizeClientLang(typeof navigator !== 'undefined' ? navigator?.language : '') || 'en_US'
    );
    const hideOtherByText = new Map(settingsI18n.map((entry) => [entry.hideOther, entry]));
    const equipDropsByText = new Map(settingsI18n.map((entry) => [entry.equipDrops, entry]));
    const i18nByLang = new Map(settingsI18n.map((entry) => [entry.lang, entry]));
    let activeLang = readAuthoritativeClientLang() || guessBrowserLang();
    let observedPanelLang = false;
    let lastReportedLang = '';
    let lastReportedLangToken = '';
    let langRetryAfter = 0;
    let lastWorldActiveForLang = 0;
    resetReportedClientLang = () => {
      lastReportedLang = '';
      lastReportedLangToken = '';
      langRetryAfter = 0;
    };
    const syncClientLanguage = (lang, force = false) => {
      if (!lang || typeof fetch !== 'function') return;
      const token = readToken();
      if (!token) return;
      const now = performance.now();
      if (!force && lang === lastReportedLang && token === lastReportedLangToken) return;
      if (!force && langRetryAfter > now) return;
      lastReportedLang = lang;
      lastReportedLangToken = token;
      langRetryAfter = 0;
      void fetch('/world/accounts/preferences', {
        method: 'POST',
        headers: {
          Authorization: 'Bearer ' + token,
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({ language: lang }),
        cache: 'no-store',
      }).then((resp) => {
        if (!resp?.ok && lastReportedLang === lang && lastReportedLangToken === token) {
          lastReportedLang = '';
          lastReportedLangToken = '';
          langRetryAfter = performance.now() + 2000;
        }
      }).catch(() => {
        if (lastReportedLang === lang && lastReportedLangToken === token) {
          lastReportedLang = '';
          lastReportedLangToken = '';
          langRetryAfter = performance.now() + 2000;
        }
      });
    };
    const syncAuthoritativeLanguage = (force = false) => {
      const nativeLang = readAuthoritativeClientLang();
      if (nativeLang) {
        if (nativeLang !== activeLang) activeLang = nativeLang;
        syncClientLanguage(nativeLang, force);
        return nativeLang;
      }
      if (observedPanelLang && activeLang) {
        syncClientLanguage(activeLang, force);
        return activeLang;
      }
      return '';
    };
    if (typeof MutationObserver === 'function' && document?.documentElement) {
      try {
        const langObserver = new MutationObserver(() => {
          syncAuthoritativeLanguage(false);
        });
        langObserver.observe(document.documentElement, {
          attributes: true,
          attributeFilter: ['lang'],
        });
      } catch {
        // Ignore in minimal test stubs.
      }
    }

    const readToken = () => {
      try {
        const value = window.localStorage?.getItem('cp6_player_id') || '';
        return /^[0-9a-f]{64}$/.test(value) ? value : '';
      } catch {
        return '';
      }
    };

    const prefsState = {
      autoSwitchTalents: false,
      hideLowRarityDrops: false,
    };
    let prefsSyncedToken = '';
    let prefsSyncing = false;
    let prefsLastFetchAt = 0;
    let prefsVersion = 0;

    const MAX_TALENT_PRESET_SLOTS = 20;
    const presetsState = {
      activeSlot: -1,
      slots: Array.from({ length: MAX_TALENT_PRESET_SLOTS }, (_, slot) => ({
        slot,
        saved: false,
        count: 0,
        talents: [],
      })),
    };
    let presetsSyncedToken = '';
    let presetsSyncing = false;
    let presetsLastFetchAt = 0;
    let presetsVersion = 0;

    const syncPreferences = async (force = false) => {
      const token = readToken();
      if (!token) return;
      syncAuthoritativeLanguage();
      const now = performance.now();
      if (!force && prefsSyncedToken === token && now - prefsLastFetchAt < 5000) return;
      if (prefsSyncing) return;
      prefsSyncing = true;
      prefsLastFetchAt = now;
      const capturedVersion = prefsVersion;
      try {
        const resp = await fetch('/world/accounts/preferences', {
          headers: { Authorization: 'Bearer ' + token },
          cache: 'no-store',
        });
        if (resp.ok && capturedVersion === prefsVersion) {
          const data = await resp.json();
          if (capturedVersion === prefsVersion) {
            if (typeof data?.autoSwitchTalents === 'boolean') {
              prefsState.autoSwitchTalents = data.autoSwitchTalents;
            }
            if (typeof data?.hideLowRarityDrops === 'boolean') {
              prefsState.hideLowRarityDrops = data.hideLowRarityDrops;
            }
            prefsSyncedToken = token;
          }
        }
      } catch {
        // Ignore transient network errors; next frame retries.
      } finally {
        prefsSyncing = false;
      }
    };

    const updatePreferences = async (patch) => {
      const token = readToken();
      if (!token) return;
      const myVersion = ++prefsVersion;
      if (typeof patch.autoSwitchTalents === 'boolean') {
        prefsState.autoSwitchTalents = patch.autoSwitchTalents;
      }
      if (typeof patch.hideLowRarityDrops === 'boolean') {
        prefsState.hideLowRarityDrops = patch.hideLowRarityDrops;
      }
      try {
        const resp = await fetch('/world/accounts/preferences', {
          method: 'POST',
          headers: {
            Authorization: 'Bearer ' + token,
            'Content-Type': 'application/json',
          },
          body: JSON.stringify(patch),
          cache: 'no-store',
        });
        if (resp.ok && myVersion === prefsVersion) {
          const data = await resp.json();
          if (myVersion === prefsVersion) {
            if (typeof data?.autoSwitchTalents === 'boolean') {
              prefsState.autoSwitchTalents = data.autoSwitchTalents;
            }
            if (typeof data?.hideLowRarityDrops === 'boolean') {
              prefsState.hideLowRarityDrops = data.hideLowRarityDrops;
            }
            prefsSyncedToken = token;
          }
        }
      } catch {
        // Keep optimistic state until next sync.
      }
    };

    const applyPresetsResponse = (data) => {
      if (!data || !Array.isArray(data.slots)) return;
      presetsState.activeSlot = Number.isInteger(data.activeSlot) ? data.activeSlot : -1;
      const bySlot = new Map();
      for (const item of data.slots) {
        if (item && Number.isInteger(item.slot)) bySlot.set(item.slot, item);
      }
      presetsState.slots = Array.from({ length: MAX_TALENT_PRESET_SLOTS }, (_, slot) => {
        const found = bySlot.get(slot);
        return found
          ? {
              slot,
              saved: Boolean(found.saved),
              count: Number(found.count) || 0,
              talents: Array.isArray(found.talents) ? found.talents : [],
            }
          : { slot, saved: false, count: 0, talents: [] };
      });
    };

    const syncTalentPresets = async (force = false) => {
      const token = readToken();
      if (!token) return;
      syncAuthoritativeLanguage();
      const now = performance.now();
      if (!force && presetsSyncedToken === token && now - presetsLastFetchAt < 2500) return;
      if (presetsSyncing) return;
      presetsSyncing = true;
      presetsLastFetchAt = now;
      const capturedVersion = presetsVersion;
      try {
        const resp = await fetch('/world/accounts/talent-presets', {
          headers: { Authorization: 'Bearer ' + token },
          cache: 'no-store',
        });
        if (resp.ok && capturedVersion === presetsVersion) {
          const data = await resp.json();
          if (capturedVersion === presetsVersion) {
            applyPresetsResponse(data);
            presetsSyncedToken = token;
          }
        }
      } catch {
        // Retry on next open.
      } finally {
        presetsSyncing = false;
      }
    };

    const mutateTalentPreset = async (action, slot) => {
      const token = readToken();
      if (!token) return;
      const myVersion = ++presetsVersion;
      const prevActive = presetsState.activeSlot;
      const prevSlots = presetsState.slots.map((s) => ({ ...s }));
      if (action === 'save' && slot >= 0 && slot < MAX_TALENT_PRESET_SLOTS) {
        presetsState.activeSlot = slot;
        presetsState.slots[slot] = { ...presetsState.slots[slot], saved: true };
      } else if (action === 'load' && slot >= 0 && slot < MAX_TALENT_PRESET_SLOTS &&
          presetsState.slots[slot]?.saved) {
        presetsState.activeSlot = slot;
      } else if (action === 'delete' && slot >= 0 && slot < MAX_TALENT_PRESET_SLOTS) {
        presetsState.slots[slot] = { slot, saved: false, count: 0, talents: [] };
        if (presetsState.activeSlot === slot) presetsState.activeSlot = -1;
      }
      try {
        const payload = action === 'save-current' ? { action } : { action, slot };
        const resp = await fetch('/world/accounts/talent-presets', {
          method: 'POST',
          headers: {
            Authorization: 'Bearer ' + token,
            'Content-Type': 'application/json',
          },
          body: JSON.stringify(payload),
          cache: 'no-store',
        });
        const data = await resp.json().catch(() => ({}));
        if (myVersion === presetsVersion) {
          if (resp.ok) {
            applyPresetsResponse(data);
            presetsSyncedToken = token;
          } else {
            presetsState.activeSlot = prevActive;
            presetsState.slots = prevSlots;
          }
        }
      } catch {
        // Ignore transient failure.
      }
    };

    let reentrant = false;
    let pointerOnCanvas = false;
    let pointerX = -1;
    let pointerY = -1;
    let cursorForced = false;
    let lastClickAt = 0;
    let longPressTimer = null;
    let longPressSlot = -1;
    let longPressTriggered = false;

    const recentPanels = [];
    const recentSmallSquares = [];
    let lastHideOtherBox = null;
    let settingsRows = [];
    let settingsExtRect = null;
    let talentButtons = [];
    let talentColumnRect = null;
    let wasInOverlay = false;
    let pressedInOverlay = false;
    let dispatchingSynthetic = false;
    let lastTalentsTitleAt = 0;
    let lastTalentsPanel = null;
    let lastTalentsCloseBtn = null;
    let talentsButtonsDrawnFrameAt = 0;

    let autoSwitchProgress = 0;
    let hideDropsProgress = 0;
    let cbAnimInit = false;
    let lastCbAnimAt = 0;

    const offscreenTags = new WeakMap();

    const getMatrix = (ctx) => {
      if (typeof ctx.getTransform === 'function') return ctx.getTransform();
      return { a: 1, b: 0, c: 0, d: 1, e: 0, f: 0 };
    };
    const transformPt = (m, x, y) => ({
      x: m.a * x + m.c * y + m.e,
      y: m.b * x + m.d * y + m.f,
    });
    const parseFontSize = (font) => {
      const m = /([0-9]+(?:\.[0-9]+)?)px/.exec(String(font || ''));
      return m ? Number(m[1]) : 14;
    };
    const parseRgb = (color) => {
      const s = String(color || '').trim().toLowerCase();
      if (s.startsWith('#')) {
        let hex = s.slice(1);
        if (hex.length === 3) hex = hex[0] + hex[0] + hex[1] + hex[1] + hex[2] + hex[2];
        if (hex.length >= 6) {
          return [
            parseInt(hex.slice(0, 2), 16),
            parseInt(hex.slice(2, 4), 16),
            parseInt(hex.slice(4, 6), 16),
          ];
        }
      }
      const m = /^rgba?\(\s*([0-9.]+)\s*,\s*([0-9.]+)\s*,\s*([0-9.]+)/.exec(s);
      if (m) return [Number(m[1]), Number(m[2]), Number(m[3])];
      return null;
    };
    const isGrayColor = (color) => {
      const rgb = parseRgb(color);
      if (!rgb) return false;
      const [r, g, b] = rgb;
      return r >= 120 && r <= 205 && Math.abs(r - g) <= 12 && Math.abs(g - b) <= 12;
    };
    const isReddishColor = (color) => {
      const rgb = parseRgb(color);
      if (!rgb) return false;
      const [r, g, b] = rgb;
      // Native Talents panel body is pink-red (#dd6565 / #d65a5a, border #b34a4a),
      // distinct from Factory's brownish/orange/rust map tiles.
      return r >= 165 && r <= 240 && g >= 60 && g <= 140 && b >= 60 && b <= 140 &&
        Math.abs(g - b) <= 20 && r - g >= 60;
    };
    const isCheckboxColor = (color) => {
      const rgb = parseRgb(color);
      if (!rgb) return false;
      const [r, g, b] = rgb;
      return r >= 30 && r <= 125 && Math.abs(r - g) <= 10 && Math.abs(g - b) <= 10;
    };
    const measureBox = (ctx, text, x, y, fontSize) => {
      const m = getMatrix(ctx);
      const scaleX = Math.max(0.01, Math.hypot(m.a, m.b));
      const scaleY = Math.max(0.01, Math.hypot(m.c, m.d));
      const metrics = typeof ctx.measureText === 'function' ? ctx.measureText(text) : null;
      const widthLocal = Number.isFinite(metrics?.width) ? metrics.width : text.length * fontSize * 0.58;
      let leftLocal = x;
      if (ctx.textAlign === 'center') leftLocal = x - widthLocal / 2;
      else if (ctx.textAlign === 'right' || ctx.textAlign === 'end') leftLocal = x - widthLocal;
      const rightLocal = leftLocal + widthLocal;
      const ascent = Number.isFinite(metrics?.actualBoundingBoxAscent) && metrics.actualBoundingBoxAscent > 0
        ? metrics.actualBoundingBoxAscent
        : fontSize * 0.8;
      const descent = Number.isFinite(metrics?.actualBoundingBoxDescent) && metrics.actualBoundingBoxDescent >= 0
        ? metrics.actualBoundingBoxDescent
        : fontSize * 0.25;
      let topLocal = y - ascent;
      let bottomLocal = y + descent;
      if (ctx.textBaseline === 'top' || ctx.textBaseline === 'hanging') {
        topLocal = y;
        bottomLocal = y + ascent + descent;
      } else if (ctx.textBaseline === 'middle') {
        const half = (ascent + descent) / 2;
        topLocal = y - half;
        bottomLocal = y + half;
      } else if (ctx.textBaseline === 'bottom') {
        topLocal = y - ascent - descent;
        bottomLocal = y;
      }
      const p0 = transformPt(m, leftLocal, topLocal);
      const p1 = transformPt(m, rightLocal, bottomLocal);
      const left = Math.min(p0.x, p1.x);
      const right = Math.max(p0.x, p1.x);
      const top = Math.min(p0.y, p1.y);
      const bottom = Math.max(p0.y, p1.y);
      return {
        left,
        top,
        right,
        bottom,
        width: right - left,
        height: bottom - top,
        cx: (left + right) / 2,
        cy: (top + bottom) / 2,
        scaleX,
        scaleY,
      };
    };

    const roundedPath = (ctx, x, y, w, h, r) => {
      const rad = Math.max(0, Math.min(r, w / 2, h / 2));
      ctx.beginPath();
      if (typeof ctx.roundRect === 'function') {
        ctx.roundRect(x, y, w, h, rad);
      } else {
        ctx.moveTo(x + rad, y);
        ctx.lineTo(x + w - rad, y);
        ctx.quadraticCurveTo(x + w, y, x + w, y + rad);
        ctx.lineTo(x + w, y + h - rad);
        ctx.quadraticCurveTo(x + w, y + h, x + w - rad, y + h);
        ctx.lineTo(x + rad, y + h);
        ctx.quadraticCurveTo(x, y + h, x, y + h - rad);
        ctx.lineTo(x, y + rad);
        ctx.quadraticCurveTo(x, y, x + rad, y);
        ctx.closePath();
      }
    };

    const drawNativeCheckbox = (ctx, cx, cy, outerSize, progress) => {
      // Exact native f2224 checkbox: 25x25 body with lineWidth=4 (total 29 units),
      // #666666 fill, #333333 stroke, and 20*progress #dddddd inner square.
      const s = outerSize / 29;
      const half = 12.5 * s;
      ctx.beginPath();
      if (typeof ctx.rect === 'function') {
        ctx.rect(cx - half, cy - half, 25 * s, 25 * s);
      } else {
        roundedPath(ctx, cx - half, cy - half, 25 * s, 25 * s, 0);
      }
      ctx.fillStyle = '#666666';
      ctx.fill();
      ctx.lineWidth = 4 * s;
      ctx.lineJoin = 'round';
      ctx.strokeStyle = '#333333';
      ctx.stroke();
      const inner = 20 * s * progress;
      if (inner > 0.25) {
        ctx.fillStyle = '#dddddd';
        if (typeof ctx.fillRect === 'function') {
          ctx.fillRect(cx - inner / 2, cy - inner / 2, inner, inner);
        } else {
          roundedPath(ctx, cx - inner / 2, cy - inner / 2, inner, inner, 0);
          ctx.fill();
        }
      }
    };

    const drawExtendedSettingsRows = (ctx, spec) => {
      const { equipBox, entry, fontSize, rowStep, cbOuter, cbCx, panel, alpha, now } = spec;
      const u = Math.max(0.4, fontSize / 15);
      const row1Cy = equipBox.cy + rowStep;
      const row2Cy = equipBox.cy + rowStep * 2;
      const bottomPad = Math.max(16 * u, rowStep * 0.52);
      const newBottom = row2Cy + cbOuter / 2 + bottomPad;

      reentrant = true;
      sharedCanvasPath.enterReentrant();
      try {
        const dt = cbAnimInit ? Math.max(0, Math.min(250, now - lastCbAnimAt)) : 0;
        const decay = cbAnimInit ? Math.exp(-0.030649537425959442 * dt) : 0;
        const t1 = prefsState.autoSwitchTalents ? 1 : 0;
        const t2 = prefsState.hideLowRarityDrops ? 1 : 0;
        if (!cbAnimInit) {
          autoSwitchProgress = t1;
          hideDropsProgress = t2;
          cbAnimInit = true;
        } else {
          autoSwitchProgress += (t1 - autoSwitchProgress) * (1 - decay);
          hideDropsProgress += (t2 - hideDropsProgress) * (1 - decay);
          if (Math.abs(t1 - autoSwitchProgress) < 0.0005) autoSwitchProgress = t1;
          if (Math.abs(t2 - hideDropsProgress) < 0.0005) hideDropsProgress = t2;
        }
        lastCbAnimAt = now;

        ctx.save();
        ctx.setTransform(1, 0, 0, 1, 0, 0);
        ctx.globalAlpha = alpha;
        const labelFontSize = Math.max(11, fontSize);
        ctx.font = `700 ${labelFontSize}px Game, Ubuntu, Microsoft YaHei, sans-serif`;

        const maxLabelW = Math.max(
          ctx.measureText(entry.autoSwitch).width,
          ctx.measureText(entry.hideDrops).width,
        );
        const panelLeft = panel ? panel.left : Math.max(4, cbCx - cbOuter * 1.45);
        const panelRight = panel
          ? Math.max(panel.right, equipBox.left + maxLabelW + 18 * u)
          : equipBox.left + maxLabelW + 26 * u;
        const oldBottom = panel ? panel.bottom : equipBox.cy + cbOuter * 0.95;
        const strokeW = panel && panel.lineWidth > 0 ? panel.lineWidth : Math.max(4, 5 * u);
        const halfStroke = strokeW / 2;
        const radius = panel && panel.radius > 0 ? panel.radius : 3 * u;
        const panelFill = panel?.fillStyle || '#aaaaaa';
        const panelStroke = panel?.strokeStyle || '#8a8a8a';

        if (newBottom > oldBottom - 4) {
          // Overlap above oldBottom so the original bottom border line is completely covered.
          const joinY = Math.min(oldBottom - strokeW - 3, equipBox.cy + cbOuter * 0.58);
          const extH = newBottom - joinY;
          const r = Math.min(radius, extH / 2, (panelRight - panelLeft) / 2);

          // Fill seamless body extension inside the left/right strokes.
          ctx.beginPath();
          ctx.moveTo(panelLeft + halfStroke - 0.5, joinY);
          ctx.lineTo(panelRight - halfStroke + 0.5, joinY);
          ctx.lineTo(panelRight - halfStroke + 0.5, newBottom - r);
          ctx.quadraticCurveTo(panelRight - halfStroke + 0.5, newBottom, panelRight - r, newBottom);
          ctx.lineTo(panelLeft + r, newBottom);
          ctx.quadraticCurveTo(panelLeft + halfStroke - 0.5, newBottom, panelLeft + halfStroke - 0.5, newBottom - r);
          ctx.closePath();
          ctx.fillStyle = panelFill;
          ctx.fill();

          // Stroke only left, bottom, and right borders matching native outer border.
          ctx.beginPath();
          ctx.moveTo(panelLeft, joinY);
          ctx.lineTo(panelLeft, newBottom - r);
          ctx.quadraticCurveTo(panelLeft, newBottom, panelLeft + r, newBottom);
          ctx.lineTo(panelRight - r, newBottom);
          ctx.quadraticCurveTo(panelRight, newBottom, panelRight, newBottom - r);
          ctx.lineTo(panelRight, joinY);
          ctx.strokeStyle = panelStroke;
          ctx.lineWidth = strokeW;
          ctx.lineJoin = 'round';
          ctx.lineCap = 'butt';
          ctx.stroke();
        }

        settingsExtRect = {
          left: panelLeft - 2,
          top: Math.min(oldBottom - strokeW - 3, equipBox.cy + cbOuter * 0.58),
          right: panelRight + 2,
          bottom: newBottom + 2,
          time: now,
        };

        const drawRow = (key, cy, progress, label) => {
          drawNativeCheckbox(ctx, cbCx, cy, cbOuter, progress);
          ctx.textAlign = 'left';
          ctx.textBaseline = 'middle';
          ctx.lineJoin = 'round';
          ctx.miterLimit = 2;
          ctx.lineWidth = Math.max(1.5, labelFontSize * 0.145);
          ctx.strokeStyle = '#000000';
          ctx.strokeText(label, equipBox.left, cy + 0.5 * u);
          ctx.fillStyle = '#ffffff';
          ctx.fillText(label, equipBox.left, cy + 0.5 * u);
          const textW = ctx.measureText(label).width;
          return {
            key,
            left: cbCx - cbOuter / 2 - 4 * u,
            top: cy - cbOuter / 2 - 4 * u,
            right: Math.max(equipBox.left + textW + 6 * u, cbCx + cbOuter / 2 + 4 * u),
            bottom: cy + cbOuter / 2 + 4 * u,
            cbLeft: cbCx - cbOuter / 2,
            cbTop: cy - cbOuter / 2,
            cbRight: cbCx + cbOuter / 2,
            cbBottom: cy + cbOuter / 2,
            time: now,
          };
        };

        settingsRows = [
          drawRow('autoSwitchTalents', row1Cy, autoSwitchProgress, entry.autoSwitch),
          drawRow('hideLowRarityDrops', row2Cy, hideDropsProgress, entry.hideDrops),
        ];
        ctx.restore();
      } finally {
        reentrant = false;
        sharedCanvasPath.leaveReentrant();
      }
    };

    const isCloseButtonColor = (color) => {
      const rgb = parseRgb(color);
      if (!rgb) return false;
      const [r, g, b] = rgb;
      // Native red X close button (#bb5555 / #cc5555 / #c96363, border #974545).
      return r >= 130 && r <= 238 && g >= 50 && g <= 135 && b >= 50 && b <= 135 &&
        Math.abs(g - b) <= 20 && r - g >= 45;
    };

    const isTopRightCloseBtn = (sq, rp) => {
      if (!rp) return false;
      // Must be drawn after the Talents panel background so Factory map geometry
      // rendered underneath the UI can never hijack the close button anchor.
      if (sq.time < rp.time - 0.5) return false;
      const u = Math.max(0.55, rp.width / 580);
      const minSize = Math.max(12, 13 * u);
      const maxSize = Math.max(44, 48 * u);
      const maxInset = Math.max(44, 48 * u);
      const maxDiff = Math.max(5, 6 * u);
      return (
        sq.width >= minSize && sq.width <= maxSize &&
        sq.height >= minSize && sq.height <= maxSize &&
        Math.abs(sq.width - sq.height) <= maxDiff &&
        sq.right <= rp.right + Math.max(4, 4 * u) &&
        rp.right - sq.right <= maxInset &&
        sq.top >= rp.top - Math.max(4, 4 * u) &&
        sq.top - rp.top <= maxInset
      );
    };

    const matchesCachedCloseBtn = (cb, rp) => (
      Boolean(cb && rp) &&
      Math.abs((cb.panelRight ?? -1e9) - rp.right) <= 4 &&
      Math.abs((cb.panelTop ?? -1e9) - rp.top) <= 4 &&
      Math.abs((cb.panelWidth ?? -1e9) - rp.width) <= 6
    );

    const drawTalentPresetButtons = (ctx, panel, closeBtn, now) => {
      if (!panel) return;
      const reopened = now - talentsButtonsDrawnFrameAt > 250;
      void syncTalentPresets(reopened);

      const alpha = Number.isFinite(ctx.globalAlpha) ? Math.max(0, Math.min(1, ctx.globalAlpha)) : 1;
      if (alpha <= 0.05) return;

      // Match the native red X close button size, border, radius, and horizontal center,
      // placing buttons 1..5 directly vertically underneath X. Stay anchored to the
      // panel/X geometry (never clamp back into the viewport when X is off-screen).
      const u = Math.max(0.55, panel.width / 580);
      const maxCloseSize = Math.max(44, 48 * u);
      const validClose = closeBtn && closeBtn.width >= 12 && closeBtn.width <= maxCloseSize;
      const borderW = validClose && closeBtn.lineWidth > 0
        ? Math.max(2.5, Math.min(Math.max(5.5, 8 * u), closeBtn.lineWidth))
        : Math.max(3.6, 4.4 * u);
      const btnSize = validClose
        ? Math.max(14, Math.min(Math.max(34, 42 * u), (closeBtn.width + closeBtn.height) / 2))
        : Math.round(21.5 * u);
      const closeInset = Math.round(13 * u);
      const rawLeft = validClose
        ? closeBtn.cx - btnSize / 2
        : panel.right - closeInset - btnSize - borderW * 0.5;
      const btnLeft = Math.max(panel.left + 8, rawLeft);
      if (btnLeft - borderW * 0.5 >= ctx.canvas.width) {
        talentButtons = [];
        talentColumnRect = null;
        return;
      }
      const visualGapTop = Math.max(4, Math.round(btnSize * 0.22));
      const visualGapBtn = Math.max(3, Math.round(btnSize * 0.16));
      const stepY = btnSize + borderW + visualGapBtn;
      const startTop = validClose
        ? closeBtn.bottom + borderW + visualGapTop
        : panel.top + closeInset + btnSize + borderW * 2 + visualGapTop;
      const radius = validClose && closeBtn.radius > 0
        ? closeBtn.radius
        : Math.max(3, Math.round(btnSize * 0.2));

      reentrant = true;
      sharedCanvasPath.enterReentrant();
      try {
        ctx.save();
        ctx.setTransform(1, 0, 0, 1, 0, 0);
        ctx.globalAlpha = alpha;
        const buttons = [];
        let hoveredBtn = null;

        for (let slot = 0; slot < 5; ++slot) {
          const top = startTop + slot * stepY;
          const rect = {
            slot,
            left: btnLeft,
            top,
            right: btnLeft + btnSize,
            bottom: top + btnSize,
            time: now,
          };
          buttons.push(rect);
          const info = presetsState.slots[slot];
          const saved = Boolean(info?.saved);
          const active = presetsState.activeSlot === slot && saved;
          const hover = pointerOnCanvas &&
            pointerX >= rect.left - borderW * 0.5 && pointerX <= rect.right + borderW * 0.5 &&
            pointerY >= rect.top - borderW * 0.5 && pointerY <= rect.bottom + borderW * 0.5;
          if (hover) hoveredBtn = { rect, info, saved, active };

          // Match native florr.io blue button palette (#5a9fdb body, #4981b1 border,
          // #518fc5 active) and native draw order: stroke() BEFORE fill() so only the
          // outer half of borderW is visible (~2px crisp border, full bright body).
          const fill = hover
            ? '#69ace6'
            : active
              ? '#518fc5'
              : '#5a9fdb';
          const border = '#4981b1';

          roundedPath(ctx, rect.left, rect.top, btnSize, btnSize, radius);
          ctx.lineWidth = borderW;
          ctx.lineJoin = 'round';
          ctx.strokeStyle = border;
          ctx.stroke();
          ctx.fillStyle = fill;
          ctx.fill();

          const numSize = Math.max(11, Math.round(btnSize * 0.62));
          ctx.font = `700 ${numSize}px Game, Ubuntu, Microsoft YaHei, sans-serif`;
          ctx.textAlign = 'center';
          ctx.textBaseline = 'middle';
          ctx.lineJoin = 'round';
          ctx.miterLimit = 2;
          ctx.lineWidth = Math.max(1.5, numSize * 0.16);
          ctx.strokeStyle = '#000000';
          const label = String(slot + 1);
          const cx = rect.left + btnSize / 2;
          const cy = rect.top + btnSize / 2 + 0.5;
          ctx.strokeText(label, cx, cy);
          ctx.fillStyle = active ? '#ffdf48' : saved ? '#ffffff' : '#dceeff';
          ctx.fillText(label, cx, cy);
        }

        talentButtons = buttons;
        talentColumnRect = {
          left: btnLeft - borderW - 4,
          top: startTop - borderW - 4,
          right: btnLeft + btnSize + borderW + 4,
          bottom: startTop + 4 * stepY + btnSize + borderW + 4,
          time: now,
        };

        const strings = i18nByLang.get(activeLang) || settingsI18n[0];
        if (hoveredBtn) {
          const { rect, info, saved } = hoveredBtn;
          const title = strings.presetTitle(rect.slot + 1);
          const sub = saved ? strings.savedHint(info.count) : strings.emptyHint;
          const tSize = Math.max(11, Math.round(13 * u));
          const sSize = Math.max(10, Math.round(11 * u));
          ctx.font = `700 ${tSize}px Game, Ubuntu, Microsoft YaHei, sans-serif`;
          const w1 = ctx.measureText(title).width;
          ctx.font = `700 ${sSize}px Game, Ubuntu, Microsoft YaHei, sans-serif`;
          const w2 = ctx.measureText(sub).width;
          const padX = Math.round(9 * u);
          const padY = Math.round(6 * u);
          const tipW = Math.max(w1, w2) + padX * 2;
          const tipH = tSize + sSize + padY * 2 + Math.round(4 * u);
          const tipX = Math.max(panel.left + 8, rect.left - tipW - Math.round(8 * u));
          const tipY = Math.max(panel.top + 8, rect.top + btnSize / 2 - tipH / 2);
          roundedPath(ctx, tipX, tipY, tipW, tipH, 6);
          ctx.fillStyle = 'rgba(0, 0, 0, 0.72)';
          ctx.fill();
          ctx.textAlign = 'left';
          ctx.textBaseline = 'top';
          ctx.font = `700 ${tSize}px Game, Ubuntu, Microsoft YaHei, sans-serif`;
          ctx.fillStyle = '#ffffff';
          ctx.fillText(title, tipX + padX, tipY + padY);
          ctx.font = `700 ${sSize}px Game, Ubuntu, Microsoft YaHei, sans-serif`;
          ctx.fillStyle = saved ? '#9be0ff' : '#cccccc';
          ctx.fillText(sub, tipX + padX, tipY + padY + tSize + Math.round(3 * u));
        }

        ctx.restore();
      } finally {
        reentrant = false;
        sharedCanvasPath.leaveReentrant();
      }
    };

    let saveDepth = 0;
    const clipDepths = [];
    let pendingSettingsSpec = null;
    let lastSettingsSpec = null;
    let pendingTalentsSpec = null;

    const flushUnclippedOverlays = (ctx, forceTalents = false) => {
      if (pendingSettingsSpec && clipDepths.length <= pendingSettingsSpec.targetClips) {
        const spec = pendingSettingsSpec;
        pendingSettingsSpec = null;
        lastSettingsSpec = spec;
        drawExtendedSettingsRows(ctx, spec);
      }
      if (pendingTalentsSpec && clipDepths.length <= pendingTalentsSpec.targetClips &&
          (pendingTalentsSpec.closeBtnReady || forceTalents || saveDepth === 0)) {
        const spec = pendingTalentsSpec;
        pendingTalentsSpec = null;
        talentsButtonsDrawnFrameAt = spec.now;
        drawTalentPresetButtons(ctx, spec.panel, spec.closeBtn || spec.cachedCloseBtn, spec.now);
      }
    };

    const extStyleCache = new Map();
    const classifyExtStyle = (style) => {
      if (typeof style !== 'string' || style.length === 0) return 0;
      let mask = extStyleCache.get(style);
      if (mask !== undefined) return mask;
      mask = 0;
      if (isGrayColor(style)) mask |= 1;
      if (isReddishColor(style)) mask |= 2;
      if (isCloseButtonColor(style)) mask |= 4;
      if (isCheckboxColor(style)) mask |= 8;
      if (extStyleCache.size > 512) extStyleCache.clear();
      extStyleCache.set(style, mask);
      return mask;
    };

    const recordFilledBounds = (ctx, box, fillTag) => {
      const { left, top, right, bottom, width, height, scaleY, radius } = box;
      const now = performance.now();
      const fill = typeof ctx.fillStyle === 'string' ? ctx.fillStyle : '';
      const stroke = typeof ctx.strokeStyle === 'string' ? ctx.strokeStyle : '';
      const lw = (Number(ctx.lineWidth) || 0) * scaleY;

      const dprScale = Math.max(
        1,
        scaleY || 1,
        (typeof window !== 'undefined' && Number(window.devicePixelRatio)) || 1,
      );
      const maxSqSize = 56 * dprScale;
      const maxSqDiff = 6 * dprScale;

      if ((fillTag & 12) !== 0 &&
          width >= 12 && width <= maxSqSize && height >= 12 && height <= maxSqSize &&
          Math.abs(width - height) <= maxSqDiff) {
        const sq = {
          left, top, right, bottom, width, height,
          cx: (left + right) / 2, cy: (top + bottom) / 2,
          radius, lineWidth: lw,
          fillStyle: fill, strokeStyle: stroke, stroked: false, time: now,
        };
        recentSmallSquares.push(sq);
        if (recentSmallSquares.length > 128) recentSmallSquares.shift();
        if ((fillTag & 4) !== 0 && pendingTalentsSpec && isTopRightCloseBtn(sq, pendingTalentsSpec.panel)) {
          pendingTalentsSpec.closeBtn = sq;
          lastTalentsCloseBtn = {
            ...sq,
            panelRight: pendingTalentsSpec.panel.right,
            panelTop: pendingTalentsSpec.panel.top,
            panelWidth: pendingTalentsSpec.panel.width,
          };
        }
      }

      if ((fillTag & 3) !== 0 && width >= 180 && height >= 160) {
        const kind = (fillTag & 1) !== 0 ? 'gray' : 'red';
        recentPanels.push({
          kind, left, top, right, bottom, width, height,
          radius, lineWidth: lw,
          fillStyle: fill, strokeStyle: stroke, time: now,
        });
        if (recentPanels.length > 48) recentPanels.shift();
      }
    };

    const recordStrokedBounds = (ctx, box, strokeTag) => {
      const { left, top, right, bottom, width, height, scaleY, radius } = box;
      const now = performance.now();
      const stroke = typeof ctx.strokeStyle === 'string' ? ctx.strokeStyle : '';
      const lw = (Number(ctx.lineWidth) || 0) * scaleY;

      if ((strokeTag & 3) !== 0 && width >= 180 && height >= 160) {
        for (let i = recentPanels.length - 1; i >= 0; --i) {
          const p = recentPanels[i];
          if (now - p.time > 40) break;
          if (Math.abs(p.left - left) <= 5 && Math.abs(p.top - top) <= 5 &&
              Math.abs(p.width - width) <= 5 && Math.abs(p.height - height) <= 5) {
            p.strokeStyle = stroke;
            p.lineWidth = lw;
            break;
          }
        }
        if ((strokeTag & 1) !== 0 && lastSettingsSpec && now - lastSettingsSpec.now <= 35 &&
            clipDepths.length <= lastSettingsSpec.targetClips) {
          const sp = lastSettingsSpec.panel;
          if (!sp || (Math.abs(sp.left - left) <= 12 && Math.abs(sp.right - right) <= 12 &&
                      Math.abs(sp.bottom - bottom) <= 16)) {
            const spec = lastSettingsSpec;
            lastSettingsSpec = null;
            spec.panel = {
              ...(spec.panel || { kind: 'gray', fillStyle: '#aaaaaa', radius: 3 }),
              left,
              top,
              right,
              bottom,
              width,
              height,
              strokeStyle: stroke,
              lineWidth: lw,
            };
            drawExtendedSettingsRows(ctx, spec);
          }
        }
      }
      const dprScale = Math.max(
        1,
        scaleY || 1,
        (typeof window !== 'undefined' && Number(window.devicePixelRatio)) || 1,
      );
      const maxSqSize = 56 * dprScale;
      const maxSqDiff = 6 * dprScale;

      if ((strokeTag & 12) !== 0 &&
          width >= 12 && width <= maxSqSize && height >= 12 && height <= maxSqSize &&
          Math.abs(width - height) <= maxSqDiff) {
        let matchedFill = null;
        for (let i = recentSmallSquares.length - 1; i >= 0; --i) {
          const prev = recentSmallSquares[i];
          if (now - prev.time > 30) break;
          if (Math.abs(prev.left - left) <= 2 && Math.abs(prev.top - top) <= 2 &&
              Math.abs(prev.width - width) <= 2 && Math.abs(prev.height - height) <= 2) {
            matchedFill = prev;
            break;
          }
        }
        const sq = {
          left, top, right, bottom, width, height,
          cx: (left + right) / 2, cy: (top + bottom) / 2,
          radius: radius > 0 ? radius : (matchedFill?.radius || 0),
          lineWidth: lw,
          fillStyle: matchedFill?.fillStyle || '',
          strokeStyle: stroke,
          stroked: true,
          time: now,
        };
        recentSmallSquares.push(sq);
        if (recentSmallSquares.length > 128) recentSmallSquares.shift();
        const reddishClose = (strokeTag & 4) !== 0 || isCloseButtonColor(sq.fillStyle);
        if (reddishClose && pendingTalentsSpec && isTopRightCloseBtn(sq, pendingTalentsSpec.panel)) {
          pendingTalentsSpec.closeBtn = sq;
          pendingTalentsSpec.closeBtnReady = true;
          lastTalentsCloseBtn = {
            ...sq,
            panelRight: pendingTalentsSpec.panel.right,
            panelTop: pendingTalentsSpec.panel.top,
            panelWidth: pendingTalentsSpec.panel.width,
          };
          if (clipDepths.length <= pendingTalentsSpec.targetClips) {
            flushUnclippedOverlays(ctx);
          }
        }
      }
    };

    const queueExtendedSettings = (ctx, equipBox, entry, fontSize, now) => {
      if (!readAuthoritativeClientLang()) {
        activeLang = entry.lang;
        observedPanelLang = true;
      }
      syncAuthoritativeLanguage();
      void syncPreferences();
      const alpha = Number.isFinite(ctx.globalAlpha) ? Math.max(0, Math.min(1, ctx.globalAlpha)) : 1;
      if (alpha <= 0.05) return;

      const u = Math.max(0.4, fontSize / 15);
      const validHide = lastHideOtherBox && now - lastHideOtherBox.time <= 60 &&
        equipBox.cy > lastHideOtherBox.cy + 12 * u && equipBox.cy - lastHideOtherBox.cy < 90 * u;
      const rowStep = validHide ? equipBox.cy - lastHideOtherBox.cy : Math.round(33 * u);

      let nativeCb = null;
      for (let i = recentSmallSquares.length - 1; i >= 0; --i) {
        const sq = recentSmallSquares[i];
        if (now - sq.time > 60) break;
        if (sq.right <= equipBox.left + 6 * u && sq.left >= equipBox.left - 80 * u &&
            Math.abs(sq.cy - equipBox.cy) <= rowStep * 0.5) {
          if (sq.stroked && (!nativeCb || !nativeCb.stroked || sq.width > nativeCb.width)) {
            nativeCb = sq;
          } else if (!nativeCb || (!nativeCb.stroked && sq.width > nativeCb.width)) {
            nativeCb = sq;
          }
        }
      }
      const cbOuter = nativeCb ? Math.max(16 * u, Math.min(48 * u, nativeCb.width + (nativeCb.lineWidth || 3 * u))) : 23 * u;
      const cbCx = nativeCb ? nativeCb.cx : equipBox.left - cbOuter * 0.88;

      let panel = null;
      for (let i = recentPanels.length - 1; i >= 0; --i) {
        const p = recentPanels[i];
        if (now - p.time > 60) break;
        if (p.kind !== 'gray') continue;
        if (equipBox.left >= p.left && equipBox.right <= p.right + 40 * u &&
            equipBox.cy >= p.top && equipBox.cy <= p.bottom + 15 * u) {
          if (!panel || p.height > panel.height) panel = p;
        }
      }

      const targetClips = Math.max(0, clipDepths.length - 1);
      pendingSettingsSpec = {
        equipBox, entry, fontSize, rowStep, cbOuter, cbCx, panel, alpha, now, targetClips,
      };
      if (clipDepths.length <= targetClips) {
        flushUnclippedOverlays(ctx);
      }
    };

    const handleLabelObserved = (ctx, trimmed, box, fontSize, now) => {
      if (hideOtherByText.has(trimmed)) {
        if (!Number.isFinite(ctx.globalAlpha) || ctx.globalAlpha > 0.05) {
          canvasHooks.wakePanelHooks(now);
        }
        lastHideOtherBox = { ...box, time: now };
        return;
      }
      const equipEntry = equipDropsByText.get(trimmed);
      if (equipEntry) {
        if (!Number.isFinite(ctx.globalAlpha) || ctx.globalAlpha > 0.05) {
          canvasHooks.wakePanelHooks(now);
        }
        queueExtendedSettings(ctx, box, equipEntry, fontSize, now);
        return;
      }
      const talentLang = talentTitleToLang.get(trimmed);
      if (talentLang) {
        if (!readAuthoritativeClientLang()) {
          activeLang = talentLang;
          observedPanelLang = true;
        }
        syncAuthoritativeLanguage();
        let redPanel = null;
        for (let i = recentPanels.length - 1; i >= 0; --i) {
          const p = recentPanels[i];
          if (now - p.time > 60) break;
          if (p.kind !== 'red') continue;
          if (box.cx >= p.left && box.cx <= p.right && box.cy >= p.top && box.cy <= p.top + Math.max(90, p.height * 0.25)) {
            if (!redPanel || p.width * p.height > redPanel.width * redPanel.height) redPanel = p;
          }
        }
        if (redPanel) {
          canvasHooks.wakePanelHooks(now);
          lastTalentsTitleAt = now;
          lastTalentsPanel = redPanel;
          let closeBtn = null;
          for (let i = recentSmallSquares.length - 1; i >= 0; --i) {
            const sq = recentSmallSquares[i];
            if (now - sq.time > 60) break;
            if ((isCloseButtonColor(sq.strokeStyle) || isCloseButtonColor(sq.fillStyle)) &&
                isTopRightCloseBtn(sq, redPanel)) {
              closeBtn = sq;
              break;
            }
          }
          if (closeBtn) {
            lastTalentsCloseBtn = {
              ...closeBtn,
              panelRight: redPanel.right,
              panelTop: redPanel.top,
              panelWidth: redPanel.width,
            };
          }
          const cachedCloseBtn = matchesCachedCloseBtn(lastTalentsCloseBtn, redPanel)
            ? lastTalentsCloseBtn
            : null;
          const targetClips = Math.max(0, clipDepths.length - 1);
          pendingTalentsSpec = {
            panel: redPanel,
            closeBtn,
            cachedCloseBtn,
            closeBtnReady: Boolean(closeBtn),
            now,
            targetClips,
          };
          if (clipDepths.length === 0 && closeBtn) {
            flushUnclippedOverlays(ctx);
          }
        } else if (!canvasHooks.getStats().panelMode &&
                   (!Number.isFinite(ctx.globalAlpha) || ctx.globalAlpha > 0.05) &&
                   fontSize >= 18 &&
                   box.top >= 0 && box.bottom <= (ctx.canvas?.height || 1e9)) {
          // Only wake panel hooks when Talents opened without a preceding UI click
          // (never re-wake on a closed/hidden label when panelMode is already active).
          canvasHooks.wakePanelHooks(now);
        }
      }
    };

    const fastTrim = (raw) => {
      if (typeof raw !== 'string') raw = String(raw ?? '');
      const len = raw.length;
      if (len === 0) return '';
      return (raw.charCodeAt(0) <= 32 || raw.charCodeAt(len - 1) <= 32) ? raw.trim() : raw;
    };

    canvasHooks.callbacks.extSave = () => {
      if (!reentrant) ++saveDepth;
    };
    canvasHooks.callbacks.extClip = () => {
      if (!reentrant) clipDepths.push(saveDepth);
    };
    canvasHooks.callbacks.extRestore = (ctx) => {
      if (reentrant) return;
      saveDepth = Math.max(0, saveDepth - 1);
      while (clipDepths.length > 0 && clipDepths[clipDepths.length - 1] > saveDepth) {
        clipDepths.pop();
      }
      if (pendingSettingsSpec || pendingTalentsSpec) {
        flushUnclippedOverlays(ctx);
      }
    };
    canvasHooks.callbacks.extFillRect = (ctx, x, y, w, h, style) => {
      if (reentrant) return;
      const tag = classifyExtStyle(style);
      if (tag !== 0) {
        const box = sharedCanvasPath.projectRect(ctx, x, y, w, h);
        if (box) recordFilledBounds(ctx, box, tag);
      }
    };
    canvasHooks.callbacks.extStrokeRect = (ctx, x, y, w, h, style) => {
      if (reentrant) return;
      const tag = classifyExtStyle(style);
      if (tag !== 0) {
        const box = sharedCanvasPath.projectRect(ctx, x, y, w, h);
        if (box) recordStrokedBounds(ctx, box, tag);
      }
    };
    canvasHooks.callbacks.extFill = (ctx, style) => {
      if (reentrant) return;
      const tag = classifyExtStyle(style);
      if (tag !== 0) {
        const box = sharedCanvasPath.projectCurrent(ctx);
        if (box) recordFilledBounds(ctx, box, tag);
      }
    };
    canvasHooks.callbacks.extStroke = (ctx, style) => {
      if (reentrant) return;
      const tag = classifyExtStyle(style);
      if (tag !== 0) {
        const box = sharedCanvasPath.projectCurrent(ctx);
        if (box) recordStrokedBounds(ctx, box, tag);
      }
    };
    canvasHooks.callbacks.extFillTextMain = (ctx, text, x, y) => {
      if (reentrant || !canvasHooks.isPanelMode()) return;
      const trimmed = fastTrim(text);
      if (!trimmed) return;
      if (!hideOtherByText.has(trimmed) && !equipDropsByText.has(trimmed) &&
          !talentTitleToLang.has(trimmed)) {
        return;
      }
      if (Number.isFinite(ctx.globalAlpha) && ctx.globalAlpha <= 0.05) return;
      const fontSize = parseFontSize(ctx.font);
      const box = measureBox(ctx, trimmed, x, y, fontSize);
      handleLabelObserved(ctx, trimmed, box, fontSize * box.scaleY, performance.now());
    };
    canvasHooks.callbacks.extFillTextOff = (ctx, text, x, y) => {
      if (reentrant) return;
      const trimmed = fastTrim(text);
      if (!trimmed) return;
      if (!hideOtherByText.has(trimmed) && !equipDropsByText.has(trimmed) &&
          !talentTitleToLang.has(trimmed)) {
        return;
      }
      const fontSize = parseFontSize(ctx.font);
      const box = measureBox(ctx, trimmed, x, y, fontSize);
      let list = offscreenTags.get(ctx.canvas);
      if (!list) {
        list = [];
        offscreenTags.set(ctx.canvas, list);
      }
      canvasHooks.markOffscreen(ctx.canvas);
      if (ctx.canvas.width <= 320 && ctx.canvas.height <= 80) list.length = 0;
      list.push({ text: trimmed, left: box.left, top: box.top, right: box.right, bottom: box.bottom, cx: box.cx, cy: box.cy, fontSize: fontSize * box.scaleY });
      if (list.length > 32) list.shift();
    };
    canvasHooks.callbacks.clearMain.push(() => {
      recentPanels.length = 0;
      recentSmallSquares.length = 0;
      pendingSettingsSpec = null;
      pendingTalentsSpec = null;
      saveDepth = 0;
      clipDepths.length = 0;
    });
    canvasHooks.callbacks.resetPanelState.push(() => {
      saveDepth = 0;
      clipDepths.length = 0;
    });
    canvasHooks.callbacks.clearOff.push((ctx, x, y, w, h) => {
      if (w >= ctx.canvas.width * 0.9 && h >= ctx.canvas.height * 0.9) {
        offscreenTags.delete(ctx.canvas);
      }
    });
    canvasHooks.callbacks.extDrawImageMain = (ctx, source, sx, sy, sw, sh, dx, dy, dw, dh) => {
      if (reentrant || !canvasHooks.isPanelMode()) return;
      const list = offscreenTags.get(source);
      if (!list || list.length === 0) return;
      let m = null;
      let rx = 0;
      let ry = 0;
      let scaleY = 1;
      let now = 0;
      for (let i = 0; i < list.length; ++i) {
        const item = list[i];
        if (item.cx < sx - 4 || item.cx > sx + sw + 4 || item.cy < sy - 4 || item.cy > sy + sh + 4) continue;
        if (m === null) {
          m = getMatrix(ctx);
          rx = dw / sw;
          ry = dh / sh;
          scaleY = Math.max(0.01, Math.hypot(m.c, m.d));
          now = performance.now();
        }
        const p0 = transformPt(m, dx + (item.left - sx) * rx, dy + (item.top - sy) * ry);
        const p1 = transformPt(m, dx + (item.right - sx) * rx, dy + (item.bottom - sy) * ry);
        const box = {
          left: Math.min(p0.x, p1.x),
          right: Math.max(p0.x, p1.x),
          top: Math.min(p0.y, p1.y),
          bottom: Math.max(p0.y, p1.y),
        };
        box.width = box.right - box.left;
        box.height = box.bottom - box.top;
        box.cx = (box.left + box.right) / 2;
        box.cy = (box.top + box.bottom) / 2;
        handleLabelObserved(ctx, item.text, box, item.fontSize * ry * scaleY, now);
      }
    };

    // Fallback draw if Talents title was seen and its X close button wasn't caught by stroke().
    const origPre = runtime.preMainLoop;
    runtime.preMainLoop = function (...args) {
      const worldActive = runtime.HEAPU8 && runtime.HEAPU8.length > 5440332 ? runtime.HEAPU8[5440332] : 0;
      const worldEntered = worldActive && !lastWorldActiveForLang;
      lastWorldActiveForLang = worldActive;
      syncAuthoritativeLanguage(Boolean(worldEntered));
      if (pendingTalentsSpec || lastTalentsPanel) {
        const now = performance.now();
        if (pendingTalentsSpec && now - pendingTalentsSpec.now <= 80) {
          const ctx = document.getElementById('canvas')?.getContext?.('2d');
          if (ctx) flushUnclippedOverlays(ctx, true);
        } else if (lastTalentsPanel && now - lastTalentsTitleAt <= 80 && now - talentsButtonsDrawnFrameAt >= 12) {
          const ctx = document.getElementById('canvas')?.getContext?.('2d');
          if (ctx) {
            const cb = matchesCachedCloseBtn(lastTalentsCloseBtn, lastTalentsPanel) ? lastTalentsCloseBtn : null;
            drawTalentPresetButtons(ctx, lastTalentsPanel, cb, now);
          }
        }
      }
      return origPre?.apply(this, args);
    };

    const eventPoint = (event) => (
      sharedEventToCanvasPoint(document.getElementById('canvas'), event)
    );

    const hitRect = (rect, x, y, pad = 0) => {
      if (!rect || performance.now() - rect.time > 450) return false;
      return x >= rect.left - pad && x <= rect.right + pad &&
        y >= rect.top - pad && y <= rect.bottom + pad;
    };

    const hitSettingsRow = (x, y, touch = false) => {
      const now = performance.now();
      for (const row of settingsRows) {
        if (now - row.time > 450) continue;
        const padX = touch ? Math.max(8, (row.bottom - row.top) * 0.25) : 0;
        const padY = touch ? Math.max(6, (row.bottom - row.top) * 0.2) : 0;
        if (x >= row.left - padX && x <= row.right + padX &&
            y >= row.top - padY && y <= row.bottom + padY) return row;
      }
      return null;
    };

    const hitTalentBtn = (x, y, touch) => {
      const now = performance.now();
      for (const btn of talentButtons) {
        if (now - btn.time > 450) continue;
        const pad = touch ? Math.max(8, (btn.right - btn.left) * 0.25) : 3;
        if (x >= btn.left - pad && x <= btn.right + pad && y >= btn.top - pad && y <= btn.bottom + pad) {
          return btn;
        }
      }
      return null;
    };

    const inAnyOverlay = (x, y, touch = false) => {
      const pad = touch ? 12 : 2;
      return hitRect(talentColumnRect, x, y, pad) || hitRect(settingsExtRect, x, y, pad);
    };

    const clearNativeHover = (canvas) => {
      if (!canvas || dispatchingSynthetic || typeof MouseEvent === 'undefined') return;
      dispatchingSynthetic = true;
      try {
        canvas.dispatchEvent(new MouseEvent('mousemove', {
          bubbles: true,
          cancelable: true,
          clientX: -9999,
          clientY: -9999,
        }));
      } catch {
        // Ignore synthetic event errors in minimal test stubs.
      } finally {
        dispatchingSynthetic = false;
      }
    };

    const stopAll = (event) => {
      event.preventDefault?.();
      event.stopPropagation?.();
      event.stopImmediatePropagation?.();
    };

    const clearLongPress = () => {
      if (longPressTimer !== null) {
        window.clearTimeout(longPressTimer);
        longPressTimer = null;
      }
      longPressSlot = -1;
    };

    const onMove = (event) => {
      if (dispatchingSynthetic) return;
      if (!canvasHooks.isPanelMode() && !pressedInOverlay && !wasInOverlay && !cursorForced && longPressSlot < 0) {
        return;
      }
      const pt = eventPoint(event);
      if (!pt) {
        pointerOnCanvas = false;
        wasInOverlay = false;
        return;
      }
      pointerOnCanvas = true;
      pointerX = pt.x;
      pointerY = pt.y;
      const touch = event.type === 'touchmove' || event.pointerType === 'touch';
      if (touch && longPressSlot >= 0) {
        const currentBtn = hitTalentBtn(pt.x, pt.y, true);
        if (!currentBtn || currentBtn.slot !== longPressSlot) {
          clearLongPress();
        }
      }
      const inOverlay = inAnyOverlay(pt.x, pt.y, touch);
      const overInteractive = Boolean(hitSettingsRow(pt.x, pt.y, touch) || hitTalentBtn(pt.x, pt.y, touch));
      if (pt.canvas.style) {
        if (overInteractive) {
          pt.canvas.style.cursor = 'pointer';
          cursorForced = true;
        } else if (cursorForced) {
          if (pt.canvas.style.cursor === 'pointer') pt.canvas.style.cursor = 'default';
          cursorForced = false;
        }
      }
      if (inOverlay || pressedInOverlay) {
        if (!wasInOverlay) {
          wasInOverlay = true;
          clearNativeHover(pt.canvas);
        }
        stopAll(event);
      } else {
        wasInOverlay = false;
      }
    };

    let lastTouchDownAt = 0;
    let lastPointerDownAt = 0;
    let lastPointerDownType = '';
    let lastDownX = -1e9;
    let lastDownY = -1e9;

    const onPress = (event) => {
      if (dispatchingSynthetic) return;
      if (!canvasHooks.isPanelMode() && !pressedInOverlay && longPressSlot < 0) return;
      const pt = eventPoint(event);
      if (!pt) return;
      const now = performance.now();
      const touch = event.type === 'touchstart' || event.type === 'touchend' ||
        event.type === 'touchcancel' || event.pointerType === 'touch';
      const recentTouch = now - lastTouchDownAt <= 500 ||
        (lastPointerDownType === 'touch' && now - lastPointerDownAt <= 500);
      const useTouchHitbox = touch ||
        (recentTouch && (event.type === 'mousedown' || event.type === 'mouseup' || event.type === 'click'));
      const row = hitSettingsRow(pt.x, pt.y, useTouchHitbox);
      const btn = !row ? hitTalentBtn(pt.x, pt.y, useTouchHitbox) : null;
      const inOverlay = Boolean(row || btn || inAnyOverlay(pt.x, pt.y, useTouchHitbox));
      const isUp = event.type === 'pointerup' || event.type === 'mouseup' ||
        event.type === 'touchend' || event.type === 'touchcancel' ||
        event.type === 'pointercancel' || event.type === 'click';

      if (!inOverlay) {
        if (pressedInOverlay && isUp) {
          pressedInOverlay = false;
          clearLongPress();
          stopAll(event);
        }
        return;
      }

      if (event.type === 'wheel' || event.type === 'dblclick' || event.type === 'contextmenu') {
        stopAll(event);
        return;
      }

      const isDown = event.type === 'pointerdown' || event.type === 'touchstart' || event.type === 'mousedown';
      if (isDown) {
        pressedInOverlay = true;
        clearNativeHover(pt.canvas);
      } else if (isUp) {
        pressedInOverlay = false;
      }

      const nearLastDown = Math.hypot(pt.x - lastDownX, pt.y - lastDownY) <= 48;
      const acceptDown = () => {
        if (event.type === 'pointerdown') {
          const dup = touch && nearLastDown && now - lastTouchDownAt <= 80;
          lastPointerDownAt = now;
          lastPointerDownType = event.pointerType || 'mouse';
          lastDownX = pt.x;
          lastDownY = pt.y;
          return !dup;
        }
        if (event.type === 'touchstart') {
          const dup = lastPointerDownType === 'touch' && nearLastDown && now - lastPointerDownAt <= 80;
          lastTouchDownAt = now;
          lastDownX = pt.x;
          lastDownY = pt.y;
          return !dup;
        }
        if (event.type === 'mousedown') {
          if (now - lastPointerDownAt <= 500 || now - lastTouchDownAt <= 500) return false;
          lastPointerDownAt = now;
          lastPointerDownType = 'mouse';
          lastDownX = pt.x;
          lastDownY = pt.y;
          return true;
        }
        return false;
      };

      if (row) {
        if (isDown && acceptDown()) {
          lastClickAt = now;
          if (row.key === 'autoSwitchTalents') {
            void updatePreferences({ autoSwitchTalents: !prefsState.autoSwitchTalents });
          } else if (row.key === 'hideLowRarityDrops') {
            void updatePreferences({ hideLowRarityDrops: !prefsState.hideLowRarityDrops });
          }
        }
        stopAll(event);
        return;
      }

      if (btn) {
        const isRightClick = event.button === 2;
        if (isDown) {
          if (!acceptDown()) {
            stopAll(event);
            return;
          }
          lastClickAt = now;
          if (isRightClick) {
            clearLongPress();
            void mutateTalentPreset(event.altKey ? 'delete' : 'save', btn.slot);
          } else if (touch) {
            clearLongPress();
            longPressTriggered = false;
            longPressSlot = btn.slot;
            longPressTimer = window.setTimeout(() => {
              longPressTimer = null;
              longPressTriggered = true;
              void mutateTalentPreset('save', btn.slot);
            }, 500);
          } else {
            const info = presetsState.slots[btn.slot];
            if (event.shiftKey || !info?.saved) {
              void mutateTalentPreset('save', btn.slot);
            } else {
              void mutateTalentPreset('load', btn.slot);
            }
          }
        } else if ((event.type === 'pointerup' || event.type === 'touchend') && touch) {
          const slot = longPressSlot;
          const fired = longPressTriggered;
          clearLongPress();
          if (!fired && slot === btn.slot) {
            const info = presetsState.slots[btn.slot];
            void mutateTalentPreset(info?.saved ? 'load' : 'save', btn.slot);
          }
        } else if (event.type === 'pointercancel' || event.type === 'touchcancel') {
          clearLongPress();
        }
      }
      stopAll(event);
    };

    if (typeof window.addEventListener === 'function') {
      for (const type of ['pointermove', 'mousemove', 'touchmove']) {
        window.addEventListener(type, onMove, { capture: true, passive: false });
      }
      for (const type of [
        'pointerdown', 'pointerup', 'pointercancel',
        'mousedown', 'mouseup', 'click', 'dblclick', 'contextmenu', 'wheel',
        'touchstart', 'touchend', 'touchcancel',
      ]) {
        window.addEventListener(type, onPress, { capture: true, passive: false });
      }
      let keyOHeld = false;
      let keyOUsedCombo = false;
      let keyLHeld = false;
      let keyKHeld = false;
      const isTextInputFocused = (event) => {
        const el = event?.target || document?.activeElement;
        if (!el) return false;
        const tag = String(el.tagName || '').toUpperCase();
        return tag === 'INPUT' || tag === 'TEXTAREA' || tag === 'SELECT' || Boolean(el.isContentEditable);
      };
      // Native florr.io loadout digit mapping: 1..9 -> 0..8, 0 -> 9.
      // Combined with L -> slots 0..9; combined with K -> slots 10..19.
      const digitOffset = (event) => {
        const code = String(event?.code || '');
        if (code.startsWith('Digit') && code.length === 6) {
          const n = Number(code[5]);
          if (n >= 1 && n <= 9) return n - 1;
          if (n === 0) return 9;
        }
        if (code.startsWith('Numpad') && code.length === 7) {
          const n = Number(code[6]);
          if (n >= 1 && n <= 9) return n - 1;
          if (n === 0) return 9;
        }
        return -1;
      };
      const ensurePrefsLoaded = async () => {
        const token = readToken();
        if (!token) return false;
        if (prefsSyncedToken !== token) {
          await syncPreferences(true);
        }
        return prefsState.autoSwitchTalents;
      };
      const resetHeldLoadoutKeys = () => {
        keyOHeld = false;
        keyOUsedCombo = false;
        keyLHeld = false;
        keyKHeld = false;
      };
      window.addEventListener('keydown', (event) => {
        if (event.ctrlKey || event.metaKey || event.altKey || isTextInputFocused(event)) return;
        const code = String(event.code || '');
        if (code === 'KeyO') {
          if (!event.repeat) {
            keyOHeld = true;
            keyOUsedCombo = false;
          }
          return;
        }
        if (code === 'KeyL') {
          keyLHeld = true;
          return;
        }
        if (code === 'KeyK') {
          keyKHeld = true;
          return;
        }
        const offset = digitOffset(event);
        if (offset >= 0 && !event.repeat) {
          if (keyOHeld) {
            keyOUsedCombo = true;
            const slot = keyKHeld ? 10 + offset : offset;
            void ensurePrefsLoaded().then((enabled) => {
              if (enabled) void mutateTalentPreset('save', slot);
            });
          } else if (keyLHeld || keyKHeld) {
            const slot = keyKHeld ? 10 + offset : offset;
            if (event.shiftKey) {
              // Native L+Shift+Number / K+Shift+Number explicitly saves the loadout.
              void ensurePrefsLoaded().then((enabled) => {
                if (enabled) void mutateTalentPreset('save', slot);
              });
            } else {
              void ensurePrefsLoaded().then((enabled) => {
                if (!enabled) return;
                presetsState.activeSlot = presetsState.slots[slot]?.saved ? slot : -1;
                window.setTimeout(() => { void syncTalentPresets(true); }, 180);
              });
            }
          }
        }
      }, { capture: true });
      window.addEventListener('keyup', (event) => {
        const code = String(event.code || '');
        if (code === 'KeyO') {
          const triggerCurrent = keyOHeld && !keyOUsedCombo;
          keyOHeld = false;
          keyOUsedCombo = false;
          if (triggerCurrent && !isTextInputFocused(event)) {
            void ensurePrefsLoaded().then((enabled) => {
              if (enabled) void mutateTalentPreset('save-current', 0);
            });
          }
        } else if (code === 'KeyL') {
          keyLHeld = false;
        } else if (code === 'KeyK') {
          keyKHeld = false;
        }
      }, { capture: true });
      window.addEventListener('blur', resetHeldLoadoutKeys);
      if (typeof document?.addEventListener === 'function') {
        document.addEventListener('visibilitychange', () => {
          if (document.hidden) resetHeldLoadoutKeys();
        });
      }
    }

    Object.defineProperty(window, '__worldExtendedUi', {
      value: Object.freeze({
        getPreferences: () => ({ ...prefsState }),
        setPreferences: (patch) => updatePreferences(patch),
        refreshPreferences: () => syncPreferences(true),
        getTalentPresets: () => ({ activeSlot: presetsState.activeSlot, slots: presetsState.slots.map((s) => ({ ...s })) }),
        mutateTalentPreset: (action, slot) => mutateTalentPreset(action, Number(slot)),
        refreshTalentPresets: () => syncTalentPresets(true),
        getSettingsRows: () => settingsRows.map((r) => ({ ...r })),
        getTalentButtons: () => talentButtons.map((b) => ({ ...b })),
      }),
      configurable: false,
    });
  }
  installExtendedSettingsAndTalentPresets();
  const corruptionDescriptions = Object.freeze({
    'i18n/zh_CN/petals.txt': '仅唯一（Unique）稀有度可腐化周围花朵并允许之间互相 PvP；其他稀有度不可开启 PvP。',
    'i18n/zh_TW/petals.txt': '僅唯一（Unique）稀有度可腐化周圍花朵並允許之間互相 PvP；其他稀有度不可開啟 PvP。',
    'i18n/en_US/petals.txt': 'Only Unique rarity corrupts nearby flowers and enables mutual PvP; other rarities do not enable PvP.',
    'i18n/ja_JP/petals.txt': 'ユニーク（Unique）レア度のみ周囲の花を汚染し相互PvPを有効にします。他のレア度ではPvPは有効になりません。',
    'i18n/pt_BR/petals.txt': 'Apenas a raridade Unique corrompe flores próximas e habilita PvP mútuo; outras raridades não habilitam PvP.',
    'i18n/ru_RU/petals.txt': 'Только уникальная (Unique) редкость оскверняет ближайшие цветы и включает взаимный PvP; остальные редкости PvP не включают.',
    'i18n/vi_VN/petals.txt': 'Chỉ độ hiếm Unique mới làm tha hóa các bông hoa xung quanh và bật PvP lẫn nhau; các độ hiếm khác không bật PvP.',
  });
  function encodeUtf8(text) {
    const out = [];
    for (let i = 0; i < text.length; ++i) {
      const code = text.codePointAt(i);
      if (code > 0xffff) ++i;
      if (code < 0x80) {
        out.push(code);
      } else if (code < 0x800) {
        out.push(0xc0 | (code >> 6), 0x80 | (code & 0x3f));
      } else if (code < 0x10000) {
        out.push(0xe0 | (code >> 12), 0x80 | ((code >> 6) & 0x3f), 0x80 | (code & 0x3f));
      } else {
        out.push(
          0xf0 | (code >> 18),
          0x80 | ((code >> 12) & 0x3f),
          0x80 | ((code >> 6) & 0x3f),
          0x80 | (code & 0x3f),
        );
      }
    }
    return new Uint8Array(out);
  }
  function findSubarray(haystack, needle) {
    outer: for (let i = 0; i <= haystack.length - needle.length; ++i) {
      for (let j = 0; j < needle.length; ++j) {
        if (haystack[i + j] !== needle[j]) continue outer;
      }
      return i;
    }
    return -1;
  }
  // Build 52618cae. Embedded assets live in a 272-entry table at 4418320 with
  // 16-byte records { pathPtr, pathLen, contentPtr, contentLen }. Update the
  // corruption petal description before static constructors (Of) parse i18n,
  // and point Corruption's tooltip vtable slot (4537632: f2612, table 16682) to
  // f1729 (table 1863, calls base f558 only) to drop its unused attribute lines.
  function patchCorruptionDescriptions() {
    if (!runtime.HEAPU8 || !runtime.HEAPU32) return;
    const corruptionTooltipSlot = 4537632 >>> 2;
    if (runtime.HEAPU32.length > corruptionTooltipSlot &&
        runtime.HEAPU32[corruptionTooltipSlot] === 16682) {
      runtime.HEAPU32[corruptionTooltipSlot] = 1863;
    }
    const allocate = runtime.asm?.Qf;
    if (typeof allocate !== 'function') return;
    const tableStart = 4418320;
    const entryCount = 272;
    if (runtime.HEAPU8.length < tableStart + entryCount * 16) return;
    const key = encodeUtf8('Petals/corruption/Description=');
    for (let index = 0; index < entryCount; ++index) {
      const words = runtime.HEAPU32;
      const bytes = runtime.HEAPU8;
      const entry = (tableStart + index * 16) >>> 2;
      const pathPtr = words[entry];
      const pathLen = words[entry + 1];
      if (!pathPtr || pathLen === 0 || pathLen > 64 || pathPtr + pathLen > bytes.length) continue;
      let assetPath = '';
      for (let i = 0; i < pathLen; ++i) assetPath += String.fromCharCode(bytes[pathPtr + i]);
      const replacementText = corruptionDescriptions[assetPath];
      if (!replacementText) continue;
      const contentPtr = words[entry + 2];
      const contentLen = words[entry + 3];
      if (!contentPtr || !contentLen || contentPtr + contentLen > bytes.length) continue;
      const content = bytes.subarray(contentPtr, contentPtr + contentLen);
      const start = findSubarray(content, key);
      if (start < 0) continue;
      const valueStart = start + key.length;
      let valueEnd = valueStart;
      while (valueEnd < content.length && content[valueEnd] !== 10 && content[valueEnd] !== 13) {
        ++valueEnd;
      }
      const replacement = encodeUtf8(replacementText);
      const updated = new Uint8Array(content.length - (valueEnd - valueStart) + replacement.length);
      updated.set(content.subarray(0, valueStart), 0);
      updated.set(replacement, valueStart);
      updated.set(content.subarray(valueEnd), valueStart + replacement.length);
      const targetPtr = allocate(updated.length);
      if (!targetPtr) continue;
      // Re-read heap views after allocation in case Wasm memory grew.
      runtime.HEAPU8.set(updated, targetPtr);
      runtime.HEAPU32[entry + 2] = targetPtr;
      runtime.HEAPU32[entry + 3] = updated.length;
    }
  }
  window.__worldInstallCatalog?.(runtime);
  const existingPreRun = runtime.preRun;
  runtime.preRun = [
    ...(typeof existingPreRun === 'function'
      ? [existingPreRun]
      : Array.isArray(existingPreRun)
        ? existingPreRun
        : []),
    patchCorruptionDescriptions,
  ];
  // Build 52618cae. The icon's copied type (+18) lags equipment by one frame.
  // Read the same followed player and unlocked row as the native f885 getter.
  function syncPassiveMimics() {
    const { HEAPU8: bytes, HEAPU32: words, HEAPF32: floats } = runtime;
    if (!bytes || !words || !floats || !bytes[5440332] || !words[5440920 >>> 2]) return;
    const view = words[words[5440928 >>> 2] >>> 2];
    const entity = view && words[(view + 12) >>> 2];
    const player = entity && words[(entity + 68) >>> 2];
    if (!player) return;

    // The highest unlocked extra slot is encoded in talent bits 7 through 11.
    const extraSlots = (bytes[player + 33] >> 7) | ((bytes[player + 34] & 15) << 1);
    const rowSize = 5 + (32 - Math.clz32(extraSlots));
    const equipment = player + 52;
    const count = words[5189044 >>> 2];
    let widget = words[5189052 >>> 2];
    for (let index = 0; index < count; ++index, widget += 384) {
      if (bytes[widget] !== 93) continue;
      // f2195 uses the destination slot while the icon is changing rows.
      const slot = words[(widget + (bytes[widget + 376] === 6 ? 328 : 4)) >>> 2];
      if (slot >= rowSize || bytes[equipment + 2 * slot] !== 93) continue;
      const source = bytes[equipment + 2 * (slot === 0 ? rowSize - 1 : slot - 1)];
      // Corruption (80) is passive but cannot be copied.
      if (source && source !== 80 && bytes[5716260 + 40 * source]) {
        // f2237 eases increases but clamps down to the server value immediately.
        // Start passive copies at ready so disabled slots still clamp to zero.
        floats[(widget + 304) >>> 2] = 1;
      }
    }
  }
  // Build 52618cae. Synchronize server-configured shop rarity base prices
  // (f64[10] at 444272, indices 4..7), per-petal price multipliers
  // (f32 at 5716272 + type * 40, initialized once when u8[5721016] becomes 1),
  // and crafting success probabilities (f64[8] at 444544, read by f7033)
  // directly into native WASM memory so the original Shop & Craft UIs display
  // custom prices, craft probabilities, and 100% Super Blood Sacrifice natively.
  const syncShopPricing = (() => {
    const RARITY_BASE_ADDR = 444272;
    const CRAFT_CHANCES_ADDR = 444544;
    const CRAFT_STATE_PTR_ADDR = 5634180;
    const CRAFT_SELECTED_FALLBACK_ADDR = 5634568;
    const SACRIFICE_PETAL_TYPE = 108;
    const SUPER_RARITY_INDEX = 7;
    const PETAL_PRICE_BASE_ADDR = 5716272;
    const PETAL_PRICE_STRIDE = 40;
    const PETAL_PRICE_INIT_FLAG = 5721016;
    const PETAL_MAX_TYPE = 118;
    const WORLD_ACTIVE_ADDR = 5440332;
    const WORLD_SINGLETON_PTR_ADDR = 5440336 + 1396;
    const SINGLETON_OFFERS_OFFSET = 20;
    const SINGLETON_OFFERS_LEN = 30;
    const REFRESH_INTERVAL_MS = 20000;
    const FAILURE_BASE_RETRY_MS = 2000;
    const FAILURE_MAX_RETRY_MS = 15000;
    const FOCUS_MIN_GAP_MS = 5000;
    const DEFAULT_CRAFT_CHANCES = [0.64, 0.32, 0.16, 0.08, 0.04, 0.02, 0.01, 0.001];

    let originalBasePrices = null;
    let originalPetalMultipliers = null;
    let originalCraftChances = null;
    let latestData = null;
    let appliedVersion = '';
    let appliedBuffer = null;
    let shopTablePtr = 0;
    let inFlight = false;
    let disabled = false;
    let lastSuccessAt = 0;
    let lastAttemptAt = 0;
    let consecutiveFailures = 0;
    let lastOffersHash = 0;
    let hasOffersHash = false;
    let prevWorldActive = 0;
    let prevPriceInitFlag = 0;

    const DEFAULT_SHOP_BASE_PRICES = [1, 2, 5, 10, 20, 400, 12000, 600000, 30000000, 100000000];
    const SHOP_RARITY_COUNT = 10;

    const snapshotOriginals = (floats, doubles) => {
      if (!originalBasePrices) {
        originalBasePrices = [];
        for (let r = 0; r < SHOP_RARITY_COUNT; ++r) {
          const v = doubles[(RARITY_BASE_ADDR + r * 8) >>> 3];
          originalBasePrices.push(Number.isFinite(v) && v > 0 ? v : DEFAULT_SHOP_BASE_PRICES[r]);
        }
      }
      if (!originalPetalMultipliers) {
        originalPetalMultipliers = new Float32Array(PETAL_MAX_TYPE + 1);
        for (let type = 1; type <= PETAL_MAX_TYPE; ++type) {
          originalPetalMultipliers[type] =
            floats[(PETAL_PRICE_BASE_ADDR + type * PETAL_PRICE_STRIDE) >>> 2];
        }
      }
      if (!originalCraftChances) {
        originalCraftChances = [];
        for (let i = 0; i < 8; ++i) {
          const val = doubles[(CRAFT_CHANCES_ADDR + i * 8) >>> 3];
          originalCraftChances.push(Number.isFinite(val) && val > 0 ? val : DEFAULT_CRAFT_CHANCES[i]);
        }
      }
    };

    const syncCraftChanceTable = () => {
      const { HEAPU8: bytes, HEAPU32: words, HEAPF64: doubles } = runtime;
      if (!bytes || !words || !doubles || bytes.length <= CRAFT_SELECTED_FALLBACK_ADDR + 2) return;
      if (!originalCraftChances) {
        originalCraftChances = [];
        for (let i = 0; i < 8; ++i) {
          const val = doubles[(CRAFT_CHANCES_ADDR + i * 8) >>> 3];
          originalCraftChances.push(Number.isFinite(val) && val > 0 ? val : DEFAULT_CRAFT_CHANCES[i]);
        }
      }
      const chances =
        Array.isArray(latestData?.craftChances) && latestData.craftChances.length === 8
          ? latestData.craftChances
          : originalCraftChances;
      for (let i = 0; i < 7; ++i) {
        const val = Number(chances[i]);
        if (Number.isFinite(val) && val >= 0 && val <= 1) {
          doubles[(CRAFT_CHANCES_ADDR + i * 8) >>> 3] = val;
        }
      }
      const craftPtr = words[CRAFT_STATE_PTR_ADDR >>> 2];
      const selAddr =
        craftPtr > 0 && craftPtr + 26 <= bytes.length
          ? craftPtr + 24
          : CRAFT_SELECTED_FALLBACK_ADDR;
      const selType = bytes[selAddr];
      const selRarity = bytes[selAddr + 1];
      const baseSuperChance = Number(chances[SUPER_RARITY_INDEX]);
      const normalSuper =
        Number.isFinite(baseSuperChance) && baseSuperChance >= 0 && baseSuperChance <= 1
          ? baseSuperChance
          : DEFAULT_CRAFT_CHANCES[SUPER_RARITY_INDEX];
      doubles[(CRAFT_CHANCES_ADDR + SUPER_RARITY_INDEX * 8) >>> 3] =
        selType === SACRIFICE_PETAL_TYPE && selRarity === SUPER_RARITY_INDEX ? 1.0 : normalSuper;
    };

    const applyIfReady = () => {
      let { HEAPU8: bytes, HEAPU32: words, HEAPF32: floats, HEAPF64: doubles } = runtime;
      if (!bytes || !floats || !doubles || !latestData) return;
      if (bytes.length <= PETAL_PRICE_INIT_FLAG || bytes[PETAL_PRICE_INIT_FLAG] === 0) return;
      const tableGlobal = runtime.asm && runtime.asm.__world_shop_table_ptr;
      const hasTableGlobal =
        typeof tableGlobal === 'object' && tableGlobal !== null && 'value' in tableGlobal;
      let needsReapply = appliedVersion !== latestData.version || appliedBuffer !== bytes.buffer;
      if (!needsReapply && hasTableGlobal && Number(tableGlobal.value) === 0 && typeof runtime.asm?.Qf === 'function') {
        needsReapply = true;
      }
      if (!needsReapply && latestData.petalMultipliers &&
          Object.prototype.hasOwnProperty.call(latestData.petalMultipliers, String(SACRIFICE_PETAL_TYPE))) {
        const expectedSac = Math.fround(Number(latestData.petalMultipliers[String(SACRIFICE_PETAL_TYPE)]));
        const actualSac = floats[(PETAL_PRICE_BASE_ADDR + SACRIFICE_PETAL_TYPE * PETAL_PRICE_STRIDE) >>> 2];
        if (Number.isFinite(expectedSac) && expectedSac >= 0 && actualSac !== expectedSac) {
          needsReapply = true;
        }
      }
      if (!needsReapply) return;
      if (hasTableGlobal && typeof runtime.asm?.Qf === 'function') {
        if (!shopTablePtr) {
          shopTablePtr = runtime.asm.Qf((PETAL_MAX_TYPE + 1) * SHOP_RARITY_COUNT * 4) >>> 0;
          // Re-read heap views in case malloc triggered memory.grow.
          ({ HEAPU8: bytes, HEAPU32: words, HEAPF32: floats, HEAPF64: doubles } = runtime);
        }
        if (shopTablePtr) {
          tableGlobal.value = shopTablePtr;
        }
      }
      snapshotOriginals(floats, doubles);
      const bases10 =
        Array.isArray(latestData.allRarityBasePrices) && latestData.allRarityBasePrices.length === SHOP_RARITY_COUNT
          ? latestData.allRarityBasePrices
          : Array.isArray(latestData.rarityBasePrices) && latestData.rarityBasePrices.length === SHOP_RARITY_COUNT
            ? latestData.rarityBasePrices
            : null;
      if (bases10) {
        for (let r = 0; r < SHOP_RARITY_COUNT; ++r) {
          const val = Number(bases10[r]);
          if (Number.isFinite(val) && val >= 0) {
            doubles[(RARITY_BASE_ADDR + r * 8) >>> 3] = val;
          }
        }
      } else {
        for (let r = 0; r < SHOP_RARITY_COUNT; ++r) {
          doubles[(RARITY_BASE_ADDR + r * 8) >>> 3] = originalBasePrices[r];
        }
        if (Array.isArray(latestData.rarityBasePrices) && latestData.rarityBasePrices.length === 4) {
          for (let i = 0; i < 4; ++i) {
            const val = Number(latestData.rarityBasePrices[i]);
            if (Number.isFinite(val) && val >= 0) {
              doubles[(RARITY_BASE_ADDR + (4 + i) * 8) >>> 3] = val;
            }
          }
        }
      }
      const mults =
        latestData.petalMultipliers && typeof latestData.petalMultipliers === 'object'
          ? latestData.petalMultipliers
          : null;
      for (let type = 1; type <= PETAL_MAX_TYPE; ++type) {
        const key = String(type);
        let value = originalPetalMultipliers[type];
        if (mults && Object.prototype.hasOwnProperty.call(mults, key)) {
          const parsed = Number(mults[key]);
          if (Number.isFinite(parsed) && parsed >= 0) value = Math.fround(parsed);
        }
        floats[(PETAL_PRICE_BASE_ADDR + type * PETAL_PRICE_STRIDE) >>> 2] = value;
      }
      if (shopTablePtr && words && shopTablePtr + (PETAL_MAX_TYPE + 1) * SHOP_RARITY_COUNT * 4 <= bytes.length) {
        const baseIdx = shopTablePtr >>> 2;
        words.fill(0, baseIdx, baseIdx + (PETAL_MAX_TYPE + 1) * SHOP_RARITY_COUNT);
        const rarityMap =
          latestData.petalRarityPrices && typeof latestData.petalRarityPrices === 'object'
            ? latestData.petalRarityPrices
            : null;
        if (rarityMap) {
          for (let type = 1; type <= PETAL_MAX_TYPE; ++type) {
            const arr = rarityMap[String(type)];
            if (!Array.isArray(arr)) continue;
            const offset = arr.length === 4 ? 4 : 0;
            const count = arr.length === 4 ? 4 : Math.min(SHOP_RARITY_COUNT, arr.length);
            for (let slot = 0; slot < count; ++slot) {
              const raw = arr[slot];
              if (raw === null || raw === undefined) continue;
              const parsed = Number(raw);
              if (!Number.isFinite(parsed) || parsed < 0) continue;
              const entryIdx = baseIdx + type * SHOP_RARITY_COUNT + offset + slot;
              if (parsed === 0) {
                words[entryIdx] = 0xFFFFFFFF;
              } else {
                words[entryIdx] = Math.min(0xFFFFFFFE, Math.floor(parsed)) >>> 0;
              }
            }
          }
        }
      }
      appliedVersion = latestData.version;
      appliedBuffer = bytes.buffer;
    };

    const fetchPricing = (force = false, minGap = 0) => {
      const fetchFn =
        typeof window !== 'undefined' && typeof window.fetch === 'function'
          ? window.fetch.bind(window)
          : typeof fetch === 'function'
            ? fetch
            : null;
      if (disabled || inFlight || !fetchFn) return;
      const now = typeof performance !== 'undefined' && typeof performance.now === 'function'
        ? performance.now()
        : Date.now();
      if (minGap > 0 && lastAttemptAt > 0 && now - lastAttemptAt < minGap) return;
      if (!force) {
        if (!latestData) {
          const retryGap = Math.min(
            FAILURE_MAX_RETRY_MS,
            FAILURE_BASE_RETRY_MS * Math.pow(2, Math.min(4, consecutiveFailures)),
          );
          if (lastAttemptAt > 0 && now - lastAttemptAt < retryGap) return;
        } else if (lastSuccessAt > 0 && now - lastSuccessAt < REFRESH_INTERVAL_MS) {
          return;
        }
      }
      if (!force && latestData && typeof document !== 'undefined' && document.visibilityState === 'hidden') return;
      inFlight = true;
      lastAttemptAt = now;
      fetchFn('/world/shop/pricing', { cache: 'no-store' })
        .then(async (response) => {
          if (response.status === 404) {
            try {
              const body = await response.json();
              if (body && body.error === 'unknown-route') {
                disabled = true;
                return null;
              }
            } catch {}
            return null;
          }
          if (!response.ok) return null;
          return response.json();
        })
        .then((payload) => {
          if (!payload || typeof payload !== 'object') {
            consecutiveFailures += 1;
            return;
          }
          consecutiveFailures = 0;
          lastSuccessAt = typeof performance !== 'undefined' && typeof performance.now === 'function'
            ? performance.now()
            : Date.now();
          const version = String(payload.version ?? '') + '|' +
            JSON.stringify(payload.rarityBasePrices ?? []) + '|' +
            JSON.stringify(payload.craftChances ?? []) + '|' +
            JSON.stringify(payload.petalMultipliers ?? {}) + '|' +
            JSON.stringify(payload.petalRarityPrices ?? {});
          latestData = {
            version,
            rarityBasePrices: payload.rarityBasePrices,
            craftChances: payload.craftChances,
            petalMultipliers: payload.petalMultipliers,
            petalRarityPrices: payload.petalRarityPrices,
          };
          applyIfReady();
          syncCraftChanceTable();
        })
        .catch(() => {
          consecutiveFailures += 1;
        })
        .finally(() => {
          inFlight = false;
        });
    };

    const pollOffersChanged = () => {
      const { HEAPU8: bytes, HEAPU32: words } = runtime;
      if (!bytes || !words || bytes.length <= WORLD_SINGLETON_PTR_ADDR + 4) return false;
      if (!bytes[WORLD_ACTIVE_ADDR]) return false;
      const singleton = words[WORLD_SINGLETON_PTR_ADDR >>> 2];
      if (!singleton || singleton + SINGLETON_OFFERS_OFFSET + SINGLETON_OFFERS_LEN > bytes.length) {
        return false;
      }
      let hash = 2166136261;
      const start = singleton + SINGLETON_OFFERS_OFFSET;
      for (let i = 0; i < SINGLETON_OFFERS_LEN; ++i) {
        hash = Math.imul(hash ^ bytes[start + i], 16777619);
      }
      if (!hasOffersHash) {
        hasOffersHash = true;
        lastOffersHash = hash;
        return false;
      }
      if (hash !== lastOffersHash) {
        lastOffersHash = hash;
        return true;
      }
      return false;
    };

    if (typeof document !== 'undefined' && typeof document.addEventListener === 'function') {
      document.addEventListener('visibilitychange', () => {
        if (document.visibilityState === 'visible') fetchPricing(true, FOCUS_MIN_GAP_MS);
      });
    }
    if (typeof window !== 'undefined' && typeof window.addEventListener === 'function') {
      window.addEventListener('focus', () => fetchPricing(true, FOCUS_MIN_GAP_MS));
    }
    fetchPricing(true);

    return function tick() {
      syncCraftChanceTable();
      if (disabled) return;
      const bytes = runtime.HEAPU8;
      const active = bytes && bytes.length > WORLD_ACTIVE_ADDR ? bytes[WORLD_ACTIVE_ADDR] : 0;
      const initFlag = bytes && bytes.length > PETAL_PRICE_INIT_FLAG ? bytes[PETAL_PRICE_INIT_FLAG] : 0;
      const enteredWorld = active && !prevWorldActive;
      const justInitialized = initFlag && !prevPriceInitFlag;
      prevWorldActive = active;
      prevPriceInitFlag = initFlag;
      applyIfReady();
      if (pollOffersChanged() || enteredWorld || (justInitialized && !latestData)) {
        fetchPricing(true, enteredWorld ? 1000 : 0);
      } else {
        fetchPricing(false);
      }
    };
  })();

  // Build 52618cae. Native chat autocomplete (f1962) and command dispatch (f1961)
  // iterate over the 45-entry Table-2 descriptor array at 5311984 (stride 80):
  //   +0  u32 name_ptr, +4 u32 name_len, +8 u8 admin_only,
  //   +12 f32 cached_width, +16 u8 width_valid,
  //   +32 libc++ std::string display_text (12 bytes),
  //   +60 libc++ std::string initials (12 bytes, SSO),
  //   +72 u32 command_id (40..84).
  // Repurpose 10 disabled/sandbox dev slots into public (admin_only=0) guild
  // slash commands so typing /guild-merge, /guild-unmerge, /officer, etc. shows
  // native yellow autocomplete hints and Tab completion in all client locales.
  const syncGuildSlashCommands = (() => {
    const TABLE_BASE = 5311984;
    const ENTRY_STRIDE = 80;
    const LANG_STR_ADDR = 5989556;
    const LANG_READY_ADDR = 5989568;
    const ENTRIES = [
      {
        slot: 0, // was print-players
        name: 'guild-merge',
        initials: 'gm',
        en: '/guild-merge <leader> - Invite guild as sub-guild',
        zh: '/guild-merge <对方会长> - 邀请对方公会成为附属公会',
      },
      {
        slot: 1, // was disable-save
        name: 'guild-merge-accept',
        initials: 'gma',
        en: '/guild-merge-accept - Accept guild merge',
        zh: '/guild-merge-accept - 同意公会合并申请',
      },
      {
        slot: 4, // was wipe
        name: 'guild-merge-decline',
        initials: 'gmd',
        en: '/guild-merge-decline - Decline guild merge',
        zh: '/guild-merge-decline - 拒绝公会合并申请',
      },
      {
        slot: 6, // was force-team
        name: 'guild-merge-cancel',
        initials: 'gmc',
        en: '/guild-merge-cancel - Cancel guild merge',
        zh: '/guild-merge-cancel - 取消公会合并申请',
      },
      {
        slot: 13, // was lock-loadout
        name: 'guild-unmerge',
        initials: 'gu',
        en: '/guild-unmerge [name] - Detach affiliated guild',
        zh: '/guild-unmerge [公会名] - 解除公会隶属关系',
      },
      {
        slot: 15, // was isolate
        name: 'guild-leave',
        initials: 'gl',
        en: '/guild-leave - Leave your guild',
        zh: '/guild-leave - 退出当前公会',
      },
      {
        slot: 16, // was unisolate
        name: 'guild-page',
        initials: 'gp',
        en: '/guild-page <page> - Switch guild roster page',
        zh: '/guild-page <页码> - 切换公会列表页码',
      },
      {
        slot: 18, // was dev-boss
        name: 'officer',
        initials: 'o',
        en: '/officer <add|remove> <name> - Manage officers',
        zh: '/officer <add|remove> <昵称> - 设置或取消官员',
      },
      {
        slot: 19, // was afk-check
        name: 'officers',
        initials: 'of',
        en: '/officers - Show officers & affiliates',
        zh: '/officers - 查看公会官员与附属公会',
      },
      {
        slot: 20, // was bot-finder
        name: 'gkick',
        initials: 'gk',
        en: '/gkick <name> - Kick a guild member',
        zh: '/gkick <昵称> - 踢出本公会成员',
      },
      {
        slot: 21, // was wipe-achievements
        name: 'guild-squad',
        initials: 'gs',
        en: '/guild-squad [all|subs|for <g>] <open|only|allow|block|unblock|status> - Guild squad rules',
        zh: '/guild-squad [all|subs|for <公会>] <open|only|allow|block|unblock|status> - 公会组队黑白名单/批量设置',
      },
    ];
    let appliedBuffer = null;
    let appliedLocale = '';
    const allocCache = new Map();
    const readLocale = (bytes, words) => {
      let raw = '';
      if (bytes.length > LANG_READY_ADDR && bytes[LANG_READY_ADDR] !== 0) {
        const flag = bytes[LANG_STR_ADDR + 11];
        const start = (flag & 0x80) ? words[LANG_STR_ADDR >>> 2] : LANG_STR_ADDR;
        const len = (flag & 0x80) ? words[(LANG_STR_ADDR + 4) >>> 2] : flag;
        if (len >= 2 && len <= 32 && start && start + len <= bytes.length) {
          for (let i = 0; i < len; ++i) raw += String.fromCharCode(bytes[start + i]);
        }
      }
      if (!raw) raw = String(document?.documentElement?.lang || navigator?.language || '');
      return raw.toLowerCase().startsWith('zh') ? 'zh' : 'en';
    };
    const allocString = (allocate, key, text) => {
      const cached = allocCache.get(key);
      if (cached) return cached;
      const encoded = encodeUtf8(text);
      const cap = Math.max(16, (encoded.length + 16) & ~15);
      const ptr = allocate(cap);
      if (!ptr) return null;
      const bytes = runtime.HEAPU8;
      bytes.set(encoded, ptr);
      bytes[ptr + encoded.length] = 0;
      const rec = { ptr, len: encoded.length, cap };
      allocCache.set(key, rec);
      return rec;
    };
    return function tick() {
      const bytes = runtime.HEAPU8;
      const words = runtime.HEAPU32;
      const allocate = runtime.asm?.Qf;
      if (!bytes || !words || typeof allocate !== 'function') return;
      if (bytes.length <= TABLE_BASE + 45 * ENTRY_STRIDE) return;
      if (words[(TABLE_BASE + 72) >>> 2] !== 40 || words[TABLE_BASE >>> 2] === 0) return;
      const locale = readLocale(bytes, words);
      if (appliedBuffer === bytes.buffer && appliedLocale === locale) return;
      if (appliedBuffer !== bytes.buffer) {
        const curNamePtr = words[TABLE_BASE >>> 2];
        const firstCached = allocCache.get('name:0');
        if (!firstCached || curNamePtr !== firstCached.ptr) {
          allocCache.clear();
        }
      }
      for (const item of ENTRIES) {
        const nameRec = allocString(allocate, `name:${item.slot}`, item.name);
        const textRec = allocString(allocate, `text:${item.slot}:${locale}`, item[locale]);
        if (!nameRec || !textRec) return;
        const curBytes = runtime.HEAPU8;
        const curWords = runtime.HEAPU32;
        const entry = TABLE_BASE + item.slot * ENTRY_STRIDE;
        curWords[entry >>> 2] = nameRec.ptr;
        curWords[(entry + 4) >>> 2] = nameRec.len;
        curBytes[entry + 8] = 0;
        curBytes[entry + 16] = 0;
        curWords[(entry + 32) >>> 2] = textRec.ptr;
        curWords[(entry + 36) >>> 2] = textRec.len;
        curWords[(entry + 40) >>> 2] = (textRec.cap | 0x80000000) >>> 0;
        const initBytes = encodeUtf8(item.initials);
        const initLen = Math.min(11, initBytes.length);
        for (let i = 0; i < 11; ++i) {
          curBytes[entry + 60 + i] = i < initLen ? initBytes[i] : 0;
        }
        curBytes[entry + 71] = initLen;
      }
      appliedBuffer = runtime.HEAPU8.buffer;
      appliedLocale = locale;
    };
  })();

  // Build 52618cae. Native f2242 only stores one flower handle per guild/squad member,
  // so a split teammate's minimap dot is cut in half (skin 9 left semicircle) with no
  // sibling half(ves). Instead of wrapping CanvasRenderingContext2D.prototype.arc/fill
  // (which kills FPS under Super Antennae), periodically scan split players (~6.7Hz)
  // and write missing sibling entity handles into the WASM scratch buffer read natively
  // by our patched f2242 -> f870 path.
  function installSplitTeammateMinimapSync() {
    const WORLD_ACTIVE_ADDR = 5440332;
    const ECS_BASE = 5440344;
    const PLAYER_COUNT_ADDR = ECS_BASE + 84;
    const PLAYER_DATA_ADDR = ECS_BASE + 92;
    const VIEW_COUNT_ADDR = ECS_BASE + 576;
    const VIEW_DATA_ADDR = ECS_BASE + 584;
    const NAME_COUNT_ADDR = ECS_BASE + 636;
    const NAME_DATA_ADDR = ECS_BASE + 644;
    const GUILD_COUNT_ADDR = ECS_BASE + 1028;
    const GUILD_DATA_ADDR = ECS_BASE + 1036;
    const SQUAD_COUNT_ADDR = ECS_BASE + 1096;
    const SQUAD_DATA_ADDR = ECS_BASE + 1104;
    const ENTITY_CHUNKS_ADDR = ECS_BASE + 1504;
    const MAX_DOTS = 30;
    const SYNC_INTERVAL_MS = 150;
    const decoder = typeof TextDecoder === 'function' ? new TextDecoder() : null;

    let lastSyncAt = -Infinity;
    let lastWorldActive = 0;

    const readNativeString = (bytes, words, ptr) => {
      if (!ptr || ptr + 12 > bytes.length) return '';
      const flag = bytes[ptr + 11];
      let start;
      let len;
      if (flag & 0x80) {
        start = words[ptr >>> 2];
        len = words[(ptr + 4) >>> 2];
      } else {
        start = ptr;
        len = flag;
      }
      if (!len || start + len > bytes.length || len > 128) return '';
      if (decoder) return decoder.decode(bytes.subarray(start, start + len));
      let s = '';
      for (let i = 0; i < len; ++i) s += String.fromCharCode(bytes[start + i]);
      return s;
    };

    const readEntityPos = (bytes, words, floats, doubles, entity) => {
      if (!entity || entity + 88 > bytes.length) return null;
      const transform = words[(entity + 84) >>> 2];
      if (!transform || transform + 376 > bytes.length) return null;
      if (bytes[transform + 352]) {
        const x = doubles[(transform + 360) >>> 3];
        const y = doubles[(transform + 368) >>> 3];
        if (Number.isFinite(x) && Number.isFinite(y)) return { x, y };
      }
      const x = floats[(transform + 12) >>> 2];
      const y = floats[(transform + 16) >>> 2];
      if (Number.isFinite(x) && Number.isFinite(y)) return { x, y };
      return null;
    };

    const resolveHandle = (bytes, words, handle) => {
      if (!handle || handle < 32768) return 0;
      const chunkPtrAddr = ENTITY_CHUNKS_ADDR + ((handle >>> 7) & 252);
      if (chunkPtrAddr + 4 > bytes.length) return 0;
      const chunk = words[chunkPtrAddr >>> 2];
      if (!chunk) return 0;
      const entity = chunk + (handle & 511) * 408;
      if (entity + 32 > bytes.length) return 0;
      if (((words[(entity + 28) >>> 2] ^ handle) >>> 0) > 32767) return 0;
      return entity;
    };

    const collectSelfEntities = (bytes, words) => {
      const selfEntities = new Set();
      if (words[VIEW_COUNT_ADDR >>> 2]) {
        const viewList = words[VIEW_DATA_ADDR >>> 2];
        const view = viewList && viewList + 4 <= bytes.length ? words[viewList >>> 2] : 0;
        if (view && view + 92 <= bytes.length) {
          const follow = words[(view + 12) >>> 2];
          if (follow) selfEntities.add(follow);
          const splitCount = words[(view + 80) >>> 2];
          const splitData = words[(view + 88) >>> 2];
          if (splitCount > 0 && splitCount <= 8 && splitData && splitData + splitCount * 12 <= bytes.length) {
            for (let i = 0; i < splitCount; ++i) {
              const e = words[(splitData + i * 12) >>> 2];
              if (e) selfEntities.add(e);
            }
          }
        }
      }
      return selfEntities;
    };

    const writeBuffer = (bytes, words, entries) => {
      const buf = window.__worldSplitMinimapBuf | 0;
      if (!buf || buf + 256 > bytes.length) return 0;
      const count = Math.min(MAX_DOTS, entries.length);
      words[buf >>> 2] = count;
      for (let i = 0; i < count; ++i) {
        const base = buf + 4 + i * 8;
        words[base >>> 2] = entries[i].handle >>> 0;
        bytes[base + 4] = entries[i].isSquad ? 1 : 0;
      }
      return count;
    };

    const syncDots = (worldActive, now = performance.now(), force = false) => {
      const { HEAPU8: bytes, HEAPU32: words, HEAPF32: floats, HEAPF64: doubles } = runtime;
      if (!bytes || !words || !floats || !doubles || bytes.length <= ENTITY_CHUNKS_ADDR + 256) {
        return 0;
      }
      const active = worldActive && bytes[WORLD_ACTIVE_ADDR] ? 1 : 0;
      if (!active) {
        if (lastWorldActive || force) {
          lastWorldActive = 0;
          lastSyncAt = now;
          writeBuffer(bytes, words, []);
        }
        return 0;
      }
      if (!force && lastWorldActive && now - lastSyncAt < SYNC_INTERVAL_MS) {
        return -1;
      }
      lastWorldActive = 1;
      lastSyncAt = now;

      const buf = window.__worldSplitMinimapBuf | 0;
      if (!buf || buf + 256 > bytes.length) return 0;

      const hasSquad = words[SQUAD_COUNT_ADDR >>> 2] !== 0;
      const hasGuild = words[GUILD_COUNT_ADDR >>> 2] !== 0;
      if (!hasSquad && !hasGuild) return writeBuffer(bytes, words, []);

      const candidates = [];
      const squadNative = new Set();
      const guildNative = new Set();

      if (hasSquad) {
        const listPtr = words[SQUAD_DATA_ADDR >>> 2];
        const squad = listPtr && listPtr + 4 <= bytes.length ? words[listPtr >>> 2] : 0;
        if (squad && squad + 208 <= bytes.length) {
          for (let i = 0; i < 4; ++i) {
            if ((bytes[squad + 204 + i] & 1) === 0) continue;
            const handle = words[(squad + 12 + i * 4) >>> 2];
            const entity = resolveHandle(bytes, words, handle);
            if (!entity) continue;
            squadNative.add(entity);
            const playerComp = words[(entity + 68) >>> 2];
            if (!playerComp || playerComp + 20 > bytes.length) continue;
            const skin = bytes[playerComp + 16];
            if (skin >= 9 && skin <= 13) {
              candidates.push({ entity, skin, isSquad: true, fallbackName: '', nativeEntities: squadNative });
            }
          }
        }
      }

      if (hasGuild) {
        const listPtr = words[GUILD_DATA_ADDR >>> 2];
        const guild = listPtr && listPtr + 4 <= bytes.length ? words[listPtr >>> 2] : 0;
        if (guild && guild + 4800 <= bytes.length) {
          for (let i = 0; i < 100; ++i) {
            if ((bytes[guild + 2444 + i] & 1) === 0) continue;
            const entity = words[(guild + 3568 + i * 12) >>> 2];
            if (!entity || entity + 88 > bytes.length) continue;
            guildNative.add(entity);
            const playerComp = words[(entity + 68) >>> 2];
            if (!playerComp || playerComp + 20 > bytes.length) continue;
            const skin = bytes[playerComp + 16];
            if (skin >= 9 && skin <= 13) {
              candidates.push({
                entity,
                skin,
                isSquad: false,
                fallbackName: readNativeString(bytes, words, guild + 32 + i * 12),
                nativeEntities: guildNative,
              });
            }
          }
        }
      }

      if (candidates.length === 0) return writeBuffer(bytes, words, []);

      const selfEntities = collectSelfEntities(bytes, words);
      const playerCount = words[PLAYER_COUNT_ADDR >>> 2];
      const playerData = words[PLAYER_DATA_ADDR >>> 2];
      const nameCount = words[NAME_COUNT_ADDR >>> 2];
      const nameData = words[NAME_DATA_ADDR >>> 2];
      if (!playerCount || !playerData || !nameCount || !nameData) return writeBuffer(bytes, words, []);

      const splitPlayers = [];
      const wantedEntities = new Set();
      for (let i = 0; i < candidates.length; ++i) {
        if (!selfEntities.has(candidates[i].entity)) wantedEntities.add(candidates[i].entity);
      }
      if (wantedEntities.size === 0) return writeBuffer(bytes, words, []);

      for (let i = 0; i < playerCount; ++i) {
        const playerComp = words[(playerData + i * 4) >>> 2];
        if (!playerComp || playerComp + 20 > bytes.length) continue;
        const ent = words[playerComp >>> 2];
        if (!ent || selfEntities.has(ent)) continue;
        const skin = bytes[playerComp + 16];
        if (skin < 9 || skin > 13) continue;
        wantedEntities.add(ent);
        splitPlayers.push({ ent, skin });
      }
      if (splitPlayers.length <= 1) return writeBuffer(bytes, words, []);

      const entityNames = new Map();
      for (let i = 0; i < nameCount; ++i) {
        const comp = words[(nameData + i * 4) >>> 2];
        if (!comp || comp + 24 > bytes.length) continue;
        const ent = words[comp >>> 2];
        if (!ent || !wantedEntities.has(ent)) continue;
        entityNames.set(ent, readNativeString(bytes, words, comp + 12));
      }

      // Index split players by name (O(N)) so 100-member guild alliances never run O(N^2) scans.
      const splitByName = new Map();
      for (let i = 0; i < splitPlayers.length; ++i) {
        const sp = splitPlayers[i];
        const nm = entityNames.get(sp.ent);
        if (!nm) continue;
        let bucket = splitByName.get(nm);
        if (!bucket) {
          bucket = [];
          splitByName.set(nm, bucket);
        }
        bucket.push(sp);
      }

      const stripSubTag = (raw) => {
        if (!raw || !raw.endsWith(')')) return raw;
        const idx = raw.lastIndexOf(' (');
        return idx > 0 ? raw.slice(0, idx) : raw;
      };

      // Deduplicate by entity handle, preferring squad pink over guild cyan.
      const chosenByHandle = new Map();
      for (let c = 0; c < candidates.length; ++c) {
        const cand = candidates[c];
        if (selfEntities.has(cand.entity)) continue;
        const matchedName = entityNames.get(cand.entity) || stripSubTag(cand.fallbackName);
        if (!matchedName) continue;
        const bucket = splitByName.get(matchedName);
        if (!bucket || bucket.length <= 1) continue;
        const pos = readEntityPos(bytes, words, floats, doubles, cand.entity);
        if (!pos) continue;

        const isTwoPart = cand.skin === 9 || cand.skin === 10;
        const minSkin = isTwoPart ? 9 : 11;
        const maxSkin = isTwoPart ? 10 : 13;
        const drawnSkins = new Set([cand.skin]);
        for (let i = 0; i < bucket.length; ++i) {
          const sp = bucket[i];
          if (sp.ent !== cand.entity && cand.nativeEntities.has(sp.ent)) {
            drawnSkins.add(sp.skin);
          }
        }

        const bestBySkin = new Map();
        for (let i = 0; i < bucket.length; ++i) {
          const sp = bucket[i];
          if (sp.ent === cand.entity || cand.nativeEntities.has(sp.ent)) continue;
          if (sp.skin < minSkin || sp.skin > maxSkin || drawnSkins.has(sp.skin)) continue;
          const spPos = readEntityPos(bytes, words, floats, doubles, sp.ent);
          if (!spPos) continue;
          const handle = words[(sp.ent + 28) >>> 2];
          if (!handle || handle < 32768) continue;
          const distSq = (spPos.x - pos.x) * (spPos.x - pos.x) + (spPos.y - pos.y) * (spPos.y - pos.y);
          const prev = bestBySkin.get(sp.skin);
          if (!prev || distSq < prev.distSq) {
            bestBySkin.set(sp.skin, { handle, distSq });
          }
        }
        for (const item of bestBySkin.values()) {
          const prev = chosenByHandle.get(item.handle);
          if (!prev || (!prev.isSquad && cand.isSquad)) {
            chosenByHandle.set(item.handle, { handle: item.handle, isSquad: cand.isSquad });
          }
        }
      }
      return writeBuffer(bytes, words, [...chosenByHandle.values()]);
    };

    return syncDots;
  }
  const syncSplitMinimapDots = installSplitTeammateMinimapSync();

  const preMainLoop = runtime.preMainLoop;
  runtime.preMainLoop = function (...args) {
    // f665/f3618 read this native Skip flag; f1535 clears it on account reset.
    runtime.HEAPU8[4663825] = 1;
    const now = performance.now();
    const worldActive = runtime.HEAPU8 && runtime.HEAPU8.length > 5440332 ? runtime.HEAPU8[5440332] : 0;
    syncSplitMinimapDots(worldActive, now, false);
    syncSuperCraftChatEntries(now);
    canvasHooks.syncFrame(worldActive, now);
    syncPassiveMimics();
    syncShopPricing();
    syncGuildSlashCommands();
    return preMainLoop?.apply(this, args);
  };
  const log = [];
  let pendingDiscovery,
    attempts = 0,
    hadGameSocket = false;
  function discoveryStatus(value) {
    const status = window.document?.getElementById('local-network-status');
    if (!status) return;
    status.textContent = value;
    status.hidden = !value;
  }
  function observe(event) {
    const item = Object.freeze({ time: performance.now(), ...event });
    if (log.length < 2048) log.push(item);
    window.__worldObserve?.(item);
  }
  function http(value) {
    const url = new URL(value, local);
    let route;
    if (url.origin === 'https://api.n.m28.io') {
      if (
        /^\/endpoint\/(?:florrio-map-[0-9]-green|latency)\/findEach\/$/.test(url.pathname) ||
        /^\/server\/[a-zA-Z0-9_-]{1,64}\/?$/.test(url.pathname)
      ) {
        route = '/world/discovery' + url.pathname + url.search;
      }
    }
    const result = route ? new URL(route, local).href : value;
    if (route && !route.includes('/endpoint/latency/')) {
      attempts = pendingDiscovery === route ? attempts + 1 : 1;
      pendingDiscovery = route;
      if (attempts >= 2) {
        discoveryStatus('Local world connection unavailable. Retrying discovery…');
        window.__worldCheckClientVersion?.('reconnect');
      }
    }
    observe({ kind: 'http', original: value, mapped: result });
    return result;
  }
  function socket(value) {
    const url = new URL(value);
    let id;
    if (
      ['ws:', 'wss:'].includes(url.protocol) &&
      url.pathname === '/' &&
      !url.search &&
      !url.hash &&
      !url.username &&
      !url.password &&
      (!url.port || url.port === '443')
    ) {
      const match = /^([a-zA-Z0-9_-]{1,64})\.s\.m28n\.net$/.exec(url.hostname);
      if (match) id = match[1];
      // The native discovery response supplies ipv4; current f3991 adds :443.
      // This address belongs only to our map-0 fixture, never an official IP.
      if (url.protocol === 'ws:' && url.hostname === '127.0.0.1' && url.port === '443')
        id = 'world-map-0';
    }
    if (!id) {
      observe({ kind: 'socket-rejected', original: value });
      throw new Error(`Unsupported World socket URL: ${url.hostname}`);
    }
    const mapped = new URL('/world/socket/' + encodeURIComponent(id), local);
    if (id !== 'world-latency') {
      if (hadGameSocket) window.__worldCheckClientVersion?.('reconnect');
      hadGameSocket = true;
      pendingDiscovery = undefined;
      attempts = 0;
      discoveryStatus('');
      resetReportedClientLang?.();
    }
    mapped.protocol = local.protocol === 'https:' ? 'wss:' : 'ws:';
    observe({ kind: 'socket', original: value, mapped: mapped.href });
    return mapped.href;
  }
  // GPU-resident 2D canvas pools for client.js case 0/1 (short-lived offscreen
  // text/sprite canvases) and case 75/76 (temporary opacity layers). Reusing
  // existing GPU-backed surfaces avoids per-frame DOM creation + D3D11/Skia
  // texture allocation/upload/teardown while preserving pixel-identical output.
  const canvasPool = (() => {
    const LAYER_BUCKET = 64;
    const LAYER_MAX_DIM = 1024;
    const LAYER_MAX_COUNT = 16;
    const LAYER_MAX_PIXELS = 8 * 1024 * 1024;

    const OFFSCREEN_MAX_DIM = 512;
    const OFFSCREEN_MAX_COUNT = 96;
    const OFFSCREEN_MAX_PIXELS = 8 * 1024 * 1024;

    const layerBuckets = new Map();
    const layerLru = new Set();
    const layerMeta = new WeakMap();
    let layerTotalPixels = 0;

    const offBuckets = new Map();
    const offLru = new Set();
    const offMeta = new WeakMap();
    let offTotalPixels = 0;

    const stats = {
      layerHits: 0,
      layerMisses: 0,
      layerEvictions: 0,
      offscreenHits: 0,
      offscreenMisses: 0,
      offscreenEvictions: 0,
    };

    const freeCanvas = (canvas) => {
      if (!canvas) return;
      canvas.width = 0;
      canvas.height = 0;
    };

    const isLost = (ctx) => typeof ctx.isContextLost === 'function' && ctx.isContextLost();

    const resetContext = (ctx, clearW, clearH) => {
      canvasHooks.path.enterReentrant();
      try {
        if (typeof ctx.reset === 'function') {
          ctx.reset();
          return;
        }
        if (typeof ctx.setTransform === 'function') ctx.setTransform(1, 0, 0, 1, 0, 0);
        ctx.globalAlpha = 1;
        ctx.globalCompositeOperation = 'source-over';
        if ('direction' in ctx) ctx.direction = 'inherit';
        ctx.fillStyle = '#000000';
        ctx.strokeStyle = '#000000';
        ctx.lineWidth = 1;
        ctx.lineCap = 'butt';
        ctx.lineJoin = 'miter';
        ctx.miterLimit = 10;
        ctx.font = '10px sans-serif';
        ctx.textAlign = 'start';
        ctx.textBaseline = 'alphabetic';
        if (typeof ctx.setLineDash === 'function') ctx.setLineDash([]);
        ctx.lineDashOffset = 0;
        ctx.imageSmoothingEnabled = true;
        if (typeof ctx.beginPath === 'function') ctx.beginPath();
        if (typeof ctx.clearRect === 'function' && clearW > 0 && clearH > 0) {
          ctx.clearRect(0, 0, clearW, clearH);
        }
      } finally {
        canvasHooks.path.leaveReentrant();
      }
    };

    const evictLayerEntry = (entry) => {
      layerLru.delete(entry);
      layerTotalPixels -= entry.meta.pixels;
      entry.meta.inPool = false;
      const bucket = layerBuckets.get(entry.meta.key);
      if (bucket) {
        const idx = bucket.indexOf(entry);
        if (idx !== -1) bucket.splice(idx, 1);
        if (bucket.length === 0) layerBuckets.delete(entry.meta.key);
      }
      freeCanvas(entry.ctx.canvas);
      ++stats.layerEvictions;
    };

    const evictOffscreenEntry = (entry) => {
      offLru.delete(entry);
      offTotalPixels -= entry.pixels;
      entry.meta.inPool = false;
      const bucket = offBuckets.get(entry.key);
      if (bucket) {
        const idx = bucket.indexOf(entry);
        if (idx !== -1) bucket.splice(idx, 1);
        if (bucket.length === 0) offBuckets.delete(entry.key);
      }
      freeCanvas(entry.ctx.canvas);
      ++stats.offscreenEvictions;
    };

    const acquireCanvas = (width, height, flags) => {
      const w = width | 0;
      const h = height | 0;
      const f = flags | 0;
      const isOffscreen = Boolean(f & 4);
      const flags3 = f & 3;
      if (!isOffscreen && w > 0 && h > 0 && w <= OFFSCREEN_MAX_DIM && h <= OFFSCREEN_MAX_DIM) {
        const key = `${w}x${h}:${flags3}`;
        const bucket = offBuckets.get(key);
        while (bucket && bucket.length > 0) {
          const entry = bucket.pop();
          if (bucket.length === 0) offBuckets.delete(key);
          offLru.delete(entry);
          offTotalPixels -= entry.pixels;
          entry.meta.inPool = false;
          const ctx = entry.ctx;
          if (!ctx || isLost(ctx) || !ctx.canvas || ctx.canvas.width !== w || ctx.canvas.height !== h) {
            freeCanvas(ctx?.canvas);
            continue;
          }
          ++stats.offscreenHits;
          return ctx;
        }
      }
      let canvas;
      if (isOffscreen) {
        canvas = new OffscreenCanvas(w, h);
      } else {
        canvas = document.createElement('canvas');
        canvas.width = w;
        canvas.height = h;
      }
      const ctx = canvas.getContext('2d', {
        storage: (f & 1) ? 'discardable' : 'persistent',
        alpha: Boolean(f & 2),
        willReadFrequently: false,
      });
      if (ctx) {
        offMeta.set(ctx, { flags: flags3, isOffscreen, inPool: false });
        if (!isOffscreen) ++stats.offscreenMisses;
      }
      return ctx;
    };

    const releaseCanvas = (ctx) => {
      if (!ctx) return;
      const canvas = ctx.canvas;
      if (canvas) {
        canvas.oncontextlost = null;
        canvas.oncontextrestored = null;
      }
      canvasHooks.notifyOffscreenCleared(ctx);
      const meta = offMeta.get(ctx);
      const w = canvas ? (canvas.width | 0) : 0;
      const h = canvas ? (canvas.height | 0) : 0;
      const pixels = w * h;
      if (!meta || meta.isOffscreen || meta.inPool || isLost(ctx) ||
          w <= 0 || h <= 0 || w > OFFSCREEN_MAX_DIM || h > OFFSCREEN_MAX_DIM ||
          pixels > OFFSCREEN_MAX_PIXELS) {
        freeCanvas(canvas);
        return;
      }
      resetContext(ctx, w, h);
      while ((offLru.size >= OFFSCREEN_MAX_COUNT ||
              offTotalPixels + pixels > OFFSCREEN_MAX_PIXELS) &&
             offLru.size > 0) {
        const oldest = offLru.values().next().value;
        evictOffscreenEntry(oldest);
      }
      const key = `${w}x${h}:${meta.flags}`;
      meta.inPool = true;
      let bucket = offBuckets.get(key);
      if (!bucket) {
        bucket = [];
        offBuckets.set(key, bucket);
      }
      const entry = { ctx, meta, key, pixels };
      bucket.push(entry);
      offLru.add(entry);
      offTotalPixels += pixels;
    };

    const beginLayer = (parentCtx, xc, yc, reqW, reqH) => {
      const rw = reqW | 0;
      const rh = reqH | 0;
      const poolable = rw > 0 && rh > 0 && rw <= LAYER_MAX_DIM && rh <= LAYER_MAX_DIM;
      let ctx = null;
      if (poolable) {
        const bw = Math.max(LAYER_BUCKET, (rw + LAYER_BUCKET - 1) & ~(LAYER_BUCKET - 1));
        const bh = Math.max(LAYER_BUCKET, (rh + LAYER_BUCKET - 1) & ~(LAYER_BUCKET - 1));
        const key = `${bw}x${bh}`;
        const bucket = layerBuckets.get(key);
        while (bucket && bucket.length > 0) {
          const entry = bucket.pop();
          if (bucket.length === 0) layerBuckets.delete(key);
          layerLru.delete(entry);
          layerTotalPixels -= entry.meta.pixels;
          entry.meta.inPool = false;
          const candidate = entry.ctx;
          if (!candidate || isLost(candidate) || !candidate.canvas ||
              candidate.canvas.width !== bw || candidate.canvas.height !== bh) {
            freeCanvas(candidate?.canvas);
            continue;
          }
          ctx = candidate;
          ++stats.layerHits;
          break;
        }
        if (!ctx) {
          const canvas = document.createElement('canvas');
          canvas.width = bw;
          canvas.height = bh;
          ctx = canvas.getContext('2d', { alpha: true, willReadFrequently: false });
          if (ctx) {
            layerMeta.set(ctx, { bw, bh, pooled: true, inPool: false, key, pixels: bw * bh });
            ++stats.layerMisses;
          }
        }
      } else {
        const canvas = document.createElement('canvas');
        canvas.width = rw > 0 ? rw : 0;
        canvas.height = rh > 0 ? rh : 0;
        ctx = canvas.getContext('2d', { alpha: true, willReadFrequently: false });
        if (ctx) {
          layerMeta.set(ctx, { bw: canvas.width, bh: canvas.height, pooled: false, inPool: false, key: '', pixels: 0 });
        }
      }

      canvasHooks.path.enterReentrant();
      try {
        if (typeof ctx.save === 'function') ctx.save();
        if (rw > 0 && rh > 0 && (ctx.canvas.width !== rw || ctx.canvas.height !== rh)) {
          if (typeof ctx.beginPath === 'function') ctx.beginPath();
          if (typeof ctx.rect === 'function') ctx.rect(0, 0, rw, rh);
          if (typeof ctx.clip === 'function') ctx.clip();
          if (typeof ctx.beginPath === 'function') ctx.beginPath();
        }
      } finally {
        canvasHooks.path.leaveReentrant();
      }

      ctx.direction = parentCtx.direction;
      ctx.fillStyle = parentCtx.fillStyle;
      ctx.strokeStyle = parentCtx.strokeStyle;
      ctx.lineWidth = parentCtx.lineWidth;
      ctx.lineCap = parentCtx.lineCap;
      ctx.lineJoin = parentCtx.lineJoin;
      ctx.miterLimit = parentCtx.miterLimit;
      ctx.font = parentCtx.font;
      ctx.textAlign = parentCtx.textAlign;
      if (typeof parentCtx.getLineDash === 'function' && typeof ctx.setLineDash === 'function') {
        ctx.setLineDash(parentCtx.getLineDash());
      }
      ctx.lineDashOffset = parentCtx.lineDashOffset;
      ctx.imageSmoothingEnabled = parentCtx.imageSmoothingEnabled;
      const m = parentCtx.getTransform();
      ctx.setTransform(m.a, m.b, m.c, m.d, m.e - xc, m.f - yc);
      ctx.cp6LayerParent = parentCtx;
      ctx.cp6LayerX = xc;
      ctx.cp6LayerY = yc;
      ctx.cp6LayerW = rw;
      ctx.cp6LayerH = rh;
      return ctx;
    };

    const endLayer = (layerCtx) => {
      if (!layerCtx) return null;
      const parent = layerCtx.cp6LayerParent;
      const lx = layerCtx.cp6LayerX;
      const ly = layerCtx.cp6LayerY;
      const lw = layerCtx.cp6LayerW | 0;
      const lh = layerCtx.cp6LayerH | 0;
      layerCtx.cp6LayerParent = null;
      if (parent) {
        parent.save();
        parent.setTransform(1, 0, 0, 1, 0, 0);
        if (lw > 0 && lh > 0) {
          parent.drawImage(layerCtx.canvas, 0, 0, lw, lh, lx, ly, lw, lh);
        }
        parent.restore();
      }
      canvasHooks.notifyOffscreenCleared(layerCtx);
      const meta = layerMeta.get(layerCtx);
      if (!meta || !meta.pooled || meta.inPool || isLost(layerCtx) ||
          !layerCtx.canvas || layerCtx.canvas.width !== meta.bw || layerCtx.canvas.height !== meta.bh) {
        freeCanvas(layerCtx.canvas);
        return parent;
      }
      if (typeof layerCtx.reset === 'function') {
        canvasHooks.path.enterReentrant();
        try {
          layerCtx.reset();
        } finally {
          canvasHooks.path.leaveReentrant();
        }
      } else {
        canvasHooks.path.enterReentrant();
        try {
          if (typeof layerCtx.restore === 'function') layerCtx.restore();
        } finally {
          canvasHooks.path.leaveReentrant();
        }
        resetContext(layerCtx, lw > 0 ? lw : meta.bw, lh > 0 ? lh : meta.bh);
      }
      while ((layerLru.size >= LAYER_MAX_COUNT ||
              layerTotalPixels + meta.pixels > LAYER_MAX_PIXELS) &&
             layerLru.size > 0) {
        const oldest = layerLru.values().next().value;
        evictLayerEntry(oldest);
      }
      meta.inPool = true;
      let bucket = layerBuckets.get(meta.key);
      if (!bucket) {
        bucket = [];
        layerBuckets.set(meta.key, bucket);
      }
      const entry = { ctx: layerCtx, meta };
      bucket.push(entry);
      layerLru.add(entry);
      layerTotalPixels += meta.pixels;
      return parent;
    };

    const getStats = () => ({
      layerHits: stats.layerHits,
      layerMisses: stats.layerMisses,
      layerPooled: layerLru.size,
      layerPixels: layerTotalPixels,
      layerEvictions: stats.layerEvictions,
      offscreenHits: stats.offscreenHits,
      offscreenMisses: stats.offscreenMisses,
      offscreenPooled: offLru.size,
      offscreenPixels: offTotalPixels,
      offscreenEvictions: stats.offscreenEvictions,
    });

    return { acquireCanvas, releaseCanvas, beginLayer, endLayer, getStats };
  })();

  Object.defineProperty(window, '__worldNetworkLog', { value: log });
  Object.defineProperty(window, '__worldLocal', {
    value: Object.freeze({
      http,
      socket,
      acquireCanvas: canvasPool.acquireCanvas,
      releaseCanvas: canvasPool.releaseCanvas,
      beginLayer: canvasPool.beginLayer,
      endLayer: canvasPool.endLayer,
      getCanvasPoolStats: canvasPool.getStats,
    }),
  });
})();
