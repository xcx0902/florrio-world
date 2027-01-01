import { gameIcon, mapName, rarities } from './game-icons.js';
import { createWorldMap, loadTerrain } from './world-map.js';

export function createSpawnEditor({
  api,
  message,
  zoneMessage = () => {},
  toast,
  getMobs,
  getPetals = () => [],
  choose,
  chooseZoneMob = null,
  chooseCustomPetal = null,
  onAuditChanged,
  onSettingsChanged,
}) {
  const $ = (id) => document.getElementById(id);
  const canvas = $('spawn-canvas');
  const viewport = createWorldMap(canvas, { drawOverlay, onSelect: selectPoint, onHover: hoverPoint });
  const { inside, redraw, focus } = viewport;
  let map = null;
  let point = null;
  let item = null;
  let maxCount = 100;
  let busy = false;
  let sending = false;
  let undoing = false;
  let playersLoading = false;
  let zonesLoading = false;
  let zonesSaving = false;
  let request = 0;
  let lastSpawn = [];
  let lastSpawnAuditId = 0;
  let players = [];
  let rareMobs = [];
  const rareMarkerNodes = new Map();
  let zoneData = null;
  let selectedZoneId = '';
  let selectedZoneIds = new Set();
  let hoveredZoneId = '';
  let sidebarMode = 'mob';
  let activeMobChipQuery = '';
  let zoneMobWeightsZoneId = '';
  let zoneMobWeightsDraft = [];
  let asmRecipeMode = 'preset';
  let asmCustomInputs = [{ type: 22, rarity: 4, count: 1 }];
  let asmCustomOutputs = [{ type: 22, rarity: 7, count: 1 }];
  const recent = [];

  const BUILTIN_ASSEMBLER_RECIPES = [
    { inputs: [[9, 1], [69, 1]], outputs: [[95, 2]] },
    { inputs: [[55, 1], [69, 1], [79, 1]], outputs: [[101, 2]] },
    { inputs: [[79, 1]], outputs: [[26, 1]] },
    { inputs: [[26, 1]], outputs: [[79, 1]] },
    { inputs: [[48, 10]], outputs: [[13, 1]] },
    { inputs: [[49, 1]], outputs: [[22, 2]] },
    { inputs: [[99, 1]], outputs: [[22, 2]] },
    { inputs: [[22, 1], [39, 1]], outputs: [[99, 1]] },
    { inputs: [[77, 1]], outputs: [[3, 15]] },
    { inputs: [[3, 100000]], outputs: [[77, 1]] },
    { inputs: [[21, 3]], outputs: [[96, 1]] },
    { inputs: [[17, 1], [55, 1]], outputs: [[100, 1]] },
    { inputs: [[5, 1], [2, 1]], outputs: [[38, 1]] },
    { inputs: [[29, 1], [94, 1], [79, 1]], outputs: [[71, 1]] },
    { inputs: [[69, 3]], outputs: [[69, 1], [33, 1]] },
    { inputs: [[69, 1]], outputs: [[94, 1]] },
    { inputs: [[98, 2]], outputs: [[94, 1]] },
    { inputs: [[21, 1], [2, 1]], outputs: [[14, 1]] },
    { inputs: [[106, 10]], outputs: [[37, 1]] },
    { inputs: [[94, 20], [98, 1]], outputs: [[109, 1]] },
  ];

  function mobDefBySid(sid) {
    return (getMobs() || []).find((m) => m.sid === sid) || null;
  }

  function petalDefByType(type) {
    return (getPetals() || []).find((p) => p.type === type) || null;
  }

  function isAssemblerMob(mobItem) {
    if (!mobItem) return false;
    const def = (getMobs() || []).find((m) => m.type === mobItem.type);
    return def?.sid === 'assembler' || mobItem.type === 75;
  }

  function populateAssemblerPresets() {
    const select = $('spawn-asm-recipe');
    if (!select) return;
    const prev = select.value;
    const fmt = (pairs) =>
      pairs
        .map(([type, count]) => {
          const def = petalDefByType(type);
          return `${def?.name || '#' + type} ×${count.toLocaleString('en-US')}`;
        })
        .join(' + ');
    select.replaceChildren();
    const randomOpt = document.createElement('option');
    randomOpt.value = '';
    randomOpt.textContent = '随机预设配方（默认）';
    select.append(randomOpt);
    BUILTIN_ASSEMBLER_RECIPES.forEach((rec, idx) => {
      const opt = document.createElement('option');
      opt.value = String(idx);
      opt.textContent = `#${idx}: ${fmt(rec.inputs)} → ${fmt(rec.outputs)}`;
      select.append(opt);
    });
    if (prev && [...select.options].some((o) => o.value === prev)) select.value = prev;
  }

  function renderAssemblerCustomList(kind) {
    const list = kind === 'inputs' ? asmCustomInputs : asmCustomOutputs;
    const container = $(kind === 'inputs' ? 'spawn-asm-inputs' : 'spawn-asm-outputs');
    const addBtn = $(kind === 'inputs' ? 'spawn-asm-add-input' : 'spawn-asm-add-output');
    if (!container) return;
    container.replaceChildren();
    if (addBtn) addBtn.disabled = list.length >= 5;
    if (!list.length) {
      const empty = document.createElement('span');
      empty.className = 'muted spawn-asm-empty';
      empty.textContent = kind === 'inputs' ? '至少添加 1 种消耗花瓣' : '至少添加 1 种产出花瓣';
      container.append(empty);
      return;
    }
    list.forEach((entry, idx) => {
      const def = petalDefByType(entry.type);
      const pill = document.createElement('div');
      pill.className = 'spawn-asm-ing';

      const editBtn = document.createElement('button');
      editBtn.type = 'button';
      editBtn.className = 'spawn-asm-ing-main';
      editBtn.title = '点击修改花瓣、稀有度或数量';
      const iconWrap = document.createElement('span');
      iconWrap.className = 'spawn-asm-ing-icon';
      iconWrap.append(
        gameIcon('petals', { type: entry.type, rarity: entry.rarity, count: 1 }, def, { interactive: false }),
      );
      const label = document.createElement('span');
      label.className = 'spawn-asm-ing-text';
      label.textContent = `${rarities[entry.rarity] || 'R' + entry.rarity} ${def?.name || '#' + entry.type} ×${entry.count.toLocaleString('en-US')}`;
      editBtn.append(iconWrap, label);
      editBtn.addEventListener('click', () => {
        if (!chooseCustomPetal) return;
        chooseCustomPetal({ ...entry }, (picked) => {
          list[idx] = {
            type: picked.type,
            rarity: picked.rarity,
            count: Math.max(1, Math.min(10000000, Math.trunc(Number(picked.count) || 1))),
          };
          renderAssemblerCustomList(kind);
        });
      });

      const delBtn = document.createElement('button');
      delBtn.type = 'button';
      delBtn.className = 'spawn-asm-ing-del';
      delBtn.textContent = '×';
      delBtn.title = '移除';
      delBtn.setAttribute('aria-label', '移除此配方项');
      delBtn.addEventListener('click', () => {
        list.splice(idx, 1);
        renderAssemblerCustomList(kind);
      });

      pill.append(editBtn, delBtn);
      container.append(pill);
    });
  }

  function syncAssemblerPanel() {
    const panel = $('spawn-assembler-panel');
    if (!panel) return;
    const show = isAssemblerMob(item);
    panel.hidden = !show;
    if (!show) return;
    populateAssemblerPresets();
    const isCustom = asmRecipeMode === 'custom';
    $('spawn-asm-mode-preset')?.classList.toggle('active', !isCustom);
    $('spawn-asm-mode-custom')?.classList.toggle('active', isCustom);
    $('spawn-asm-mode-preset')?.setAttribute('aria-pressed', String(!isCustom));
    $('spawn-asm-mode-custom')?.setAttribute('aria-pressed', String(isCustom));
    if ($('spawn-asm-preset-wrap')) $('spawn-asm-preset-wrap').hidden = isCustom;
    if ($('spawn-asm-custom-wrap')) $('spawn-asm-custom-wrap').hidden = !isCustom;
    renderAssemblerCustomList('inputs');
    renderAssemblerCustomList('outputs');
  }

  function initZoneMobWeightsDraft(area) {
    zoneMobWeightsZoneId = area ? area.id : '';
    if (!area || !Array.isArray(area.mobs)) {
      zoneMobWeightsDraft = [];
      return;
    }
    const merged = new Map();
    for (const m of area.mobs) {
      if (!m || !m.sid) continue;
      const w = Number(m.weight ?? 0);
      const dw = Number(m.defaultWeight ?? m.weight ?? 0);
      const def = mobDefBySid(m.sid);
      const displayName = def?.name || m.name || m.sid;
      const existing = merged.get(m.sid);
      if (existing) {
        existing.weight += Number.isFinite(w) ? w : 0;
        existing.defaultWeight += Number.isFinite(dw) ? dw : 0;
        existing.added = existing.added && Boolean(m.added);
      } else {
        merged.set(m.sid, {
          sid: m.sid,
          name: displayName,
          weight: Number.isFinite(w) ? w : 0,
          defaultWeight: Number.isFinite(dw) ? dw : 0,
          added: Boolean(m.added),
        });
      }
    }
    zoneMobWeightsDraft = [...merged.values()].sort(
      (a, b) =>
        (b.weight || 0) - (a.weight || 0) ||
        (b.defaultWeight || 0) - (a.defaultWeight || 0) ||
        a.name.localeCompare(b.name, 'en', { sensitivity: 'base' }),
    );
  }

  function buildMobWeightsOverrideFromDraft() {
    const out = {};
    for (const row of zoneMobWeightsDraft) {
      const w = Number(row.weight);
      if (!Number.isFinite(w) || w < 0 || w > 100000) return null;
      if (row.added) {
        if (w > 0) out[row.sid] = w;
      } else if (Math.abs(w - row.defaultWeight) > 1e-6) {
        out[row.sid] = w;
      }
    }
    return out;
  }

  function updateZoneMobWeightDisplays(container) {
    if (!container) return;
    const total = zoneMobWeightsDraft.reduce((s, r) => s + (r.weight > 0 ? r.weight : 0), 0);
    const totalEl = container.querySelector('.zi-mob-total');
    if (totalEl) {
      const customCount = zoneMobWeightsDraft.filter((r) =>
        r.added ? r.weight > 0 : Math.abs(r.weight - r.defaultWeight) > 1e-6,
      ).length;
      totalEl.textContent =
        total <= 0
          ? '总权重 0（全禁刷）'
          : customCount > 0
            ? `已改 ${customCount} 项 · 自动归一化 100%`
            : '默认占比';
      totalEl.classList.toggle('is-custom', customCount > 0 || total <= 0);
    }
    for (const rowEl of container.querySelectorAll('.zi-mob-row')) {
      const idx = Number(rowEl.dataset.idx);
      const entry = Number.isInteger(idx) ? zoneMobWeightsDraft[idx] : zoneMobWeightsDraft.find((r) => r.sid === rowEl.dataset.sid);
      if (!entry) continue;
      const pct = total > 0 && entry.weight > 0 ? (entry.weight / total) * 100 : 0;
      const pctText = entry.weight <= 0 ? '禁刷' : `${pct >= 10 || pct === 0 ? Math.round(pct) : pct.toFixed(1)}%`;
      const pctEl = rowEl.querySelector('.zi-mob-pct');
      if (pctEl) {
        pctEl.textContent = pctText;
        pctEl.classList.toggle('is-zero', entry.weight <= 0);
      }
      const barFill = rowEl.querySelector('.zi-mob-bar-fill');
      if (barFill) {
        barFill.style.width = `${Math.max(0, Math.min(100, pct))}%`;
      }
      const isDiff = entry.added ? entry.weight > 0 : Math.abs(entry.weight - entry.defaultWeight) > 1e-6;
      rowEl.classList.toggle('is-modified', isDiff);
      rowEl.classList.toggle('is-disabled', entry.weight <= 0);
    }
  }

  function renderZoneMobEditor(container, area) {
    if (!container || !area) return;
    if (zoneMobWeightsZoneId !== area.id) {
      initZoneMobWeightsDraft(area);
    }
    const defTotal = zoneMobWeightsDraft.reduce((s, r) => s + (r.defaultWeight > 0 ? r.defaultWeight : 0), 0) || 1;
    container.replaceChildren();

    const editor = document.createElement('div');
    editor.className = 'zi-mob-editor';

    const head = document.createElement('div');
    head.className = 'zi-mob-head';
    const headLeft = document.createElement('div');
    headLeft.className = 'zi-mob-head-left';
    const headTitle = document.createElement('span');
    headTitle.className = 'zi-mob-title';
    headTitle.textContent = '刷怪占比（按权重）';
    const totalEl = document.createElement('span');
    totalEl.className = 'zi-mob-total';
    headLeft.append(headTitle, totalEl);

    const headBtns = document.createElement('div');
    headBtns.className = 'zi-mob-head-btns';
    const eqBtn = document.createElement('button');
    eqBtn.type = 'button';
    eqBtn.className = 'chip-btn';
    eqBtn.textContent = '均分';
    eqBtn.title = '将当前列表中所有怪物的刷怪占比设为均等';
    eqBtn.addEventListener('click', () => {
      for (const r of zoneMobWeightsDraft) r.weight = 10;
      renderZoneMobEditor(container, area);
    });
    const resetMobBtn = document.createElement('button');
    resetMobBtn.type = 'button';
    resetMobBtn.className = 'chip-btn';
    resetMobBtn.textContent = '默认占比';
    resetMobBtn.title = '恢复此区域的原版默认怪物刷怪占比';
    resetMobBtn.addEventListener('click', () => {
      zoneMobWeightsDraft = zoneMobWeightsDraft
        .filter((r) => !r.added)
        .map((r) => ({ ...r, weight: r.defaultWeight }));
      renderZoneMobEditor(container, area);
    });
    headBtns.append(eqBtn, resetMobBtn);
    head.append(headLeft, headBtns);

    const listEl = document.createElement('div');
    listEl.className = 'zi-mob-list';

    zoneMobWeightsDraft.forEach((entry, idx) => {
      const rowEl = document.createElement('div');
      rowEl.className = 'zi-mob-row';
      rowEl.dataset.idx = String(idx);
      rowEl.dataset.sid = entry.sid;

      const topRow = document.createElement('div');
      topRow.className = 'zi-mob-row-top';

      const nameWrap = document.createElement('div');
      nameWrap.className = 'zi-mob-name-wrap';
      const def = mobDefBySid(entry.sid);
      if (def) {
        const iconWrap = document.createElement('span');
        iconWrap.className = 'zi-mob-row-icon';
        const previewR = def.rarities?.includes(4) ? 4 : (def.rarities?.[0] ?? 0);
        iconWrap.append(gameIcon('mobs', { type: def.type, rarity: previewR, count: 1 }, def, { interactive: false }));
        nameWrap.append(iconWrap);
      }
      const nameEl = document.createElement('span');
      nameEl.className = 'zi-mob-name';
      nameEl.textContent = def?.name || entry.name;
      nameEl.title = entry.added
        ? `${entry.sid}（新增自定义怪物）`
        : `${entry.sid} · 默认权重 ${entry.defaultWeight}（约 ${Math.round((entry.defaultWeight / defTotal) * 100)}%）`;
      nameWrap.append(nameEl);
      if (entry.added) {
        const tag = document.createElement('span');
        tag.className = 'zi-mob-added-tag';
        tag.textContent = '新增';
        nameWrap.append(tag);
      }

      const controls = document.createElement('div');
      controls.className = 'zi-mob-row-controls';

      const pctEl = document.createElement('span');
      pctEl.className = 'zi-mob-pct';

      const input = document.createElement('input');
      input.type = 'number';
      input.min = '0';
      input.max = '100000';
      input.step = 'any';
      input.className = 'zi-mob-weight-input';
      input.value = String(entry.weight);
      input.setAttribute('aria-label', `${nameEl.textContent} 刷怪权重`);
      input.title = '输入任意相对权重（0 = 不刷此怪，数值按比例自动换算百分比）';
      input.addEventListener('input', () => {
        const v = Number(input.value);
        if (input.value.trim() === '') {
          entry.weight = 0;
        } else if (Number.isFinite(v) && v >= 0 && v <= 100000) {
          entry.weight = v;
        }
        updateZoneMobWeightDisplays(editor);
      });

      const actBtn = document.createElement('button');
      actBtn.type = 'button';
      actBtn.className = 'zi-mob-act-btn';
      if (entry.added) {
        actBtn.textContent = '×';
        actBtn.title = '移除此新增怪物';
        actBtn.addEventListener('click', () => {
          zoneMobWeightsDraft = zoneMobWeightsDraft.filter((r) => r.sid !== entry.sid);
          renderZoneMobEditor(container, area);
        });
      } else {
        actBtn.textContent = entry.weight <= 0 ? '↺' : '0';
        actBtn.title = entry.weight <= 0 ? '恢复默认权重' : '设为 0（禁刷此怪）';
        actBtn.addEventListener('click', () => {
          entry.weight = entry.weight <= 0 ? entry.defaultWeight : 0;
          input.value = String(entry.weight);
          actBtn.textContent = entry.weight <= 0 ? '↺' : '0';
          actBtn.title = entry.weight <= 0 ? '恢复默认权重' : '设为 0（禁刷此怪）';
          updateZoneMobWeightDisplays(editor);
        });
      }

      controls.append(pctEl, input, actBtn);
      topRow.append(nameWrap, controls);

      const bar = document.createElement('div');
      bar.className = 'zi-mob-bar';
      const fill = document.createElement('div');
      fill.className = 'zi-mob-bar-fill';
      bar.append(fill);

      rowEl.append(topRow, bar);
      listEl.append(rowEl);
    });

    const addRow = document.createElement('div');
    addRow.className = 'zi-mob-add-row';
    const existingSids = new Set(zoneMobWeightsDraft.map((r) => r.sid));
    const availableCount = (getMobs() || []).filter((m) => m.sid && !existingSids.has(m.sid)).length;
    const addBtn = document.createElement('button');
    addBtn.type = 'button';
    addBtn.className = 'zi-mob-visual-add-btn';
    addBtn.textContent = availableCount > 0 ? `+ 可视化添加怪物到此区域（可选 ${availableCount} 种）` : '所有怪物均已添加';
    addBtn.disabled = availableCount === 0;
    addBtn.addEventListener('click', () => {
      if (!chooseZoneMob) return;
      chooseZoneMob(existingSids, (def) => {
        if (!def || !def.sid || zoneMobWeightsDraft.some((r) => r.sid === def.sid)) return;
        const curTotal = zoneMobWeightsDraft.reduce((s, r) => s + (r.weight > 0 ? r.weight : 0), 0);
        const defaultNewWeight = curTotal > 0 ? Math.max(1, Math.round(curTotal * 0.1)) : 10;
        zoneMobWeightsDraft.push({
          sid: def.sid,
          name: def.name || def.sid,
          weight: defaultNewWeight,
          defaultWeight: 0,
          added: true,
        });
        renderZoneMobEditor(container, area);
      });
    });
    addRow.append(addBtn);

    editor.append(head, listEl, addRow);
    container.append(editor);
    updateZoneMobWeightDisplays(editor);
  }

  function reportZoneStatus(text, error = false) {
    zoneMessage(text, error);
    const el = $('zone-inspector-status');
    if (el) {
      el.textContent = text;
      el.hidden = !text;
      el.classList.toggle('error', Boolean(error));
    }
  }

  function setSidebarMode(mode) {
    sidebarMode = mode === 'zone' ? 'zone' : 'mob';
    const isZone = sidebarMode === 'zone';
    $('spawn-mode-mob')?.classList.toggle('active', !isZone);
    $('spawn-mode-zone')?.classList.toggle('active', isZone);
    $('spawn-mode-mob')?.setAttribute('aria-selected', String(!isZone));
    $('spawn-mode-zone')?.setAttribute('aria-selected', String(isZone));
    if ($('spawn-sidebar-mob')) $('spawn-sidebar-mob').hidden = isZone;
    if ($('spawn-sidebar-zone')) $('spawn-sidebar-zone').hidden = !isZone;
    if ($('map-multiselect-wrap')) $('map-multiselect-wrap').hidden = !isZone;
    if (isZone && $('map-show-zones') && !$('map-show-zones').checked) {
      $('map-show-zones').checked = true;
    }
    renderZoneInspector();
    redraw();
  }

  function getSelectedZones() {
    if (!zoneData?.areas?.length) return [];
    const byId = new Map(zoneData.areas.map((a) => [a.id, a]));
    const list = [];
    for (const id of selectedZoneIds) {
      const area = byId.get(id);
      if (area) list.push(area);
    }
    return list;
  }

  function updateZoneCapacityPreview() {
    const preview = $('zi-cap-preview');
    const selected = getSelectedZones();
    if (!preview || !selected.length) return;
    const dens = parseOptionalNumber($('zi-density'));
    const capOv = parseOptionalNumber($('zi-capacity'));
    let beforeTotal = 0;
    let afterTotal = 0;
    for (const area of selected) {
      beforeTotal += area.capacity;
      if (capOv !== null && Number.isFinite(capOv) && capOv >= 0) {
        afterTotal += Math.min(2000, Math.trunc(capOv));
      } else if (dens !== null && Number.isFinite(dens) && dens >= 0) {
        afterTotal += dens === 0 ? 0 : Math.min(2000, Math.max(1, Math.round(area.defaultCapacity * dens)));
      } else {
        afterTotal += area.capacity;
      }
    }
    if (selected.length === 1) {
      const a = selected[0];
      preview.textContent = afterTotal === a.capacity
        ? `当前上限 ${a.capacity}（默认 ${a.defaultCapacity}）`
        : `预计上限：${a.capacity} → ${afterTotal}（默认 ${a.defaultCapacity}）`;
    } else {
      preview.textContent = afterTotal === beforeTotal
        ? `合计上限 ${beforeTotal}`
        : `预计合计上限：${beforeTotal} → ${afterTotal}`;
    }
    const densVal = dens !== null && Number.isFinite(dens) ? dens : null;
    for (const btn of document.querySelectorAll('[data-zi-density]')) {
      const target = Number(btn.dataset.ziDensity);
      btn.classList.toggle('active', densVal !== null && Math.abs(densVal - target) < 1e-6);
    }
  }

  function renderZoneInspector() {
    const badge = $('spawn-mode-zone-badge');
    if (badge) {
      const ovCount = zoneData?.overrideCount || 0;
      badge.textContent = String(ovCount);
      badge.hidden = ovCount === 0;
    }
    const sideSummary = $('zone-side-summary');
    if (sideSummary && zoneData) {
      sideSummary.textContent = `${zoneData.areas.length} 区 · 存活 ${zoneData.totalPopulation}/${zoneData.totalCapacity} · 已覆写 ${zoneData.overrideCount}`;
    } else if (sideSummary) {
      sideSummary.textContent = '正在加载区域…';
    }
    const selectFilteredBtn = $('zi-select-filtered');
    if (selectFilteredBtn && zoneData) {
      const fl = filteredZones();
      selectFilteredBtn.disabled = !fl.length || zonesLoading;
      selectFilteredBtn.textContent = activeMobChipQuery ? `全选匹配 (${fl.length})` : `全选本图 (${fl.length})`;
    }
    const trimSide = $('zi-trim-map');
    const resetSide = $('zi-reset-map');
    if (trimSide) trimSide.disabled = zonesSaving || zonesLoading || !zoneData;
    if (resetSide) resetSide.disabled = zonesSaving || zonesLoading || !(zoneData?.overrideCount);

    const selected = getSelectedZones();
    const titleEl = $('zone-inspector-title');
    const emptyEl = $('zone-inspector-empty');
    const bodyEl = $('zone-inspector-body');
    const clearBtn = $('zone-inspector-clear');
    const tagsEl = $('zone-inspector-selected-list');
    const statsEl = $('zone-inspector-stats');
    const mobsEl = $('zone-inspector-mobs');
    if (!titleEl || !bodyEl) return;

    if (!selected.length) {
      titleEl.textContent = '点击左侧地图选区';
      if (emptyEl) emptyEl.hidden = false;
      bodyEl.hidden = true;
      if (clearBtn) clearBtn.hidden = true;
      return;
    }
    if (emptyEl) emptyEl.hidden = true;
    bodyEl.hidden = false;
    if (clearBtn) clearBtn.hidden = false;

    const densInput = $('zi-density');
    const rangeInput = $('zi-density-range');
    const capInput = $('zi-capacity');
    const delayInput = $('zi-delay');
    const diffInput = $('zi-diff');
    const saveBtn = $('zi-save');
    const resetBtn = $('zi-reset');

    if (selected.length === 1) {
      const area = selected[0];
      titleEl.textContent = `区域 ${area.id}`;
      if (tagsEl) tagsEl.hidden = true;
      if (statsEl) {
        const statusText = area.capacity === 0 ? '已禁刷' : area.override ? '已自定义' : '默认配置';
        const statusClass = area.capacity === 0 ? 'disabled' : area.override ? 'custom' : '';
        statsEl.replaceChildren();
        const items = [
          `存活 ${area.population} / 上限 ${area.capacity}`,
          `默认 ${area.defaultCapacity}`,
          `难度 ${area.effectiveDifficulty}${area.effectiveDifficulty !== area.difficulty ? ` (原 ${area.difficulty})` : ''}`,
        ];
        for (const txt of items) {
          const span = document.createElement('span');
          span.className = 'zi-stat-pill';
          span.textContent = txt;
          statsEl.append(span);
        }
        if (area.blockedAttempts > 0 && area.population < area.capacity) {
          const warn = document.createElement('span');
          warn.className = 'zi-stat-pill warn';
          warn.textContent = `物理空间受限（阻塞 ${area.blockedAttempts} 次）`;
          warn.title = '当前区域怪物体型总面积已接近房间物理上限，继续拉高倍率只会增加碰撞重试开销并挤偏成更小的低稀有度怪';
          statsEl.append(warn);
        }
        const st = document.createElement('span');
        st.className = `zone-status-pill ${statusClass}`.trim();
        st.textContent = statusText;
        statsEl.append(st);
      }
      if (mobsEl) {
        renderZoneMobEditor(mobsEl, area);
      }
      const ov = area.override || {};
      if (densInput) {
        densInput.value = ov.densityScale !== undefined && ov.densityScale !== null ? String(ov.densityScale) : '';
        densInput.placeholder = '默认 1.0';
      }
      if (rangeInput) {
        const rv = ov.densityScale !== undefined && ov.densityScale !== null ? ov.densityScale : 1;
        rangeInput.value = String(Math.max(0, Math.min(4, rv)));
      }
      if (capInput) {
        capInput.value = ov.capacityOverride !== undefined && ov.capacityOverride !== null ? String(ov.capacityOverride) : '';
        capInput.placeholder = `默认 ${area.defaultCapacity}`;
      }
      if (delayInput) {
        delayInput.value = ov.extraSpawnDelay !== undefined && ov.extraSpawnDelay !== null ? String(ov.extraSpawnDelay) : '';
        delayInput.placeholder = `默认 ${area.extraSpawnDelay}`;
      }
      if (diffInput) {
        diffInput.value = ov.difficultyOffset !== undefined && ov.difficultyOffset !== null ? String(ov.difficultyOffset) : '';
        diffInput.placeholder = '0';
      }
      if (saveBtn) {
        saveBtn.textContent = '保存此区域';
        saveBtn.disabled = zonesSaving;
      }
      if (resetBtn) {
        resetBtn.textContent = '恢复默认';
        resetBtn.disabled = zonesSaving || !area.override;
      }
    } else {
      titleEl.textContent = `已选 ${selected.length} 个区域（批量）`;
      if (tagsEl) {
        tagsEl.hidden = false;
        tagsEl.replaceChildren(
          ...selected.slice(0, 12).map((area) => {
            const btn = document.createElement('button');
            btn.type = 'button';
            btn.className = 'chip-btn zi-sel-tag';
            btn.textContent = `${area.id} ×`;
            btn.title = '点击取消选中此区域';
            btn.addEventListener('click', () => {
              selectedZoneIds.delete(area.id);
              if (selectedZoneId === area.id) {
                selectedZoneId = [...selectedZoneIds][0] || '';
              }
              renderZones();
              renderZoneInspector();
              redraw();
            });
            return btn;
          }),
          ...(selected.length > 12 ? [(() => {
            const more = document.createElement('span');
            more.className = 'muted';
            more.textContent = `等 ${selected.length} 个`;
            return more;
          })()] : []),
        );
      }
      if (statsEl) {
        const pop = selected.reduce((s, a) => s + a.population, 0);
        const cap = selected.reduce((s, a) => s + a.capacity, 0);
        const def = selected.reduce((s, a) => s + a.defaultCapacity, 0);
        const ovCnt = selected.filter((a) => a.override).length;
        statsEl.replaceChildren();
        for (const txt of [`合计存活 ${pop}/${cap}`, `默认合计 ${def}`, `已覆写 ${ovCnt} 区`]) {
          const span = document.createElement('span');
          span.className = 'zi-stat-pill';
          span.textContent = txt;
          statsEl.append(span);
        }
      }
      if (mobsEl) {
        const counts = new Map();
        for (const a of selected) {
          for (const m of a.mobs) counts.set(m.name || m.sid, (counts.get(m.name || m.sid) || 0) + 1);
        }
        mobsEl.replaceChildren(
          ...[...counts.entries()].sort((a, b) => b[1] - a[1]).slice(0, 6).map(([name, cnt]) => {
            const pill = document.createElement('span');
            pill.className = 'zi-mob-pill';
            pill.textContent = `${name} (${cnt}区)`;
            return pill;
          }),
        );
      }
      if (densInput) { densInput.value = ''; densInput.placeholder = '留空不改'; }
      if (rangeInput) rangeInput.value = '1';
      if (capInput) { capInput.value = ''; capInput.placeholder = '留空不改'; }
      if (delayInput) { delayInput.value = ''; delayInput.placeholder = '留空不改'; }
      if (diffInput) { diffInput.value = ''; diffInput.placeholder = '留空不改'; }
      if (saveBtn) {
        saveBtn.textContent = `批量应用到已选 (${selected.length})`;
        saveBtn.disabled = zonesSaving;
      }
      if (resetBtn) {
        resetBtn.textContent = '批量恢复默认';
        resetBtn.disabled = zonesSaving || !selected.some((a) => a.override);
      }
    }
    updateZoneCapacityPreview();
  }

  function hoverPoint(position) {
    const hud = $('map-hover-hud');
    const zone = position && $('map-show-zones')?.checked ? findContainingZone(position) : null;
    const nextId = zone ? zone.id : '';
    if (nextId !== hoveredZoneId) {
      hoveredZoneId = nextId;
      redraw();
    }
    if (!hud) return;
    if (!zone) {
      hud.hidden = true;
      return;
    }
    const mobsText = formatMobs(zone.mobs);
    const multTag = zone.capacity === 0
      ? ' · 禁刷'
      : zone.override?.densityScale != null
        ? ` · ×${zone.override.densityScale}`
        : zone.override?.capacityOverride != null
          ? ` · 定额 ${zone.override.capacityOverride}`
          : '';
    const blockedTag = zone.blockedAttempts > 0 && zone.population < zone.capacity ? ' · 空间受限' : '';
    hud.textContent = `${zone.id} · ${mobsText} · 难度 ${zone.effectiveDifficulty} · 存活 ${zone.population}/${zone.capacity}${multTag}${blockedTag}`;
    hud.hidden = false;
  }

  function pointInPolygon(px, py, pts) {
    if (!Array.isArray(pts) || pts.length < 3) return false;
    let insidePoly = false;
    for (let i = 0, j = pts.length - 1; i < pts.length; j = i++) {
      const xi = pts[i][0];
      const yi = pts[i][1];
      const xj = pts[j][0];
      const yj = pts[j][1];
      if (((yi > py) !== (yj > py)) && px < ((xj - xi) * (py - yi)) / (yj - yi) + xi) {
        insidePoly = !insidePoly;
      }
    }
    return insidePoly;
  }

  function findContainingZone(position) {
    if (!position || !zoneData?.areas?.length) return null;
    let best = null;
    let bestArea = Infinity;
    for (const area of zoneData.areas) {
      const b = area.bounds;
      if (area.pointSpawn) {
        const dx = position.x - area.center[0];
        const dy = position.y - area.center[1];
        if (dx * dx + dy * dy <= 160 * 160 && 1 < bestArea) {
          best = area;
          bestArea = 1;
        }
        continue;
      }
      if (position.x < b.minX || position.x > b.maxX || position.y < b.minY || position.y > b.maxY) {
        continue;
      }
      if (pointInPolygon(position.x, position.y, area.points)) {
        const a = Math.max(1, area.area || (b.maxX - b.minX) * (b.maxY - b.minY));
        if (a < bestArea) {
          best = area;
          bestArea = a;
        }
      }
    }
    return best;
  }

  function filteredZones() {
    if (!zoneData?.areas) return [];
    const query = ($('zone-search')?.value || '').trim().toLowerCase();
    const minDiffRaw = $('zone-diff-min')?.value ?? '';
    const maxDiffRaw = $('zone-diff-max')?.value ?? '';
    const minDiff = minDiffRaw === '' ? null : Number(minDiffRaw);
    const maxDiff = maxDiffRaw === '' ? null : Number(maxDiffRaw);
    const onlyOverridden = Boolean($('zone-only-overridden')?.checked);
    return zoneData.areas.filter((area) => {
      if (onlyOverridden && !area.override) return false;
      if (minDiff !== null && Number.isFinite(minDiff) && area.difficulty < minDiff) return false;
      if (maxDiff !== null && Number.isFinite(maxDiff) && area.difficulty > maxDiff) return false;
      if (query) {
        const hay = [
          area.id,
          ...area.mobs.map((m) => `${m.sid} ${m.name}`),
        ].join(' ').toLowerCase();
        for (const term of query.split(/\s+/).filter(Boolean)) {
          if (!hay.includes(term)) return false;
        }
      }
      return true;
    });
  }

  function renderZoneChips() {
    const containers = [$('spawn-zone-chips'), $('spawn-zone-chips-side')].filter(Boolean);
    if (!containers.length) return;
    if (!zoneData?.areas?.length) {
      for (const c of containers) c.replaceChildren();
      return;
    }
    const presets = [];
    const mapId = zoneData.map;
    if (mapId === 'ant_hell') {
      presets.push(
        { label: '全部', q: '' },
        { label: '火蚁', q: 'fire_ant' },
        { label: '白蚁', q: 'termite' },
        { label: '普通蚁', q: 'ant_soldier' },
        { label: '蚁后', q: 'queen' },
        { label: '白蚁主脑', q: 'overmind' },
        { label: '蚁卵', q: 'egg' },
      );
    } else {
      const counts = new Map();
      const labels = new Map();
      for (const area of zoneData.areas) {
        for (const m of area.mobs) {
          counts.set(m.sid, (counts.get(m.sid) || 0) + 1);
          if (!labels.has(m.sid)) labels.set(m.sid, m.name || m.sid);
        }
      }
      presets.push({ label: '全部', q: '' });
      const top = [...counts.entries()]
        .sort((a, b) => b[1] - a[1])
        .slice(0, 8);
      for (const [sid] of top) {
        presets.push({ label: labels.get(sid) || sid, q: sid });
      }
    }
    for (const container of containers) {
      const nodes = [];
      if (container.id === 'spawn-zone-chips') {
        const labelNode = document.createElement('span');
        labelNode.className = 'muted';
        labelNode.textContent = '快捷筛选：';
        nodes.push(labelNode);
      }
      for (const preset of presets) {
        const btn = document.createElement('button');
        btn.type = 'button';
        btn.className = 'chip-btn';
        if (activeMobChipQuery === preset.q) btn.classList.add('active');
        btn.textContent = preset.label;
        btn.addEventListener('click', () => {
          activeMobChipQuery = preset.q;
          if ($('zone-search')) $('zone-search').value = preset.q;
          renderZoneChips();
          renderZones();
          renderZoneInspector();
          redraw();
        });
        nodes.push(btn);
      }
      container.replaceChildren(...nodes);
    }
  }

  function formatMobs(mobs) {
    if (!Array.isArray(mobs) || !mobs.length) return '—';
    const active = mobs.filter((m) => (m.weight || 0) > 0);
    if (!active.length) return '已全禁刷';
    const total = active.reduce((s, m) => s + m.weight, 0) || 1;
    const sorted = [...active].sort((a, b) => b.weight - a.weight);
    const shown = sorted.slice(0, 4).map((m) => `${m.name || m.sid} ${Math.round((m.weight / total) * 100)}%`);
    return sorted.length > 4 ? `${shown.join('、')} 等 ${sorted.length} 种` : shown.join('、');
  }

  function parseOptionalNumber(input) {
    if (!input || input.value.trim() === '') return null;
    const val = Number(input.value);
    return Number.isFinite(val) ? val : NaN;
  }

  function renderZones() {
    const summary = $('spawn-zones-summary');
    const tbody = $('spawn-zones-list');
    const empty = $('spawn-zones-empty');
    const filterCount = $('zone-filter-count');
    const batchApply = $('zone-batch-apply');
    const batchReset = $('zone-batch-reset');
    if (!tbody) return;
    if (!zoneData) {
      if (summary) summary.textContent = '0 区域';
      if (filterCount) filterCount.textContent = '';
      if (batchApply) batchApply.disabled = true;
      if (batchReset) batchReset.disabled = true;
      tbody.replaceChildren();
      if (empty) empty.hidden = false;
      return;
    }
    if (summary) {
      summary.textContent =
        `${zoneData.areas.length} 区域 · 存活 ${zoneData.totalPopulation} / 上限 ${zoneData.totalCapacity}` +
        `（默认 ${zoneData.totalDefaultCapacity}）· 已覆写 ${zoneData.overrideCount}`;
    }
    const list = filteredZones();
    if (filterCount) filterCount.textContent = `匹配 ${list.length} / ${zoneData.areas.length} 个区域`;
    if (batchApply) {
      batchApply.disabled = zonesSaving || zonesLoading || !list.length;
      batchApply.textContent = `应用到筛选区域 (${list.length})`;
    }
    if (batchReset) {
      batchReset.disabled = zonesSaving || zonesLoading || !list.some((a) => a.override);
    }
    const trimMapBtn = $('trim-map-spawn-zones');
    if (trimMapBtn) trimMapBtn.disabled = zonesSaving || zonesLoading;
    const resetMapBtn = $('reset-map-spawn-zones');
    if (resetMapBtn) resetMapBtn.disabled = zonesSaving || zonesLoading || !zoneData.overrideCount;
    if (empty) empty.hidden = list.length > 0;
    tbody.replaceChildren(
      ...list.map((area) => {
        const tr = document.createElement('tr');
        tr.dataset.zoneId = area.id;
        if (selectedZoneIds.has(area.id) || area.id === selectedZoneId) tr.classList.add('selected');
        if (area.override) tr.classList.add('overridden');

        const idCell = document.createElement('td');
        idCell.dataset.label = '区域 ID';
        const idCode = document.createElement('code');
        idCode.textContent = area.id;
        idCell.append(idCode);
        const meta = document.createElement('div');
        meta.className = 'muted';
        meta.textContent = `密度 ${area.density} · 面积 ${Math.round(area.area / 10000)}w`;
        idCell.append(meta);

        const diffCell = document.createElement('td');
        diffCell.dataset.label = '难度';
        diffCell.textContent = area.effectiveDifficulty === area.difficulty
          ? String(area.difficulty)
          : `${area.effectiveDifficulty} (${area.difficulty})`;

        const mobsCell = document.createElement('td');
        mobsCell.dataset.label = '怪物池';
        mobsCell.className = 'zone-mobs-cell';
        mobsCell.textContent = formatMobs(area.mobs);
        mobsCell.title = area.mobs.map((m) => `${m.sid}: ${m.weight}`).join(', ');

        const popCell = document.createElement('td');
        popCell.dataset.label = '存活 / 上限';
        popCell.textContent = `${area.population} / ${area.capacity} (${area.defaultCapacity})`;
        if (area.capacity === 0) {
          const pill = document.createElement('span');
          pill.className = 'zone-status-pill disabled';
          pill.textContent = '禁用';
          popCell.append(pill);
        } else if (area.population > area.capacity) {
          const pill = document.createElement('span');
          pill.className = 'zone-status-pill over';
          pill.textContent = `超额 +${area.population - area.capacity}`;
          popCell.append(pill);
        } else if (area.override) {
          const pill = document.createElement('span');
          pill.className = 'zone-status-pill custom';
          pill.textContent = '已覆写';
          popCell.append(pill);
        }

        const makeInput = (type, attrs, val) => {
          const inp = document.createElement('input');
          inp.type = type;
          for (const [k, v] of Object.entries(attrs)) inp[k] = v;
          if (val !== undefined && val !== null) inp.value = String(val);
          return inp;
        };

        const ov = area.override || {};
        const densInput = makeInput('number', { min: '0', max: '50', step: 'any', placeholder: '1.0' }, ov.densityScale);
        const capInput = makeInput('number', { min: '0', max: '2000', step: '1', placeholder: String(area.defaultCapacity) }, ov.capacityOverride);
        const delayInput = makeInput('number', { min: '0', max: '3600', step: '1', placeholder: String(area.extraSpawnDelay) }, ov.extraSpawnDelay);
        const diffInput = makeInput('number', { min: '-100', max: '100', step: '1', placeholder: '0' }, ov.difficultyOffset);

        const densCell = document.createElement('td');
        densCell.dataset.label = '密度倍率';
        densCell.append(densInput);
        const capCell = document.createElement('td');
        capCell.dataset.label = '固定上限';
        capCell.append(capInput);
        const delayCell = document.createElement('td');
        delayCell.dataset.label = '延迟(秒)';
        delayCell.append(delayInput);
        const diffOffCell = document.createElement('td');
        diffOffCell.dataset.label = '难度偏移';
        diffOffCell.append(diffInput);

        const actionsCell = document.createElement('td');
        actionsCell.dataset.label = '操作';
        actionsCell.className = 'zone-actions-cell';
        const locateBtn = document.createElement('button');
        locateBtn.type = 'button';
        locateBtn.className = 'chip-btn';
        locateBtn.textContent = '定位';
        locateBtn.addEventListener('click', () => {
          selectedZoneId = area.id;
          selectedZoneIds = new Set([area.id]);
          setSidebarMode('zone');
          if (area.center) focus({ x: area.center[0], y: area.center[1] });
          renderZones();
          redraw();
          $('spawn-view')?.scrollIntoView({ behavior: 'smooth', block: 'start' });
        });
        const saveBtn = document.createElement('button');
        saveBtn.type = 'button';
        saveBtn.className = 'chip-btn';
        saveBtn.textContent = '保存';
        saveBtn.disabled = zonesSaving;
        saveBtn.addEventListener('click', () => {
          const densityScale = parseOptionalNumber(densInput);
          const capacityOverride = parseOptionalNumber(capInput);
          const extraSpawnDelay = parseOptionalNumber(delayInput);
          const difficultyOffset = parseOptionalNumber(diffInput);
          if ([densityScale, capacityOverride, extraSpawnDelay, difficultyOffset].some(Number.isNaN)) {
            zoneMessage('请输入有效的数字。', true);
            return;
          }
          const payload = { id: area.id };
          if (densityScale !== null) payload.densityScale = densityScale;
          if (capacityOverride !== null) payload.capacityOverride = Math.trunc(capacityOverride);
          if (extraSpawnDelay !== null) payload.extraSpawnDelay = extraSpawnDelay;
          if (difficultyOffset !== null) payload.difficultyOffset = difficultyOffset;
          if (ov.mobWeights && Object.keys(ov.mobWeights).length > 0) {
            payload.mobWeights = ov.mobWeights;
          }
          saveZoneChanges({
            updates: [payload],
            trimExcess: Boolean($('zone-batch-trim')?.checked),
          }, `已保存区域 ${area.id} 设置。`);
        });
        const resetBtn = document.createElement('button');
        resetBtn.type = 'button';
        resetBtn.className = 'chip-btn';
        resetBtn.textContent = '重置';
        resetBtn.disabled = zonesSaving || !area.override;
        resetBtn.addEventListener('click', () => {
          saveZoneChanges({
            clearIds: [area.id],
            trimExcess: Boolean($('zone-batch-trim')?.checked),
          }, `已恢复区域 ${area.id} 为默认设置。`);
        });
        actionsCell.append(locateBtn, saveBtn, resetBtn);

        tr.append(idCell, diffCell, mobsCell, popCell, densCell, capCell, delayCell, diffOffCell, actionsCell);
        return tr;
      }),
    );
  }

  async function loadZones() {
    if (!map || zonesLoading) return;
    const mapId = map.id;
    zonesLoading = true;
    renderZones();
    try {
      const data = await api('maps/' + encodeURIComponent(mapId) + '/spawn-areas');
      if (map?.id !== mapId) return;
      zoneData = data;
      zoneMobWeightsZoneId = '';
      const validIds = new Set((data.areas || []).map((a) => a.id));
      selectedZoneIds = new Set([...selectedZoneIds].filter((id) => validIds.has(id)));
      if (selectedZoneId && !validIds.has(selectedZoneId)) {
        selectedZoneId = [...selectedZoneIds][0] || '';
      }
      renderZoneChips();
      renderZones();
      renderZoneInspector();
      redraw();
    } catch (error) {
      if (map?.id === mapId) {
        reportZoneStatus(error.message, true);
      }
    } finally {
      zonesLoading = false;
      renderZones();
      renderZoneInspector();
    }
  }

  async function saveZoneChanges(body, okText) {
    if (!map || !zoneData || zonesSaving) return;
    const mapId = map.id;
    zonesSaving = true;
    renderZones();
    renderZoneInspector();
    reportZoneStatus('');
    try {
      const result = await api('maps/' + encodeURIComponent(mapId) + '/spawn-areas', {
        method: 'PUT',
        body: JSON.stringify({ version: zoneData.settingsVersion, ...body }),
      });
      if (map?.id !== mapId) return;
      await loadZones();
      const suffix = result.trimmed ? `（已裁剪 ${result.trimmed} 只超额野生怪）` : '';
      reportZoneStatus(okText + suffix);
      toast?.(okText + suffix);
      onAuditChanged?.();
      onSettingsChanged?.();
    } catch (error) {
      reportZoneStatus(error.message, true);
    } finally {
      zonesSaving = false;
      renderZones();
      renderZoneInspector();
    }
  }

  async function trimMapZones() {
    if (!map || zonesSaving) return;
    const mapId = map.id;
    zonesSaving = true;
    renderZones();
    renderZoneInspector();
    reportZoneStatus('');
    try {
      const result = await api('maps/' + encodeURIComponent(mapId) + '/trim-spawn-areas', {
        method: 'POST',
        body: JSON.stringify({ includeRare: false }),
      });
      if (map?.id !== mapId) return;
      await loadZones();
      const msg = `已裁剪 ${mapName(mapId)} 超额普通野生怪共 ${result.trimmed} 只。`;
      reportZoneStatus(msg);
      toast?.(msg);
      onAuditChanged?.();
    } catch (error) {
      reportZoneStatus(error.message, true);
    } finally {
      zonesSaving = false;
      renderZones();
      renderZoneInspector();
    }
  }

  function updateSubmit() {
    $('spawn-submit').disabled = sending || busy || undoing || !map || !inside(point) || !item;
    $('spawn-submit').textContent = sending ? '正在生成…' : '刷怪';
    const undoBtn = $('spawn-undo');
    if (undoBtn) {
      undoBtn.hidden = !lastSpawnAuditId;
      undoBtn.disabled = sending || busy || undoing;
      undoBtn.textContent = undoing ? '正在撤销…' : '撤销上次刷怪';
    }
  }
  function selectPoint(position, eventOrSync = true) {
    const isEvent = eventOrSync && typeof eventOrSync === 'object';
    const syncInputs = isEvent ? true : Boolean(eventOrSync);
    const zone = findContainingZone(position);
    if (sidebarMode === 'zone' && isEvent) {
      if (zone) {
        const multi = Boolean($('map-zone-multiselect')?.checked || eventOrSync.shiftKey || eventOrSync.ctrlKey || eventOrSync.metaKey);
        if (multi) {
          if (selectedZoneIds.has(zone.id)) selectedZoneIds.delete(zone.id);
          else selectedZoneIds.add(zone.id);
          selectedZoneId = selectedZoneIds.has(zone.id) ? zone.id : ([...selectedZoneIds][0] || '');
        } else {
          selectedZoneId = zone.id;
          selectedZoneIds = new Set([zone.id]);
        }
        reportZoneStatus('');
        renderZones();
        renderZoneInspector();
        const zoneHint = ` · 区域 ${zone.id}（难度 ${zone.effectiveDifficulty}，${zone.population}/${zone.capacity}）`;
        $('map-position').textContent = `X ${position.x.toFixed(1)}  Y ${position.y.toFixed(1)}${zoneHint}`;
        redraw();
      }
      return;
    }
    point = position;
    if (syncInputs) {
      $('spawn-x').value = position ? position.x.toFixed(1) : '';
      $('spawn-y').value = position ? position.y.toFixed(1) : '';
    }
    if (zone) {
      selectedZoneId = zone.id;
      selectedZoneIds = new Set([zone.id]);
      renderZones();
      renderZoneInspector();
    }
    const zoneHint = zone
      ? ` · 区域 ${zone.id}（难度 ${zone.effectiveDifficulty}，${zone.population}/${zone.capacity}）`
      : '';
    $('map-position').textContent = position
      ? `X ${position.x.toFixed(1)}  Y ${position.y.toFixed(1)}${zoneHint}`
      : '尚未选择坐标';
    updateSubmit();
    redraw();
  }
  function placeRareMobMarkers(view) {
    const layer = $('spawn-rare-markers');
    if (!layer) return;
    const visible = Boolean(map && $('map-show-rare-mobs')?.checked);
    layer.hidden = !visible;
    if (!visible || !view) return;
    for (const { marker, position } of rareMarkerNodes.values()) {
      marker.style.left = `${view.x + position.x * view.scale}px`;
      marker.style.top = `${view.y + position.y * view.scale}px`;
    }
  }

  function renderRareMobs() {
    const layer = $('spawn-rare-markers');
    const list = $('spawn-rare-mobs');
    const toolbarBadge = $('map-rare-count');
    const listBadge = $('spawn-rare-list-count');
    if (toolbarBadge) {
      toolbarBadge.textContent = String(rareMobs.length);
      toolbarBadge.hidden = rareMobs.length === 0;
    }
    if (listBadge) listBadge.textContent = String(rareMobs.length);

    if (layer) {
      const currentIds = new Set(rareMobs.map((m) => m.id));
      for (const [id, entry] of rareMarkerNodes) {
        if (currentIds.has(id)) continue;
        entry.marker.remove();
        rareMarkerNodes.delete(id);
      }
      for (const mob of rareMobs) {
        let entry = rareMarkerNodes.get(mob.id);
        if (!entry) {
          const marker = gameIcon('mobs', mob, mob);
          marker.tabIndex = -1;
          marker.addEventListener('click', (event) => {
            event.stopPropagation();
            const current = rareMarkerNodes.get(mob.id);
            if (!current) return;
            const target = { x: current.position.x, y: current.position.y };
            selectPoint(target);
            focus(target);
          });
          layer.append(marker);
          entry = { marker, position: mob.position };
          rareMarkerNodes.set(mob.id, entry);
        }
        entry.position = mob.position;
        const coords = `X ${Math.round(mob.position.x)} · Y ${Math.round(mob.position.y)}`;
        entry.marker.title = `${rarities[mob.rarity] || `#${mob.rarity}`} ${mob.name} · ${coords}`;
      }
    }

    if (list) {
      if (!rareMobs.length) {
        const empty = document.createElement('p');
        empty.className = 'muted';
        empty.textContent = '当前地图暂无存活的 S+ 稀有怪';
        list.replaceChildren(empty);
      } else {
        const sorted = [...rareMobs].sort((a, b) => (b.rarity - a.rarity) || a.name.localeCompare(b.name));
        list.replaceChildren(
          ...sorted.map((mob) => {
            const btn = document.createElement('button');
            btn.type = 'button';
            btn.className = 'spawn-player-btn spawn-rare-btn';
            const main = document.createElement('span');
            main.className = 'spawn-player-main';
            const icon = gameIcon('mobs', mob, mob, { interactive: false });
            icon.setAttribute('aria-hidden', 'true');
            main.append(icon, `${rarities[mob.rarity] || `#${mob.rarity}`} ${mob.name}`);
            const coords = document.createElement('span');
            coords.className = 'spawn-player-coords';
            coords.textContent = `${Math.round(mob.position.x)}, ${Math.round(mob.position.y)}`;
            btn.append(main, coords);
            btn.title = `定位到 ${rarities[mob.rarity] || ''} ${mob.name} 并填入坐标`;
            btn.addEventListener('click', () => {
              const target = { x: mob.position.x, y: mob.position.y };
              selectPoint(target);
              focus(target);
            });
            return btn;
          }),
        );
      }
    }
    placeRareMobMarkers(viewport.view);
  }

  async function fetchRareMobsFallback(mapId) {
    try {
      const response = await fetch('/world/mobs/' + encodeURIComponent(mapId));
      if (!response.ok) return [];
      const data = await response.json();
      return Array.isArray(data.mobs) ? data.mobs : [];
    } catch {
      return [];
    }
  }

  function renderPlayers() {
    const container = $('spawn-players');
    const countNode = $('spawn-players-count');
    if (countNode) countNode.textContent = String(players.length);
    if (!container) return;
    if (!players.length) {
      const empty = document.createElement('p');
      empty.className = 'muted';
      empty.textContent = '当前地图暂无在线玩家';
      container.replaceChildren(empty);
      return;
    }
    container.replaceChildren(
      ...players.map((player) => {
        const btn = document.createElement('button');
        btn.type = 'button';
        btn.className = 'spawn-player-btn';
        const main = document.createElement('span');
        main.className = 'spawn-player-main';
        const dot = document.createElement('i');
        dot.className = 'dot';
        if (!player.alive) dot.style.background = '#9aa7a0';
        main.append(dot, `${player.name || '未命名'} (Lv.${player.level})`);
        const coords = document.createElement('span');
        coords.className = 'spawn-player-coords';
        coords.textContent = `${Math.round(player.x)}, ${Math.round(player.y)}`;
        btn.append(main, coords);
        btn.title = `定位到 ${player.name || player.id} 并填入坐标`;
        btn.addEventListener('click', () => {
          const target = { x: player.x, y: player.y };
          selectPoint(target);
          focus(target);
        });
        return btn;
      }),
    );
  }
  function renderRecent() {
    const card = $('spawn-recent-card');
    const container = $('spawn-recent');
    if (!card || !container) return;
    card.hidden = !recent.length;
    container.replaceChildren(
      ...recent.map((entry) => {
        const def = getMobs().find((m) => m.type === entry.type);
        const btn = document.createElement('button');
        btn.type = 'button';
        btn.className = 'chip-btn';
        btn.textContent = `${rarities[entry.rarity]} ${def?.name || '#' + entry.type} ×${entry.count}`;
        btn.addEventListener('click', () => setItem(entry));
        return btn;
      }),
    );
  }
  function recordRecent(value) {
    const key = `${value.type}:${value.rarity}:${value.count}`;
    const existing = recent.findIndex((e) => `${e.type}:${e.rarity}:${e.count}` === key);
    if (existing >= 0) recent.splice(existing, 1);
    recent.unshift({ ...value });
    if (recent.length > 6) recent.pop();
    renderRecent();
  }
  function drawOverlay(context, view) {
    if ($('map-show-zones')?.checked && zoneData?.areas?.length) {
      const visibleIds = new Set(filteredZones().map((a) => a.id));
      for (const area of zoneData.areas) {
        const selected = selectedZoneIds.has(area.id) || area.id === selectedZoneId;
        const hovered = area.id === hoveredZoneId;
        if (!visibleIds.has(area.id) && !selected && !hovered) continue;
        const disabled = area.capacity === 0;
        const over = area.population > area.capacity;
        const overridden = Boolean(area.override);
        const fill = selected
          ? 'rgba(14, 165, 233, 0.34)'
          : hovered
            ? 'rgba(56, 189, 248, 0.22)'
            : disabled
              ? 'rgba(107, 114, 128, 0.24)'
              : over
                ? 'rgba(239, 68, 68, 0.24)'
                : overridden
                  ? 'rgba(245, 158, 11, 0.26)'
                  : 'rgba(16, 185, 129, 0.11)';
        const stroke = selected
          ? '#0284c7'
          : hovered
            ? '#38bdf8'
            : disabled
              ? '#6b7280'
              : over
                ? '#dc2626'
                : overridden
                  ? '#d97706'
                  : 'rgba(16, 185, 129, 0.55)';
        if (area.pointSpawn || !area.points || area.points.length < 3) {
          const cx = area.center[0] * view.scale + view.x;
          const cy = area.center[1] * view.scale + view.y;
          context.beginPath();
          context.arc(cx, cy, selected ? 9 : hovered ? 8 : 6, 0, Math.PI * 2);
          context.fillStyle = fill;
          context.fill();
          context.strokeStyle = stroke;
          context.lineWidth = selected ? 2.5 : hovered ? 2 : 1.5;
          context.stroke();
        } else {
          context.beginPath();
          for (let i = 0; i < area.points.length; ++i) {
            const px = area.points[i][0] * view.scale + view.x;
            const py = area.points[i][1] * view.scale + view.y;
            if (i === 0) context.moveTo(px, py);
            else context.lineTo(px, py);
          }
          context.closePath();
          context.fillStyle = fill;
          context.fill();
          context.strokeStyle = stroke;
          context.lineWidth = selected ? 2.5 : hovered ? 2 : 1;
          context.stroke();
        }
        const bw = (area.bounds.maxX - area.bounds.minX) * view.scale;
        const showZoneLabels = $("map-show-zone-labels")?.checked !== false;
        if (selected || hovered || (showZoneLabels && (overridden || bw >= 52))) {
          const cx = area.center[0] * view.scale + view.x;
          const cy = area.center[1] * view.scale + view.y;
          const suffix = area.capacity === 0
            ? ' 禁'
            : area.override?.densityScale != null
              ? ` ×${area.override.densityScale}`
              : '';
          const tag = `${area.population}/${area.capacity}${suffix}`;
          context.font = selected ? '700 11px system-ui, sans-serif' : '600 10px system-ui, sans-serif';
          const tw = context.measureText(tag).width;
          context.fillStyle = selected
            ? 'rgba(2, 132, 199, 0.92)'
            : overridden
              ? 'rgba(180, 83, 9, 0.86)'
              : 'rgba(15, 24, 19, 0.68)';
          context.fillRect(cx - tw / 2 - 3, cy - 7, tw + 6, 14);
          context.fillStyle = '#ffffff';
          context.textAlign = 'center';
          context.textBaseline = 'middle';
          context.fillText(tag, cx, cy);
        }
      }
    }
    const marker = (position, color, radius) => {
      context.beginPath();
      context.arc(position.x * view.scale + view.x, position.y * view.scale + view.y, radius, 0, Math.PI * 2);
      context.fillStyle = color;
      context.fill();
      context.strokeStyle = '#fff';
      context.lineWidth = 1.5;
      context.stroke();
    };
    for (const checkpoint of map.checkpoints) marker(checkpoint, '#e4a51d', 4);
    for (const warp of map.warps) marker(warp, '#6552ac', 4);
    marker(map.spawn, '#f9fcfa', 5);
    for (const position of lastSpawn) marker(position, '#d35745', 4);
    const showPlayerNames = $('map-show-players')?.checked !== false;
    for (const player of players) {
      const px = player.x * view.scale + view.x;
      const py = player.y * view.scale + view.y;
      marker(player, player.alive ? '#10b981' : '#8e9c95', 5.5);
      if (!showPlayerNames) continue;
      const label = player.name || player.id.slice(0, 6);
      context.font = '600 11px system-ui, sans-serif';
      const w = context.measureText(label).width;
      context.fillStyle = 'rgba(15, 24, 19, 0.78)';
      context.fillRect(px - w / 2 - 4, py - 21, w + 8, 15);
      context.fillStyle = '#ffffff';
      context.textAlign = 'center';
      context.textBaseline = 'middle';
      context.fillText(label, px, py - 13.5);
    }
    if (point) {
      const x = point.x * view.scale + view.x;
      const y = point.y * view.scale + view.y;
      context.lineWidth = 4;
      for (const stroke of ['#fff', '#a32e36']) {
        context.strokeStyle = stroke;
        context.beginPath();
        context.arc(x, y, 8, 0, Math.PI * 2);
        context.moveTo(x - 14, y);
        context.lineTo(x + 14, y);
        context.moveTo(x, y - 14);
        context.lineTo(x, y + 14);
        context.stroke();
        context.lineWidth = 2;
      }
    }
    placeRareMobMarkers(view);
  }
  for (const id of ['spawn-x', 'spawn-y']) {
    $(id).addEventListener('input', () => {
      const x = $('spawn-x').valueAsNumber;
      const y = $('spawn-y').valueAsNumber;
      selectPoint(Number.isFinite(x) && Number.isFinite(y) ? { x, y } : null, false);
    });
  }
  $('spawn-use-origin')?.addEventListener('click', () => {
    if (!map?.spawn) return;
    selectPoint({ x: map.spawn.x, y: map.spawn.y });
    focus(map.spawn);
  });
  for (const button of document.querySelectorAll('[data-spawn-count]')) {
    button.addEventListener('click', () => {
      if (!item) return;
      const count = Math.min(maxCount, Math.max(1, Number(button.dataset.spawnCount)));
      setItem({ ...item, count });
    });
  }

  async function refreshPlayers() {
    if (!map || busy || playersLoading) return;
    const mapId = map.id;
    playersLoading = true;
    try {
      const data = await api('maps/' + encodeURIComponent(mapId) + '/players');
      if (map?.id !== mapId) return;
      if (data.revision) map.revision = data.revision;
      players = Array.isArray(data.players) ? data.players : [];
      rareMobs = Array.isArray(data.rareMobs)
        ? data.rareMobs
        : await fetchRareMobsFallback(mapId);
      if (map?.id !== mapId) return;
      renderPlayers();
      renderRareMobs();
      redraw();
    } catch {
      // Non-fatal background refresh; explicit loadMap reports hard errors.
    } finally {
      playersLoading = false;
    }
  }
  $('spawn-mode-mob')?.addEventListener('click', () => setSidebarMode('mob'));
  $('spawn-mode-zone')?.addEventListener('click', () => setSidebarMode('zone'));
  $('zone-inspector-clear')?.addEventListener('click', () => {
    selectedZoneId = '';
    selectedZoneIds.clear();
    renderZones();
    renderZoneInspector();
    redraw();
  });
  for (const btn of document.querySelectorAll('[data-zi-density]')) {
    btn.addEventListener('click', () => {
      const val = Number(btn.dataset.ziDensity);
      if ($('zi-density')) $('zi-density').value = String(val);
      if ($('zi-density-range')) $('zi-density-range').value = String(Math.max(0, Math.min(4, val)));
      if ($('zi-capacity')) $('zi-capacity').value = '';
      updateZoneCapacityPreview();
    });
  }
  $('zi-density-range')?.addEventListener('input', () => {
    const val = Number($('zi-density-range').value);
    if ($('zi-density')) $('zi-density').value = String(val);
    if ($('zi-capacity')) $('zi-capacity').value = '';
    updateZoneCapacityPreview();
  });
  $('zi-density')?.addEventListener('input', () => {
    const val = parseOptionalNumber($('zi-density'));
    if ($('zi-density-range') && val !== null && Number.isFinite(val)) {
      $('zi-density-range').value = String(Math.max(0, Math.min(4, val)));
    }
    updateZoneCapacityPreview();
  });
  $('zi-capacity')?.addEventListener('input', updateZoneCapacityPreview);
  $('zi-save')?.addEventListener('click', () => {
    const selected = getSelectedZones();
    if (!selected.length) return;
    const densityScale = parseOptionalNumber($('zi-density'));
    const capacityOverride = parseOptionalNumber($('zi-capacity'));
    const extraSpawnDelay = parseOptionalNumber($('zi-delay'));
    const difficultyOffset = parseOptionalNumber($('zi-diff'));
    if ([densityScale, capacityOverride, extraSpawnDelay, difficultyOffset].some(Number.isNaN)) {
      reportZoneStatus('请输入有效的数字。', true);
      return;
    }
    let singleMobWeights = null;
    if (selected.length === 1) {
      singleMobWeights = buildMobWeightsOverrideFromDraft();
      if (singleMobWeights === null) {
        reportZoneStatus('刷怪权重请输入 0 ~ 100000 之间的有效数字。', true);
        return;
      }
    }
    if (selected.length > 1 && densityScale === null && capacityOverride === null &&
        extraSpawnDelay === null && difficultyOffset === null) {
      reportZoneStatus('批量调整请至少填写或点击一项参数（如密度倍率）。', true);
      return;
    }
    const updates = selected.map((area) => {
      const ov = selected.length > 1 ? (area.override || {}) : {};
      const next = { id: area.id };
      const d = densityScale !== null ? densityScale : (ov.densityScale ?? null);
      const c = capacityOverride !== null ? Math.trunc(capacityOverride) : (ov.capacityOverride ?? null);
      const dl = extraSpawnDelay !== null ? extraSpawnDelay : (ov.extraSpawnDelay ?? null);
      const df = difficultyOffset !== null ? difficultyOffset : (ov.difficultyOffset ?? null);
      if (d !== null) next.densityScale = d;
      if (c !== null) next.capacityOverride = c;
      if (dl !== null) next.extraSpawnDelay = dl;
      if (df !== null) next.difficultyOffset = df;
      if (selected.length === 1) {
        if (singleMobWeights && Object.keys(singleMobWeights).length > 0) {
          next.mobWeights = singleMobWeights;
        }
      } else if (ov.mobWeights && Object.keys(ov.mobWeights).length > 0) {
        next.mobWeights = ov.mobWeights;
      }
      return next;
    });
    const okMsg = selected.length === 1
      ? `已保存区域 ${selected[0].id} 设置。`
      : `已批量保存 ${selected.length} 个刷怪区域设置。`;
    saveZoneChanges({
      updates,
      trimExcess: Boolean($('zi-trim')?.checked),
    }, okMsg);
  });
  $('zi-reset')?.addEventListener('click', () => {
    const ids = getSelectedZones().filter((a) => a.override).map((a) => a.id);
    if (!ids.length) return;
    const okMsg = ids.length === 1
      ? `已恢复区域 ${ids[0]} 为默认设置。`
      : `已恢复 ${ids.length} 个区域为默认设置。`;
    saveZoneChanges({
      clearIds: ids,
      trimExcess: Boolean($('zi-trim')?.checked),
    }, okMsg);
  });
  $('zi-select-filtered')?.addEventListener('click', () => {
    const list = filteredZones();
    if (!list.length) return;
    selectedZoneIds = new Set(list.map((a) => a.id));
    selectedZoneId = list[0].id;
    renderZones();
    renderZoneInspector();
    redraw();
  });
  $('zi-refresh')?.addEventListener('click', loadZones);
  $('zi-trim-map')?.addEventListener('click', trimMapZones);
  $('zi-reset-map')?.addEventListener('click', () => {
    if (!map || !zoneData?.overrideCount) return;
    if (!window.confirm(`确定清空 ${mapName(map.id)} 的全部 ${zoneData.overrideCount} 个区域覆写吗？`)) return;
    saveZoneChanges({
      clearMap: true,
      trimExcess: Boolean($('zi-trim')?.checked),
    }, `已重置 ${mapName(map.id)} 全部区域为默认刷怪设置。`);
  });

  $('refresh-spawn-players')?.addEventListener('click', refreshPlayers);
  $('map-show-zones')?.addEventListener('change', () => {
    if (!$('map-show-zones').checked && $('map-hover-hud')) $('map-hover-hud').hidden = true;
    redraw();
  });
  $('map-show-zone-labels')?.addEventListener('change', redraw);
  $('map-show-players')?.addEventListener('change', redraw);
  $('map-show-rare-mobs')?.addEventListener('change', () => {
    placeRareMobMarkers(viewport.view);
  });
  $('refresh-spawn-zones')?.addEventListener('click', loadZones);
  $('trim-map-spawn-zones')?.addEventListener('click', trimMapZones);
  $('reset-map-spawn-zones')?.addEventListener('click', () => {
    if (!map || !zoneData?.overrideCount) return;
    if (!window.confirm(`确定清空 ${mapName(map.id)} 的全部 ${zoneData.overrideCount} 个区域覆写吗？`)) return;
    saveZoneChanges({
      clearMap: true,
      trimExcess: Boolean($('zone-batch-trim')?.checked),
    }, `已重置 ${mapName(map.id)} 全部区域为默认刷怪设置。`);
  });
  for (const id of ['zone-search', 'zone-diff-min', 'zone-diff-max']) {
    $(id)?.addEventListener('input', () => {
      if (id === 'zone-search') {
        activeMobChipQuery = $('zone-search').value.trim();
        renderZoneChips();
      }
      renderZones();
      renderZoneInspector();
      redraw();
    });
  }
  $('zone-only-overridden')?.addEventListener('change', () => {
    renderZones();
    renderZoneInspector();
    redraw();
  });
  $('zone-batch-apply')?.addEventListener('click', () => {
    const list = filteredZones();
    if (!list.length) return;
    const densityScale = parseOptionalNumber($('zone-batch-density'));
    const capacityOverride = parseOptionalNumber($('zone-batch-capacity'));
    const extraSpawnDelay = parseOptionalNumber($('zone-batch-delay'));
    const difficultyOffset = parseOptionalNumber($('zone-batch-diff'));
    if ([densityScale, capacityOverride, extraSpawnDelay, difficultyOffset].some(Number.isNaN)) {
      zoneMessage('批量参数包含无效数字，请检查。', true);
      return;
    }
    if (densityScale === null && capacityOverride === null &&
        extraSpawnDelay === null && difficultyOffset === null) {
      zoneMessage('请至少填写一项要批量修改的参数（密度倍率、固定上限、延迟或难度偏移）。', true);
      return;
    }
    const updates = list.map((area) => {
      const ov = area.override || {};
      const next = { id: area.id };
      const d = densityScale !== null ? densityScale : (ov.densityScale ?? null);
      const c = capacityOverride !== null ? Math.trunc(capacityOverride) : (ov.capacityOverride ?? null);
      const dl = extraSpawnDelay !== null ? extraSpawnDelay : (ov.extraSpawnDelay ?? null);
      const df = difficultyOffset !== null ? difficultyOffset : (ov.difficultyOffset ?? null);
      if (d !== null) next.densityScale = d;
      if (c !== null) next.capacityOverride = c;
      if (dl !== null) next.extraSpawnDelay = dl;
      if (df !== null) next.difficultyOffset = df;
      if (ov.mobWeights && Object.keys(ov.mobWeights).length > 0) {
        next.mobWeights = ov.mobWeights;
      }
      return next;
    });
    saveZoneChanges({
      updates,
      trimExcess: Boolean($('zone-batch-trim')?.checked),
    }, `已批量更新 ${updates.length} 个刷怪区域。`);
  });
  $('zone-batch-reset')?.addEventListener('click', () => {
    const ids = filteredZones().filter((a) => a.override).map((a) => a.id);
    if (!ids.length) return;
    saveZoneChanges({
      clearIds: ids,
      trimExcess: Boolean($('zone-batch-trim')?.checked),
    }, `已批量重置 ${ids.length} 个筛选区域为默认设置。`);
  });

  async function loadMap() {
    const current = ++request;
    busy = true;
    map = null;
    players = [];
    rareMobs = [];
    zoneData = null;
    zoneMobWeightsZoneId = '';
    zoneMobWeightsDraft = [];
    selectedZoneId = '';
    selectedZoneIds.clear();
    hoveredZoneId = '';
    activeMobChipQuery = '';
    if ($('zone-search')) $('zone-search').value = '';
    if ($('map-hover-hud')) $('map-hover-hud').hidden = true;
    renderPlayers();
    renderRareMobs();
    renderZoneChips();
    renderZones();
    renderZoneInspector();
    viewport.show(null);
    lastSpawn = [];
    selectPoint(null);
    $('spawn-fields').disabled = true;
    $('map-empty').hidden = false;
    $('map-empty').textContent = '正在加载地图…';
    $('spawn-map-name').textContent = '';
    $('map-dimensions').textContent = '';
    message('');
    zoneMessage('');
    try {
      const result = await api('maps/' + encodeURIComponent($('spawn-map').value));
      if (current !== request) return;
      const terrain = await loadTerrain(result);
      if (current !== request) return;
      map = result;
      players = Array.isArray(result.players) ? result.players : [];
      rareMobs = Array.isArray(result.rareMobs)
        ? result.rareMobs
        : await fetchRareMobsFallback(result.id);
      if (current !== request) return;
      renderPlayers();
      renderRareMobs();
      for (const [axis, minimum, maximum] of [
        ['x', map.bounds.minX, map.bounds.maxX],
        ['y', map.bounds.minY, map.bounds.maxY],
      ]) {
        $(`spawn-${axis}`).min = minimum;
        $(`spawn-${axis}`).max = maximum;
      }
      $('spawn-map-name').textContent = mapName(map.id);
      $('map-dimensions').textContent =
        `${Math.round(map.bounds.maxX - map.bounds.minX)} \u00d7 ${Math.round(map.bounds.maxY - map.bounds.minY)}`;
      $('map-empty').hidden = true;
      $('spawn-fields').disabled = false;
      viewport.show(map, terrain);
      void loadZones();
    } catch (error) {
      if (current === request) {
        $('map-empty').textContent = '地图加载失败';
        message(error.message, true);
      }
    } finally {
      if (current === request) {
        busy = false;
        updateSubmit();
        redraw();
      }
    }
  }
  async function load(force = false) {
    if (busy || sending || (map && !force)) return;
    busy = true;
    updateSubmit();
    try {
      const data = await api('maps');
      maxCount = data.maxSpawnCount;
      const selected = $('spawn-map').value;
      $('spawn-map').replaceChildren(
        ...data.maps.map((definition) => {
          const option = document.createElement('option');
          option.value = definition.id;
          option.textContent = `${mapName(definition.id)} \u00b7 ${definition.id}`;
          return option;
        }),
      );
      if (data.maps.some((definition) => definition.id === selected)) $('spawn-map').value = selected;
      $('spawn-map').disabled = !data.maps.length;
      if (!item && getMobs().length) {
        const first = getMobs()[0];
        setItem({ type: first.type, rarity: first.rarities[0], count: 1 });
      }
      if (data.maps.length) await loadMap();
      else {
        $('map-empty').textContent = '暂无可用地图';
        $('spawn-fields').disabled = true;
      }
    } catch (error) {
      message(error.message, true);
      $('map-empty').textContent = '地图加载失败';
    } finally {
      busy = false;
      updateSubmit();
    }
  }
  function setItem(value) {
    item = { ...value };
    const definition = getMobs().find((mob) => mob.type === item.type);
    const tile = gameIcon('mobs', item, definition);
    tile.addEventListener('click', choose);
    $('spawn-mob').replaceChildren(tile);
    $('spawn-mob-name').textContent = `${rarities[item.rarity]} ${definition?.name || '#' + item.type}`;
    syncAssemblerPanel();
    updateSubmit();
  }
  $('spawn-asm-mode-preset')?.addEventListener('click', () => {
    asmRecipeMode = 'preset';
    syncAssemblerPanel();
  });
  $('spawn-asm-mode-custom')?.addEventListener('click', () => {
    asmRecipeMode = 'custom';
    syncAssemblerPanel();
  });
  for (const btn of document.querySelectorAll('[data-asm-ttl]')) {
    btn.addEventListener('click', () => {
      if ($('spawn-asm-ttl')) $('spawn-asm-ttl').value = btn.dataset.asmTtl;
    });
  }
  for (const btn of document.querySelectorAll('[data-asm-uses]')) {
    btn.addEventListener('click', () => {
      if ($('spawn-asm-uses')) $('spawn-asm-uses').value = btn.dataset.asmUses;
    });
  }
  $('spawn-asm-add-input')?.addEventListener('click', () => {
    if (!chooseCustomPetal || asmCustomInputs.length >= 5) return;
    chooseCustomPetal({ type: 22, rarity: 4, count: 1 }, (picked) => {
      if (asmCustomInputs.length >= 5) return;
      asmCustomInputs.push({
        type: picked.type,
        rarity: picked.rarity,
        count: Math.max(1, Math.min(10000000, Math.trunc(Number(picked.count) || 1))),
      });
      renderAssemblerCustomList('inputs');
    });
  });
  $('spawn-asm-add-output')?.addEventListener('click', () => {
    if (!chooseCustomPetal || asmCustomOutputs.length >= 5) return;
    chooseCustomPetal({ type: 22, rarity: 7, count: 1 }, (picked) => {
      if (asmCustomOutputs.length >= 5) return;
      asmCustomOutputs.push({
        type: picked.type,
        rarity: picked.rarity,
        count: Math.max(1, Math.min(10000000, Math.trunc(Number(picked.count) || 1))),
      });
      renderAssemblerCustomList('outputs');
    });
  });
  $('spawn-map').addEventListener('change', loadMap);
  $('choose-spawn-mob').addEventListener('click', choose);
  $('spawn-form').addEventListener('submit', async (event) => {
    event.preventDefault();
    if (sending || busy || !inside(point) || !item) return;
    const payload = { map: map.id, revision: map.revision, ...item, ...point };
    if (isAssemblerMob(item)) {
      const assembler = {};
      const ttlRaw = ($('spawn-asm-ttl')?.value ?? '').trim();
      if (ttlRaw !== '') {
        const ttl = Number(ttlRaw);
        if (!Number.isFinite(ttl) || ttl < 0 || ttl > 86400 * 30) {
          message('转换机存在时间须为 0 ～ 2592000 秒（0 = 永久）。', true);
          return;
        }
        assembler.ttlSeconds = ttl;
      }
      const usesRaw = ($('spawn-asm-uses')?.value ?? '').trim();
      if (usesRaw !== '') {
        const uses = Math.trunc(Number(usesRaw));
        if (!Number.isInteger(uses) || uses < 0 || uses > 1000000) {
          message('转换机使用次数须为 0 ～ 1000000（0 = 不限）。', true);
          return;
        }
        assembler.maxUses = uses;
      }
      if (asmRecipeMode === 'custom') {
        if (!asmCustomInputs.length || !asmCustomOutputs.length) {
          message('自定义转换机配方至少需要 1 种消耗花瓣和 1 种产出花瓣。', true);
          return;
        }
        assembler.customRecipe = {
          inputs: asmCustomInputs.map((e) => ({ type: e.type, rarity: e.rarity, count: e.count })),
          outputs: asmCustomOutputs.map((e) => ({ type: e.type, rarity: e.rarity, count: e.count })),
        };
      } else {
        const presetRaw = ($('spawn-asm-recipe')?.value ?? '').trim();
        if (presetRaw !== '') {
          const preset = Number(presetRaw);
          if (Number.isInteger(preset) && preset >= 0 && preset < BUILTIN_ASSEMBLER_RECIPES.length) {
            assembler.recipe = preset;
          }
        }
      }
      if (Object.keys(assembler).length > 0) {
        payload.assembler = assembler;
      }
    }
    const selected = map;
    sending = true;
    $('spawn-map').disabled = true;
    $('spawn-fields').disabled = true;
    updateSubmit();
    message('');
    try {
      const result = await api('spawn', {
        method: 'POST',
        body: JSON.stringify(payload),
      });
      lastSpawn = result.positions;
      lastSpawnAuditId = Number(result.auditId) || 0;
      recordRecent(item);
      const summary = `已在 ${mapName(selected.id)} 生成 ${result.spawned} / ${result.requested} 个怪物。`;
      message(summary);
      toast?.(summary);
      onAuditChanged?.();
      redraw();
      void refreshPlayers();
    } catch (error) {
      message(error.message, true);
    } finally {
      sending = false;
      $('spawn-map').disabled = false;
      $('spawn-fields').disabled = false;
      updateSubmit();
    }
  });
  $('spawn-undo')?.addEventListener('click', async () => {
    if (!lastSpawnAuditId || undoing || sending || busy) return;
    if (!window.confirm('确定撤销上次刷怪并清除该批次仍然存活的怪物吗？')) return;
    undoing = true;
    updateSubmit();
    message('');
    try {
      const result = await api(`audit/${lastSpawnAuditId}/undo`, { method: 'POST', body: '{}' });
      lastSpawn = [];
      lastSpawnAuditId = 0;
      const summary = `已撤销上次刷怪，共清除 ${result.despawned} 只存活怪物。`;
      message(summary);
      toast?.(summary);
      onAuditChanged?.();
      redraw();
      void refreshPlayers();
    } catch (error) {
      message(error.message, true);
    } finally {
      undoing = false;
      updateSubmit();
    }
  });
  return {
    load,
    refreshPlayers,
    setItem,
    setSidebarMode,
    clearUndo(auditId) {
      if (lastSpawnAuditId && (!auditId || lastSpawnAuditId === auditId)) {
        lastSpawnAuditId = 0;
        lastSpawn = [];
        updateSubmit();
        redraw();
      }
    },
    get item() { return item; },
    get maxCount() { return maxCount; },
    get loading() { return busy || sending || undoing; },
  };
}
