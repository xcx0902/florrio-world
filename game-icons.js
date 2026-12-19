export const rarities = [
  'Common', 'Unusual', 'Rare', 'Epic', 'Legendary',
  'Mythic', 'Ultra', 'Super', 'Eternal', 'Unique',
];
let assets = new Set();
let mapNames = {};

export const mapName = (id) => mapNames[id] || id;

export async function loadGameIcons() {
  const response = await fetch(new URL('./assets/catalog/manifest.json', import.meta.url));
  if (!response.ok) throw new Error('游戏贴图加载失败，请刷新重试。');
  const manifest = await response.json();
  assets = new Set(manifest.files.map((file) => file.path));
  mapNames = manifest.mapNames || {};
}

export function gameIcon(group, item, definition, { interactive = true } = {}) {
  const node = document.createElement(interactive ? 'button' : 'span');
  if (interactive) node.type = 'button';
  node.className = 'game-icon';
  node.dataset.type = item.type;
  node.dataset.rarity = item.rarity;
  node.dataset.count = item.count;
  const name = definition?.name || `#${item.type}`;
  node.title = `${rarities[item.rarity]} ${name} #${item.type}` +
    (item.count > 1 ? ` \u00d7${item.count.toLocaleString('zh-CN')}` : '');
  node.setAttribute('aria-label', node.title);
  const layer = (file, className) => {
    const image = document.createElement('img');
    image.src = new URL('./assets/catalog/' + file, import.meta.url).href;
    image.alt = '';
    image.draggable = false;
    image.className = className;
    image.loading = 'lazy';
    node.append(image);
  };
  const border = `${group}/0_${item.rarity}.svg`;
  if (assets.has(border)) layer(border, 'game-icon-border');
  const variant = `${group}/${item.type}_${item.rarity}.svg`;
  const sprite = assets.has(variant) ? variant : `${group}/${item.type}.svg`;
  if (assets.has(sprite)) {
    layer(sprite, 'game-icon-sprite');
  } else {
    const fallback = document.createElement('span');
    fallback.className = 'game-icon-name';
    fallback.textContent = name;
    node.append(fallback);
  }
  if (item.count > 1) {
    const count = document.createElement('span');
    count.className = 'game-icon-count';
    const value = item.count;
    count.textContent = '\u00d7' + (value < 10000 ? value.toLocaleString('en-US') :
      value < 1000000 ? (value / 1000).toFixed(1).replace(/\.0$/, '') + 'k' :
      value < 1000000000 ? (value / 1000000).toFixed(1).replace(/\.0$/, '') + 'm' :
      (value / 1000000000).toFixed(1).replace(/\.0$/, '') + 'b');
    count.setAttribute('aria-hidden', 'true');
    node.append(count);
  }
  return node;
}
