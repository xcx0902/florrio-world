null;
var k;
k || (k = typeof Module !== "undefined" ? Module : {});
(function (undefinedSentinel) {
function FSNode(parent, name, mode, device) {
parent || (parent = this);
this.parent = parent;
this.Sg = parent.Sg;
this.yi = null;
this.id = FS.em++;
this.name = name;
this.mode = mode;
this.Lg = {};
this.Og = {};
this.Ci = device;
}
function allocateStringIfValid(value) {
return "string" != typeof value ? 0 : allocateUTF8(value);
}
function reloadPage() {
window.onbeforeunload = null;
location.reload(!0);
}
function decodeCanvasUtf8(ptr, length) {
decodedCanvasBytes += length;
10485760 < decodedCanvasBytes &&
((decodedCanvasBytes = 0), (canvasTextDecoder = new TextDecoder("utf8")));
return canvasTextDecoder.decode(HEAPU8.subarray(ptr, ptr + length));
}
function executeCanvasCommands(cursor, byteLength) {
function readU8() {
return HEAPU8[cursor++];
}
function readWordLE() {
let word =
HEAPU8[cursor] |
(HEAPU8[cursor + 1] << 8) |
(HEAPU8[cursor + 2] << 16) |
(HEAPU8[cursor + 3] << 24);
cursor += 4;
return word;
}
function readSignedLE() {
let signedWord = view.getInt32(cursor - bufferStart, !0);
cursor += 4;
return signedWord;
}
function readFloatLE() {
let floatValue = view.getFloat32(cursor - bufferStart, !0);
cursor += 4;
return floatValue;
}
function readUtf8Z() {
let end = cursor;
for (; 0 != HEAPU8[end];) end++;
let text = decodeCanvasUtf8(cursor, end - cursor);
cursor = end + 1;
return text;
}
function readBytes(length) {
let start = cursor;
cursor += length;
return new Uint8Array(HEAPU8.buffer, start, length);
}
const bufferStart = cursor,
bufferEnd = cursor + byteLength,
view = new DataView(HEAPU8.buffer, cursor, byteLength);
let previousOpcode = -1;
for (; !(cursor >= bufferEnd);) {
let opcode = readU8();
switch (opcode) {
case 0:
let ctx0 = readWordLE(),
width0 = readWordLE(),
height0 = readWordLE(),
flags0 = readU8();
const newContext = window.__worldLocal.acquireCanvas(width0, height0, flags0),
newCanvas = newContext.canvas;
canvasContexts[ctx0] = newContext;
newCanvas.oncontextlost = function () {
_cp6_force_jsinterface_flush();
canvasContexts[ctx0] == newContext && _cp6_canvas_context_lost(ctx0);
};
newCanvas.oncontextrestored = function () {
_cp6_force_jsinterface_flush();
canvasContexts[ctx0] == newContext && _cp6_canvas_context_restored(ctx0);
};
break;
case 1:
let ctx1 = readWordLE();
window.__worldLocal.releaseCanvas(canvasContexts[ctx1]);
canvasContexts[ctx1] = null;
break;
case 2:
let ctx2 = readWordLE(),
ltr2 = readU8();
canvasContexts[ctx2].direction = ltr2 ? "ltr" : "rtl";
break;
case 3:
canvasContexts[readWordLE()].save();
break;
case 4:
canvasContexts[readWordLE()].restore();
break;
case 5:
canvasContexts[readWordLE()].setTransform(1, 0, 0, 1, 0, 0);
break;
case 6:
let ctx6 = readWordLE(),
a6 = readFloatLE(),
b6 = readFloatLE(),
c6 = readFloatLE(),
d6 = readFloatLE(),
e6 = readFloatLE(),
f6 = readFloatLE();
canvasContexts[ctx6].setTransform(a6, b6, c6, d6, e6, f6);
break;
case 7:
let ctx7 = readWordLE(),
width7 = readWordLE(),
height7 = readWordLE();
var resizedCanvas = canvasContexts[ctx7].canvas;
resizedCanvas.width = width7;
resizedCanvas.height = height7;
break;
case 8:
canvasContexts[readWordLE()].fill();
break;
case 9:
canvasContexts[readWordLE()].stroke();
break;
case 10:
let ctx10 = readWordLE(),
path10 = readWordLE(),
flags10 = readU8();
canvasContexts[ctx10].fill(paths[path10], flags10 & 1 ? "nonzero" : "evenodd");
break;
case 11:
let ctx11 = readWordLE(),
path11 = readWordLE();
canvasContexts[ctx11].stroke(paths[path11]);
break;
case 12:
canvasContexts[readWordLE()].clip();
break;
case 13:
let ctx13 = readWordLE(),
path13 = readWordLE();
canvasContexts[ctx13].clip(paths[path13]);
break;
case 14:
canvasContexts[readWordLE()].beginPath();
break;
case 15:
canvasContexts[readWordLE()].closePath();
break;
case 16:
let ctx16 = readWordLE(),
x16 = readFloatLE(),
y16 = readFloatLE(),
width16 = readFloatLE(),
height16 = readFloatLE();
canvasContexts[ctx16].rect(x16, y16, width16, height16);
break;
case 17:
let ctx17 = readWordLE(),
clearedContext = canvasContexts[ctx17],
clearedCanvas = clearedContext.canvas;
clearedContext.clearRect(0, 0, clearedCanvas.width, clearedCanvas.height);
break;
case 18:
let ctx18 = readWordLE(),
x18 = readFloatLE(),
y18 = readFloatLE(),
width18 = readFloatLE(),
height18 = readFloatLE();
canvasContexts[ctx18].clearRect(x18, y18, width18, height18);
break;
case 19:
let ctx19 = readWordLE(),
x19 = readFloatLE(),
y19 = readFloatLE(),
width19 = readFloatLE(),
height19 = readFloatLE();
canvasContexts[ctx19].fillRect(x19, y19, width19, height19);
break;
case 20:
let ctx20 = readWordLE(),
x20 = readFloatLE(),
y20 = readFloatLE(),
width20 = readFloatLE(),
height20 = readFloatLE();
canvasContexts[ctx20].strokeRect(x20, y20, width20, height20);
break;
case 21:
let ctx21 = readWordLE(),
red21 = readU8(),
green21 = readU8(),
blue21 = readU8();
canvasContexts[ctx21].fillStyle = String.fromCharCode(
35,
hexDigitCode((red21 >> 4) & 15),
hexDigitCode(red21 & 15),
hexDigitCode((green21 >> 4) & 15),
hexDigitCode(green21 & 15),
hexDigitCode((blue21 >> 4) & 15),
hexDigitCode(blue21 & 15)
);
break;
case 22:
let ctx22 = readWordLE(),
red22 = readU8(),
green22 = readU8(),
blue22 = readU8();
canvasContexts[ctx22].strokeStyle = String.fromCharCode(
35,
hexDigitCode((red22 >> 4) & 15),
hexDigitCode(red22 & 15),
hexDigitCode((green22 >> 4) & 15),
hexDigitCode(green22 & 15),
hexDigitCode((blue22 >> 4) & 15),
hexDigitCode(blue22 & 15)
);
break;
case 23:
let ctx23 = readWordLE(),
gradient23 = readWordLE();
canvasContexts[ctx23].fillStyle = gradients[gradient23];
break;
case 24:
let ctx24 = readWordLE(),
gradient24 = readWordLE();
canvasContexts[ctx24].strokeStyle = gradients[gradient24];
break;
case 25:
let ctx25 = readWordLE(),
alpha25 = readFloatLE();
canvasContexts[ctx25].globalAlpha = alpha25;
break;
case 26:
let ctx26 = readWordLE(),
x26 = readFloatLE(),
y26 = readFloatLE();
canvasContexts[ctx26].moveTo(x26, y26);
break;
case 27:
let ctx27 = readWordLE(),
x27 = readFloatLE(),
y27 = readFloatLE();
canvasContexts[ctx27].lineTo(x27, y27);
break;
case 28:
let ctx28 = readWordLE(),
controlX28 = readFloatLE(),
controlY28 = readFloatLE(),
x28 = readFloatLE(),
y28 = readFloatLE();
canvasContexts[ctx28].quadraticCurveTo(controlX28, controlY28, x28, y28);
break;
case 29:
let ctx29 = readWordLE(),
firstX29 = readFloatLE(),
firstY29 = readFloatLE(),
secondX29 = readFloatLE(),
secondY29 = readFloatLE(),
x29 = readFloatLE(),
y29 = readFloatLE();
canvasContexts[ctx29].bezierCurveTo(firstX29, firstY29, secondX29, secondY29, x29, y29);
break;
case 30:
let ctx30 = readWordLE(),
x30 = readFloatLE(),
y30 = readFloatLE(),
width30 = readFloatLE(),
height30 = readFloatLE(),
topLeft30 = readFloatLE(),
topRight30 = readFloatLE(),
bottomRight30 = readFloatLE(),
bottomLeft30 = readFloatLE(),
targetCtx30 = canvasContexts[ctx30];
if ("function" == typeof targetCtx30.roundRect) {
cornerRadii[0] = topLeft30;
cornerRadii[1] = topRight30;
cornerRadii[2] = bottomRight30;
cornerRadii[3] = bottomLeft30;
targetCtx30.roundRect(x30, y30, width30, height30, cornerRadii);
} else {
let rx0 = width30 < 0 ? x30 + width30 : x30,
ry0 = height30 < 0 ? y30 + height30 : y30,
rw = Math.abs(width30),
rh = Math.abs(height30),
tl = Math.max(0, topLeft30),
tr = Math.max(0, topRight30),
br = Math.max(0, bottomRight30),
bl = Math.max(0, bottomLeft30),
scale30 = Math.min(
1,
tl + tr > 0 ? rw / (tl + tr) : 1,
bl + br > 0 ? rw / (bl + br) : 1,
tl + bl > 0 ? rh / (tl + bl) : 1,
tr + br > 0 ? rh / (tr + br) : 1
);
tl *= scale30;
tr *= scale30;
br *= scale30;
bl *= scale30;
targetCtx30.moveTo(rx0 + tl, ry0);
targetCtx30.lineTo(rx0 + rw - tr, ry0);
tr > 0 && targetCtx30.arcTo(rx0 + rw, ry0, rx0 + rw, ry0 + tr, tr);
targetCtx30.lineTo(rx0 + rw, ry0 + rh - br);
br > 0 && targetCtx30.arcTo(rx0 + rw, ry0 + rh, rx0 + rw - br, ry0 + rh, br);
targetCtx30.lineTo(rx0 + bl, ry0 + rh);
bl > 0 && targetCtx30.arcTo(rx0, ry0 + rh, rx0, ry0 + rh - bl, bl);
targetCtx30.lineTo(rx0, ry0 + tl);
tl > 0 && targetCtx30.arcTo(rx0, ry0, rx0 + tl, ry0, tl);
targetCtx30.closePath();
}
break;
case 31:
let ctx31 = readWordLE(),
x31 = readFloatLE(),
y31 = readFloatLE(),
radius31 = readFloatLE(),
startAngle31 = readFloatLE(),
endAngle31 = readFloatLE(),
flags31 = readU8();
canvasContexts[ctx31].arc(x31, y31, radius31, startAngle31, endAngle31, !!(flags31 & 1));
break;
case 32:
let ctx32 = readWordLE(),
x32 = readFloatLE(),
y32 = readFloatLE(),
radiusX32 = readFloatLE(),
radiusY32 = readFloatLE(),
rotation32 = readFloatLE(),
startAngle32 = readFloatLE(),
endAngle32 = readFloatLE(),
flags32 = readU8();
canvasContexts[ctx32].ellipse(
x32,
y32,
radiusX32,
radiusY32,
rotation32,
startAngle32,
endAngle32,
!!(flags32 & 1)
);
break;
case 33:
let ctx33 = readWordLE(),
width33 = readFloatLE();
canvasContexts[ctx33].lineWidth = width33;
break;
case 34:
let ctx34 = readWordLE(),
sourceCtx34 = readWordLE(),
x34 = readFloatLE(),
y34 = readFloatLE();
canvasContexts[ctx34].drawImage(canvasContexts[sourceCtx34].canvas, x34, y34);
break;
case 35:
let ctx35 = readWordLE(),
sourceCtx35 = readWordLE(),
x35 = readFloatLE(),
y35 = readFloatLE(),
width35 = readFloatLE(),
height35 = readFloatLE();
canvasContexts[ctx35].drawImage(
canvasContexts[sourceCtx35].canvas,
x35,
y35,
width35,
height35
);
break;
case 36:
let ctx36 = readWordLE(),
sourceCtx36 = readWordLE(),
srcX36 = readFloatLE(),
srcY36 = readFloatLE(),
srcWidth36 = readFloatLE(),
srcHeight36 = readFloatLE(),
x36 = readFloatLE(),
y36 = readFloatLE(),
width36 = readFloatLE(),
height36 = readFloatLE();
canvasContexts[ctx36].drawImage(
canvasContexts[sourceCtx36].canvas,
srcX36,
srcY36,
srcWidth36,
srcHeight36,
x36,
y36,
width36,
height36
);
break;
case 37:
let ctx37 = readWordLE(),
image37 = readWordLE(),
x37 = readFloatLE(),
y37 = readFloatLE();
canvasContexts[ctx37].drawImage(images[image37], x37, y37);
break;
case 38:
let ctx38 = readWordLE(),
image38 = readWordLE(),
x38 = readFloatLE(),
y38 = readFloatLE(),
width38 = readFloatLE(),
height38 = readFloatLE();
canvasContexts[ctx38].drawImage(images[image38], x38, y38, width38, height38);
break;
case 39:
let ctx39 = readWordLE(),
image39 = readWordLE(),
srcX39 = readFloatLE(),
srcY39 = readFloatLE(),
srcWidth39 = readFloatLE(),
srcHeight39 = readFloatLE(),
x39 = readFloatLE(),
y39 = readFloatLE(),
width39 = readFloatLE(),
height39 = readFloatLE();
canvasContexts[ctx39].drawImage(
images[image39],
srcX39,
srcY39,
srcWidth39,
srcHeight39,
x39,
y39,
width39,
height39
);
break;
case 40:
let ctx40 = readWordLE(),
x40 = readFloatLE(),
y40 = readFloatLE(),
text40 = readUtf8Z();
canvasContexts[ctx40].fillText(text40, x40, y40);
break;
case 41:
let ctx41 = readWordLE(),
x41 = readFloatLE(),
y41 = readFloatLE(),
text41 = readUtf8Z();
canvasContexts[ctx41].strokeText(text41, x41, y41);
break;
case 42:
let ctx42 = readWordLE(),
size42 = readFloatLE();
canvasContexts[ctx42].font =
"700 " + ((2048 * size42) | 0) / 2048 + "px Game, Microsoft YaHei, sans-serif";
break;
case 43:
let ctx43 = readWordLE();
switch (readU8()) {
default:
case 0:
canvasContexts[ctx43].textAlign = "left";
break;
case 1:
canvasContexts[ctx43].textAlign = "center";
break;
case 2:
canvasContexts[ctx43].textAlign = "right";
}
break;
case 44:
let ctx44 = readWordLE();
switch (readU8()) {
case 0:
canvasContexts[ctx44].lineCap = "butt";
break;
case 1:
canvasContexts[ctx44].lineCap = "round";
break;
case 2:
canvasContexts[ctx44].lineCap = "square";
}
break;
case 45:
let ctx45 = readWordLE();
switch (readU8()) {
case 0:
canvasContexts[ctx45].lineJoin = "miter";
break;
case 1:
canvasContexts[ctx45].lineJoin = "round";
break;
case 2:
canvasContexts[ctx45].lineJoin = "bevel";
}
break;
case 46:
let ctx46 = readWordLE(),
limit46 = readFloatLE();
canvasContexts[ctx46].miterLimit = limit46;
break;
case 47:
let ctx47 = readWordLE(),
dash47 = readFloatLE(),
gap47 = readFloatLE();
dashPair[0] = dash47;
dashPair[1] = gap47;
canvasContexts[ctx47].setLineDash(dashPair);
break;
case 48:
let ctx48 = readWordLE();
canvasContexts[ctx48].setLineDash(emptyDash);
break;
case 49:
let ctx49 = readWordLE(),
offset49 = readFloatLE();
canvasContexts[ctx49].lineDashOffset = offset49;
break;
case 50:
let ctx50 = readWordLE();
switch (readU8()) {
case 0:
canvasContexts[ctx50].globalCompositeOperation = "source-over";
break;
case 1:
canvasContexts[ctx50].globalCompositeOperation = "source-in";
break;
case 2:
canvasContexts[ctx50].globalCompositeOperation = "source-atop";
break;
case 3:
canvasContexts[ctx50].globalCompositeOperation = "destination-over";
break;
case 4:
canvasContexts[ctx50].globalCompositeOperation = "destination-in";
break;
case 5:
canvasContexts[ctx50].globalCompositeOperation = "destination-out";
break;
case 6:
canvasContexts[ctx50].globalCompositeOperation = "screen";
break;
case 7:
canvasContexts[ctx50].globalCompositeOperation = "copy";
break;
case 8:
canvasContexts[ctx50].globalCompositeOperation = "difference";
break;
case 9:
canvasContexts[ctx50].globalCompositeOperation = "lighter";
break;
case 10:
canvasContexts[ctx50].globalCompositeOperation = "multiply";
break;
case 11:
canvasContexts[ctx50].globalCompositeOperation = "saturation";
break;
case 12:
canvasContexts[ctx50].globalCompositeOperation = "hue";
break;
case 13:
canvasContexts[ctx50].globalCompositeOperation = "overlay";
break;
case 14:
canvasContexts[ctx50].globalCompositeOperation = "darken";
break;
case 15:
canvasContexts[ctx50].globalCompositeOperation = "hard-light";
break;
case 16:
canvasContexts[ctx50].globalCompositeOperation = "soft-light";
}
break;
case 51:
let ctx51 = readWordLE(),
width51 = readWordLE(),
height51 = readWordLE(),
x51 = readSignedLE(),
y51 = readSignedLE(),
pixelStart = cursor,
pixelByteLength = 4 * width51 * height51;
cursor += pixelByteLength;
canvasContexts[ctx51].putImageData(
new ImageData(
new Uint8ClampedArray(HEAP8.buffer, pixelStart, pixelByteLength),
width51,
height51
),
x51,
y51
);
break;
case 52:
let ctx52 = readWordLE(),
enabled52 = readU8();
canvasContexts[ctx52].imageSmoothingEnabled = !!enabled52;
break;
case 53:
let ctx53 = readWordLE(),
elementId53 = readUtf8Z(),
alpha53 = readU8(),
canvasElement = document.getElementById(elementId53);
if (!canvasElement) throw Error("CanvasAllocFromElement: bad id " + elementId53);
canvasContexts[ctx53] = canvasElement.getContext("2d", {
alpha: !!alpha53,
willReadFrequently: !1
});
break;
case 54:
readWordLE();
let ctx54 = readWordLE(),
sourceCtx54 = readWordLE();
canvasContexts[ctx54].createPattern(canvasContexts[sourceCtx54].canvas, null);
break;
case 55:
readWordLE();
break;
case 56:
let gradient56 = readWordLE(),
ctx56 = readWordLE(),
startX56 = readFloatLE(),
startY56 = readFloatLE(),
endX56 = readFloatLE(),
endY56 = readFloatLE();
gradients[gradient56] = canvasContexts[ctx56].createLinearGradient(
startX56,
startY56,
endX56,
endY56
);
break;
case 57:
let gradient57 = readWordLE(),
ctx57 = readWordLE(),
startX57 = readFloatLE(),
startY57 = readFloatLE(),
startRadius57 = readFloatLE(),
endX57 = readFloatLE(),
endY57 = readFloatLE(),
endRadius57 = readFloatLE();
gradients[gradient57] = canvasContexts[ctx57].createRadialGradient(
startX57,
startY57,
startRadius57,
endX57,
endY57,
endRadius57
);
break;
case 58:
let gradient58 = readWordLE(),
ctx58 = readWordLE(),
angle58 = readFloatLE(),
x58 = readFloatLE(),
y58 = readFloatLE(),
targetCtx58 = canvasContexts[ctx58];
gradients[gradient58] =
"function" == typeof targetCtx58.createConicGradient
? targetCtx58.createConicGradient(angle58, x58, y58)
: targetCtx58.createRadialGradient(x58, y58, 0, x58, y58, 64);
break;
case 59:
let gradient59 = readWordLE(),
offset59 = readFloatLE(),
red59 = readU8(),
green59 = readU8(),
blue59 = readU8(),
alpha59 = readU8();
255 == alpha59
? gradients[gradient59].addColorStop(
offset59,
String.fromCharCode(
35,
hexDigitCode((red59 >> 4) & 15),
hexDigitCode(red59 & 15),
hexDigitCode((green59 >> 4) & 15),
hexDigitCode(green59 & 15),
hexDigitCode((blue59 >> 4) & 15),
hexDigitCode(blue59 & 15)
)
)
: gradients[gradient59].addColorStop(
offset59,
"rgba(" + red59 + "," + green59 + "," + blue59 + "," + alpha59 / 255 + ")"
);
break;
case 60:
gradients[readWordLE()] = null;
break;
case 61:
paths[readWordLE()] = new Path2D();
break;
case 62:
paths[readWordLE()] = null;
break;
case 63:
let path63 = readWordLE(),
x63 = readFloatLE(),
y63 = readFloatLE();
paths[path63].moveTo(x63, y63);
break;
case 64:
let path64 = readWordLE(),
x64 = readFloatLE(),
y64 = readFloatLE();
paths[path64].lineTo(x64, y64);
break;
case 65:
let path65 = readWordLE(),
x65 = readFloatLE(),
y65 = readFloatLE(),
width65 = readFloatLE(),
height65 = readFloatLE();
paths[path65].rect(x65, y65, width65, height65);
break;
case 66:
let path66 = readWordLE(),
x66 = readFloatLE(),
y66 = readFloatLE(),
radius66 = readFloatLE(),
startAngle66 = readFloatLE(),
endAngle66 = readFloatLE(),
flags66 = readU8();
paths[path66].arc(x66, y66, radius66, startAngle66, endAngle66, !!(flags66 & 1));
break;
case 67:
let path67 = readWordLE(),
x67 = readFloatLE(),
y67 = readFloatLE(),
radiusX67 = readFloatLE(),
radiusY67 = readFloatLE(),
rotation67 = readFloatLE(),
startAngle67 = readFloatLE(),
endAngle67 = readFloatLE(),
flags67 = readU8();
paths[path67].ellipse(
x67,
y67,
radiusX67,
radiusY67,
rotation67,
startAngle67,
endAngle67,
!!(flags67 & 1)
);
break;
case 68:
let path68 = readWordLE(),
controlX68 = readFloatLE(),
controlY68 = readFloatLE(),
x68 = readFloatLE(),
y68 = readFloatLE();
paths[path68].quadraticCurveTo(controlX68, controlY68, x68, y68);
break;
case 69:
let path69 = readWordLE(),
firstX69 = readFloatLE(),
firstY69 = readFloatLE(),
secondX69 = readFloatLE(),
secondY69 = readFloatLE(),
x69 = readFloatLE(),
y69 = readFloatLE();
paths[path69].bezierCurveTo(firstX69, firstY69, secondX69, secondY69, x69, y69);
break;
case 70:
let path70 = readWordLE();
paths[path70].closePath();
break;
case 71:
let image71 = readWordLE(),
source71 = readUtf8Z(),
byteLength71 = readWordLE(),
payload71 = readBytes(byteLength71);
var loadingImage = new Image();
loadingImage.onload = function () {
_cp6_force_jsinterface_flush();
images[image71] == loadingImage &&
_cp6_image_loaded(image71, loadingImage.width, loadingImage.height);
};
loadingImage.onerror = function () {
console.error("Failed to load image " + source71);
};
if (0 == source71.indexOf("static/")) {
var mimeType = "application/octet-binary";
60 == payload71[0] && (mimeType = "image/svg+xml");
loadingImage.src = window.URL.createObjectURL(new Blob([payload71], { type: mimeType }));
} else loadingImage.src = source71;
images[image71] = loadingImage;
break;
case 72:
let image72 = readWordLE(),
releasedImage = images[image72];
0 == releasedImage.src.indexOf("blob:") && window.URL.revokeObjectURL(releasedImage.src);
releasedImage.onload = null;
releasedImage.onerror = null;
images[image72] = null;
break;
case 73: {
let layerCtx73 = canvasContexts[readWordLE()];
"function" == typeof layerCtx73.beginLayer && layerCtx73.beginLayer();
break;
}
case 74: {
let layerCtx74 = canvasContexts[readWordLE()];
"function" == typeof layerCtx74.endLayer && layerCtx74.endLayer();
break;
}
case 75:
let ctx75 = readWordLE(),
x75 = readSignedLE(),
y75 = readSignedLE(),
width75 = readWordLE(),
height75 = readWordLE();
canvasContexts[ctx75] = window.__worldLocal.beginLayer(
canvasContexts[ctx75],
x75,
y75,
width75,
height75
);
break;
case 76:
let ctx76 = readWordLE();
canvasContexts[ctx76] = window.__worldLocal.endLayer(canvasContexts[ctx76]);
break;
default:
throw Error(
"Bad cmd " +
opcode +
", last cmd: " +
previousOpcode +
". Data: " +
dumpHex(HEAPU8.slice(Math.max(bufferStart, cursor - 64), bufferEnd))
);
}
previousOpcode = opcode;
}
}
function dumpHex(bytes) {
let hex = "";
for (let index = 0; index < bytes.length; index++) {
let value = bytes[index];
0 < index && (hex += " ");
hex += String.fromCharCode(hexDigitCode((value >> 4) & 15), hexDigitCode(value & 15));
}
return hex;
}
function hexDigitCode(value) {
switch (value) {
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
function measureGameText(text, fontSize) {
textMeasureContext.font =
"700 " + ((2048 * fontSize) | 0) / 2048 + "px Game, Microsoft YaHei, sans-serif";
return textMeasureContext.measureText(text);
}
function locateFile(filename) {
return k.locateFile ? k.locateFile(filename, scriptDirectory) : scriptDirectory + filename;
}
function UTF8ArrayToString(heap, start, maxBytes) {
var end = start + maxBytes;
for (maxBytes = start; heap[maxBytes] && !(maxBytes >= end);) ++maxBytes;
if (16 < maxBytes - start && heap.buffer && utf8Decoder)
return utf8Decoder.decode(heap.subarray(start, maxBytes));
for (end = ""; start < maxBytes;) {
var codePoint = heap[start++];
if (codePoint & 128) {
var trailBits1 = heap[start++] & 63;
if (192 == (codePoint & 224)) end += String.fromCharCode(((codePoint & 31) << 6) | trailBits1);
else {
var trailBits2 = heap[start++] & 63;
codePoint =
224 == (codePoint & 240)
? ((codePoint & 15) << 12) | (trailBits1 << 6) | trailBits2
: ((codePoint & 7) << 18) | (trailBits1 << 12) | (trailBits2 << 6) | (heap[start++] & 63);
65536 > codePoint
? (end += String.fromCharCode(codePoint))
: ((codePoint -= 65536), (end += String.fromCharCode(55296 | (codePoint >> 10), 56320 | (codePoint & 1023))));
}
} else end += String.fromCharCode(codePoint);
}
return end;
}
function UTF8ToString(ptr, maxBytes) {
return ptr ? UTF8ArrayToString(HEAPU8, ptr, maxBytes) : "";
}
function stringToUTF8Array(text, heap, start, maxBytes) {
if (!(0 < maxBytes)) return 0;
var initialOffset = start;
maxBytes = start + maxBytes - 1;
for (var charIndex = 0; charIndex < text.length; ++charIndex) {
var codePoint = text.charCodeAt(charIndex);
if (55296 <= codePoint && 57343 >= codePoint) {
var lowSurrogate = text.charCodeAt(++charIndex);
codePoint = (65536 + ((codePoint & 1023) << 10)) | (lowSurrogate & 1023);
}
if (127 >= codePoint) {
if (start >= maxBytes) break;
heap[start++] = codePoint;
} else {
if (2047 >= codePoint) {
if (start + 1 >= maxBytes) break;
heap[start++] = 192 | (codePoint >> 6);
} else {
if (65535 >= codePoint) {
if (start + 2 >= maxBytes) break;
heap[start++] = 224 | (codePoint >> 12);
} else {
if (start + 3 >= maxBytes) break;
heap[start++] = 240 | (codePoint >> 18);
heap[start++] = 128 | ((codePoint >> 12) & 63);
}
heap[start++] = 128 | ((codePoint >> 6) & 63);
}
heap[start++] = 128 | (codePoint & 63);
}
}
heap[start] = 0;
return start - initialOffset;
}
function stringToUTF8(text, ptr, maxBytes) {
return stringToUTF8Array(text, HEAPU8, ptr, maxBytes);
}
function lengthBytesUTF8(text) {
for (var length = 0, index = 0; index < text.length; ++index) {
var codeUnit = text.charCodeAt(index);
127 >= codeUnit
? length++
: 2047 >= codeUnit
? (length += 2)
: 55296 <= codeUnit && 57343 >= codeUnit
? ((length += 4), ++index)
: (length += 3);
}
return length;
}
function addRunDependency() {
runDependencies++;
k.monitorRunDependencies && k.monitorRunDependencies(runDependencies);
}
function removeRunDependency() {
runDependencies--;
k.monitorRunDependencies && k.monitorRunDependencies(runDependencies);
if (
0 == runDependencies &&
(null !== runDependencyWatcher &&
(clearInterval(runDependencyWatcher), (runDependencyWatcher = null)),
dependenciesFulfilled)
) {
var onDependenciesReady = dependenciesFulfilled;
dependenciesFulfilled = null;
onDependenciesReady();
}
}
function abortRuntime(reason) {
if (k.onAbort) k.onAbort(reason);
reason = "Aborted(" + reason + ")";
printErr(reason);
aborted = !0;
exitStatus = 1;
throw new WebAssembly.RuntimeError(reason + ". Build with -sASSERTIONS for more info.");
}
function isDataURI(filename) {
return filename.startsWith("data:application/octet-stream;base64,");
}
function getBinarySync(filename) {
try {
if (filename == wasmBinaryFile && wasmBinary) return new Uint8Array(wasmBinary);
if (readBinary) return readBinary(filename);
throw "both async and sync fetching of the wasm failed";
} catch (loadError) {
abortRuntime(loadError);
}
}
function getBinaryPromise() {
if (wasmBinary || "function" != typeof fetch) {
return Promise.resolve().then(function () {
return getBinarySync(wasmBinaryFile);
});
}
function fetchOnce(cacheMode) {
var opts = { credentials: "same-origin" };
if (cacheMode) opts.cache = cacheMode;
return fetch(wasmBinaryFile, opts).then(function (response) {
if (!response.ok) throw "failed to load wasm binary file at '" + wasmBinaryFile + "' (" + response.status + ")";
return response.arrayBuffer();
});
}
return fetchOnce()
.catch(function () {
return fetchOnce("no-store");
})
.catch(function (fetchError) {
if (wasmBinary || readBinary) return getBinarySync(wasmBinaryFile);
throw fetchError;
});
}
function ExitStatus(status) {
this.name = "ExitStatus";
this.message = "Program terminated with exit(" + status + ")";
this.status = status;
}
function addOneShotListener(target, eventType, listener) {
target.addEventListener(eventType, listener, { once: !0 });
}
function resumeAudioOnGesture(context, targets) {
targets || (targets = [document, document.getElementById("canvas")]);
["keydown", "mousedown", "touchstart"].forEach(function (eventType) {
targets.forEach(function (target) {
target &&
addOneShotListener(target, eventType, () => {
"suspended" === context.state && context.resume();
});
});
});
}
function callRuntimeCallbacks(callbacks) {
for (; 0 < callbacks.length;) callbacks.shift()(k);
}
function withStackSave(callbackOrResult) {
var stackTop = stackSave();
callbackOrResult = callbackOrResult();
stackRestore(stackTop);
return callbackOrResult;
}
function getWasmTableEntry(index) {
var entry = wasmTableMirror[index];
entry ||
(index >= wasmTableMirror.length && (wasmTableMirror.length = index + 1),
(wasmTableMirror[index] = entry = wasmTable.get(index)));
return entry;
}
function dynCall(signatureOrFunction, indexOrResult, args) {
signatureOrFunction.includes("j")
? ((signatureOrFunction = k["dynCall_" + signatureOrFunction]),
(indexOrResult =
args && args.length
? signatureOrFunction.apply(null, [indexOrResult].concat(args))
: signatureOrFunction.call(null, indexOrResult)))
: (indexOrResult = getWasmTableEntry(indexOrResult).apply(null, args));
return indexOrResult;
}
function handleException(exception) {
if (exception instanceof ExitStatus || "unwind" == exception) return exitStatus;
quit(1, exception);
}
function setValue(ptr, value, type = "i8") {
type.endsWith("*") && (type = "*");
switch (type) {
case "i1":
HEAP8[ptr >> 0] = value;
break;
case "i8":
HEAP8[ptr >> 0] = value;
break;
case "i16":
HEAP16[ptr >> 1] = value;
break;
case "i32":
HEAP32[ptr >> 2] = value;
break;
case "i64":
i64Pair = [
value >>> 0,
((i64Scratch = value),
1 <= +Math.abs(i64Scratch)
? 0 < i64Scratch
? (Math.min(+Math.floor(i64Scratch / 4294967296), 4294967295) | 0) >>> 0
: ~~+Math.ceil((i64Scratch - +(~~i64Scratch >>> 0)) / 4294967296) >>> 0
: 0)
];
HEAP32[ptr >> 2] = i64Pair[0];
HEAP32[(ptr + 4) >> 2] = i64Pair[1];
break;
case "float":
HEAPF32[ptr >> 2] = value;
break;
case "double":
HEAPF64[ptr >> 3] = value;
break;
case "*":
HEAPU32[ptr >> 2] = value;
break;
default:
abortRuntime("invalid type for setValue: " + type);
}
}
function initRandomByte() {
if ("object" == typeof crypto && "function" == typeof crypto.getRandomValues) {
var randomByteBuffer = new Uint8Array(1);
return () => {
crypto.getRandomValues(randomByteBuffer);
return randomByteBuffer[0];
};
}
return () => abortRuntime("randomDevice");
}
function intArrayFromString(textOrCount, omitNul, lengthOrArray) {
lengthOrArray = 0 < lengthOrArray ? lengthOrArray : lengthBytesUTF8(textOrCount) + 1;
lengthOrArray = Array(lengthOrArray);
textOrCount = stringToUTF8Array(textOrCount, lengthOrArray, 0, lengthOrArray.length);
omitNul && (lengthOrArray.length = textOrCount);
return lengthOrArray;
}
function asyncLoad(url, onload, onerror, skipDependency) {
var dependencyId = skipDependency ? "" : "al " + url;
readAsync(
url,
(arrayBuffer) => {
arrayBuffer || abortRuntime('Loading data file "' + url + '" failed (no arrayBuffer).');
onload(new Uint8Array(arrayBuffer));
dependencyId && removeRunDependency(dependencyId);
},
() => {
if (onerror) onerror();
else throw 'Loading data file "' + url + '" failed.';
}
);
dependencyId && addRunDependency(dependencyId);
}
function setMainLoopTiming(mode, value) {
Browser.Kg.gj = mode;
Browser.Kg.hj = value;
if (!Browser.Kg.Xh) return 1;
Browser.Kg.Uj || (Browser.Kg.Uj = !0);
if (0 == mode)
((Browser.Kg.Ih = function () {
var delayMs = Math.max(0, Browser.Kg.Am + value - getNow()) | 0;
setTimeout(Browser.Kg.cj, delayMs);
}),
(Browser.Kg.method = "timeout"));
else if (1 == mode)
((Browser.Kg.Ih = function () {
Browser.requestAnimationFrame(Browser.Kg.cj);
}),
(Browser.Kg.method = "rAF"));
else if (2 == mode) {
if ("undefined" == typeof setImmediate) {
var immediateQueue = [];
addEventListener(
"message",
(messageEvent) => {
if ("setimmediate" === messageEvent.data || "setimmediate" === messageEvent.data.target)
(messageEvent.stopPropagation(), immediateQueue.shift()());
},
!0
);
setImmediate = function (task) {
immediateQueue.push(task);
postMessage("setimmediate", "*");
};
}
Browser.Kg.Ih = function () {
setImmediate(Browser.Kg.cj);
};
Browser.Kg.method = "immediate";
}
return 0;
}
function procExit(status) {
exitStatus = status;
if (!noExitRuntime) {
if (k.onExit) k.onExit(status);
aborted = !0;
}
quit(status, new ExitStatus(status));
}
function exitRuntime(status) {
exitStatus = status;
procExit(status);
}
function setMainLoop(callback, fps, simulateInfiniteLoop, arg, skipScheduling) {
!Browser.Kg.Xh ||
abortRuntime(
"emscripten_set_main_loop: there can only be one main loop function at once: call emscripten_cancel_main_loop to cancel the previous one before setting a new one with different parameters."
);
Browser.Kg.Xh = callback;
Browser.Kg.mj = arg;
var loopGeneration = Browser.Kg.Wh;
Browser.Kg.Uj = !1;
Browser.Kg.cj = function () {
if (!aborted)
if (0 < Browser.Kg.Qk.length) {
var startedAt = Date.now(),
blocker = Browser.Kg.Qk.shift();
blocker.Xh(blocker.mj);
if (Browser.Kg.Tj) {
var remainingBlockers = Browser.Kg.Tj,
nextRemaining = 0 == remainingBlockers % 1 ? remainingBlockers - 1 : Math.floor(remainingBlockers);
Browser.Kg.Tj = blocker.Pm ? nextRemaining : (8 * remainingBlockers + (nextRemaining + 0.5)) / 9;
}
print('main loop blocker "' + blocker.name + '" took ' + (Date.now() - startedAt) + " ms");
Browser.Kg.Hm();
loopGeneration < Browser.Kg.Wh || setTimeout(Browser.Kg.cj, 0);
} else
loopGeneration < Browser.Kg.Wh ||
((Browser.Kg.qj = (Browser.Kg.qj + 1) | 0),
1 == Browser.Kg.gj && 1 < Browser.Kg.hj && 0 != Browser.Kg.qj % Browser.Kg.hj
? Browser.Kg.Ih()
: (0 == Browser.Kg.gj && (Browser.Kg.Am = getNow()),
Browser.Kg.tm(callback),
loopGeneration < Browser.Kg.Wh ||
("object" == typeof SDL && SDL.audio && SDL.audio.lm && SDL.audio.lm(),
Browser.Kg.Ih())));
};
skipScheduling ||
(fps && 0 < fps ? setMainLoopTiming(0, 1e3 / fps) : setMainLoopTiming(1, 1), Browser.Kg.Ih());
if (simulateInfiniteLoop) throw "unwind";
}
function callUserCallback(callback) {
if (!aborted)
try {
callback();
} catch (callbackError) {
handleException(callbackError);
}
}
function safeSetTimeout(callback, delay) {
return setTimeout(function () {
callUserCallback(callback);
}, delay);
}
function warnOnce(message) {
warnOnce.Wj || (warnOnce.Wj = {});
warnOnce.Wj[message] || ((warnOnce.Wj[message] = 1), printErr(message));
}
function allocateUTF8(text) {
var length = lengthBytesUTF8(text) + 1,
ptr = _malloc(length);
ptr && stringToUTF8Array(text, HEAP8, ptr, length);
return ptr;
}
function readAsmConstArgs(sigPtr, argsPtr) {
asmArgs.length = 0;
var argType;
for (argsPtr >>= 2; (argType = HEAPU8[sigPtr++]);)
((argsPtr += (105 != argType) & argsPtr),
asmArgs.push(105 == argType ? HEAP32[argsPtr] : HEAPF64[argsPtr++ >> 1]),
++argsPtr);
return asmArgs;
}
function invokeAsmConst(key, signatureOrArgs, argsPtr) {
signatureOrArgs = readAsmConstArgs(signatureOrArgs, argsPtr);
return asmConsts[key].apply(null, signatureOrArgs);
}
function findEventTarget(selectorOrId) {
selectorOrId = 2 < selectorOrId ? UTF8ToString(selectorOrId) : selectorOrId;
return specialEventTargets[selectorOrId] || document.querySelector(selectorOrId);
}
function getCanvasSize(canvas) {
return withStackSave(function () {
var widthPtr = stackAlloc(8),
heightPtr = widthPtr + 4,
canvasIdOrElement = stackAlloc(canvas.id.length + 1);
stringToUTF8(canvas.id, canvasIdOrElement, canvas.id.length + 1);
if ((canvasIdOrElement = findEventTarget(canvasIdOrElement))) ((HEAP32[widthPtr >> 2] = canvasIdOrElement.width), (HEAP32[heightPtr >> 2] = canvasIdOrElement.height));
return [HEAP32[widthPtr >> 2], HEAP32[heightPtr >> 2]];
});
}
function setCanvasElementSize(target, width, height) {
target = findEventTarget(target);
if (!target) return -4;
target.width = width;
target.height = height;
return 0;
}
function setCanvasSize(canvas, width, height) {
canvas.Om
? withStackSave(function () {
var canvasIdPtr = stackAlloc(canvas.id.length + 1);
stringToUTF8(canvas.id, canvasIdPtr, canvas.id.length + 1);
setCanvasElementSize(canvasIdPtr, width, height);
})
: ((canvas.width = width), (canvas.height = height));
}
function installFullscreenRestore(canvas) {
function restoreCanvas() {
document.fullscreenElement ||
document.webkitFullscreenElement ||
document.msFullscreenElement ||
(document.removeEventListener("fullscreenchange", restoreCanvas),
document.removeEventListener("webkitfullscreenchange", restoreCanvas),
setCanvasSize(canvas, savedWidth, savedHeight),
(canvas.style.width = cssWidth),
(canvas.style.height = cssHeight),
(canvas.style.backgroundColor = canvasBackground),
bodyBackground || (document.body.style.backgroundColor = "white"),
(document.body.style.backgroundColor = bodyBackground),
(canvas.style.paddingLeft = paddingLeft),
(canvas.style.paddingRight = paddingRight),
(canvas.style.paddingTop = paddingTop),
(canvas.style.paddingBottom = paddingBottom),
(canvas.style.marginLeft = marginLeft),
(canvas.style.marginRight = marginRight),
(canvas.style.marginTop = marginTop),
(canvas.style.marginBottom = marginBottom),
(document.body.style.margin = bodyMargin),
(document.documentElement.style.overflow = rootOverflow),
(document.body.scroll = bodyScroll),
(canvas.style.Hh = imageRendering),
canvas.mi && canvas.mi.Dh.viewport(0, 0, savedWidth, savedHeight),
currentFullscreenStrategy.Mi &&
getWasmTableEntry(currentFullscreenStrategy.Mi)(37, 0, currentFullscreenStrategy.gk));
}
var savedSize = getCanvasSize(canvas),
savedWidth = savedSize[0],
savedHeight = savedSize[1],
cssWidth = canvas.style.width,
cssHeight = canvas.style.height,
canvasBackground = canvas.style.backgroundColor,
bodyBackground = document.body.style.backgroundColor,
paddingLeft = canvas.style.paddingLeft,
paddingRight = canvas.style.paddingRight,
paddingTop = canvas.style.paddingTop,
paddingBottom = canvas.style.paddingBottom,
marginLeft = canvas.style.marginLeft,
marginRight = canvas.style.marginRight,
marginTop = canvas.style.marginTop,
marginBottom = canvas.style.marginBottom,
bodyMargin = document.body.style.margin,
rootOverflow = document.documentElement.style.overflow,
bodyScroll = document.body.scroll,
imageRendering = canvas.style.Hh;
document.addEventListener("fullscreenchange", restoreCanvas);
document.addEventListener("webkitfullscreenchange", restoreCanvas);
return restoreCanvas;
}
function setCanvasPadding(canvas, paddingTop, paddingLeft) {
canvas.style.paddingLeft = canvas.style.paddingRight = paddingLeft + "px";
canvas.style.paddingTop = canvas.style.paddingBottom = paddingTop + "px";
}
function getBoundingClientRect(target) {
return 0 > specialEventTargets.indexOf(target)
? target.getBoundingClientRect()
: { left: 0, top: 0 };
}
function requestFullscreenNow(target, strategy) {
if (0 != strategy.Vj || 0 != strategy.oj) {
installFullscreenRestore(target);
var outputWidth = strategy.ym ? innerWidth : screen.width,
outputHeight = strategy.ym ? innerHeight : screen.height,
boundsOrHeight = getBoundingClientRect(target),
fitExtentOrScale = boundsOrHeight.width;
boundsOrHeight = boundsOrHeight.height;
var sizeOrHeight = getCanvasSize(target),
canvasWidth = sizeOrHeight[0];
sizeOrHeight = sizeOrHeight[1];
3 == strategy.Vj
? (setCanvasPadding(target, (outputHeight - boundsOrHeight) / 2, (outputWidth - fitExtentOrScale) / 2), (outputWidth = fitExtentOrScale), (outputHeight = boundsOrHeight))
: 2 == strategy.Vj &&
(outputWidth * sizeOrHeight < canvasWidth * outputHeight
? ((fitExtentOrScale = (sizeOrHeight * outputWidth) / canvasWidth), setCanvasPadding(target, (outputHeight - fitExtentOrScale) / 2, 0), (outputHeight = fitExtentOrScale))
: ((fitExtentOrScale = (canvasWidth * outputHeight) / sizeOrHeight), setCanvasPadding(target, 0, (outputWidth - fitExtentOrScale) / 2), (outputWidth = fitExtentOrScale)));
target.style.backgroundColor || (target.style.backgroundColor = "black");
document.body.style.backgroundColor || (document.body.style.backgroundColor = "black");
target.style.width = outputWidth + "px";
target.style.height = outputHeight + "px";
1 == strategy.Il &&
((target.style.Hh = "optimizeSpeed"),
(target.style.Hh = "-moz-crisp-edges"),
(target.style.Hh = "-o-crisp-edges"),
(target.style.Hh = "-webkit-optimize-contrast"),
(target.style.Hh = "optimize-contrast"),
(target.style.Hh = "crisp-edges"),
(target.style.Hh = "pixelated"));
fitExtentOrScale = 2 == strategy.oj ? devicePixelRatio : 1;
0 != strategy.oj &&
((outputWidth = (outputWidth * fitExtentOrScale) | 0),
(outputHeight = (outputHeight * fitExtentOrScale) | 0),
setCanvasSize(target, outputWidth, outputHeight),
target.mi && target.mi.Dh.viewport(0, 0, outputWidth, outputHeight));
}
if (target.requestFullscreen) target.requestFullscreen();
else if (target.webkitRequestFullscreen)
target.webkitRequestFullscreen(Element.ALLOW_KEYBOARD_INPUT);
else return JSEvents.fullscreenEnabled() ? -3 : -1;
currentFullscreenStrategy = strategy;
strategy.Mi && getWasmTableEntry(strategy.Mi)(37, 0, strategy.gk);
return 0;
}
function requestPointerLockNow(target) {
if (target.requestPointerLock) target.requestPointerLock();
else if (target.bj) target.bj();
else return document.body.requestPointerLock || document.body.bj ? -3 : -1;
return 0;
}
function fillGamepadEventData(dataPtr, gamepad) {
HEAPF64[dataPtr >> 3] = gamepad.timestamp;
for (var index = 0; index < gamepad.axes.length; ++index) HEAPF64[(dataPtr + 8 * index + 16) >> 3] = gamepad.axes[index];
for (index = 0; index < gamepad.buttons.length; ++index)
HEAPF64[(dataPtr + 8 * index + 528) >> 3] =
"object" == typeof gamepad.buttons[index] ? gamepad.buttons[index].value : gamepad.buttons[index];
for (index = 0; index < gamepad.buttons.length; ++index)
HEAP32[(dataPtr + 4 * index + 1040) >> 2] =
"object" == typeof gamepad.buttons[index] ? gamepad.buttons[index].pressed : 1 == gamepad.buttons[index];
HEAP32[(dataPtr + 1296) >> 2] = gamepad.connected;
HEAP32[(dataPtr + 1300) >> 2] = gamepad.index;
HEAP32[(dataPtr + 8) >> 2] = gamepad.axes.length;
HEAP32[(dataPtr + 12) >> 2] = gamepad.buttons.length;
stringToUTF8(gamepad.id, dataPtr + 1304, 64);
stringToUTF8(gamepad.mapping, dataPtr + 1368, 64);
}
function glGenerateObjects(count, outPtr, method, objects) {
for (var index = 0; index < count; index++) {
var object = GLctx[method](),
handle = object && GL.Yh(objects);
object ? ((object.name = handle), (objects[handle] = object)) : GL.Jg(1282);
HEAP32[(outPtr + 4 * index) >> 2] = handle;
}
}
function glGetActiveInfo(method, program, index, maxLength, lengthOut, sizeOut, typeOut, nameOut) {
program = GL.Pg[program];
if ((method = GLctx[method](program, index)))
((maxLength = nameOut && stringToUTF8(method.name, nameOut, maxLength)),
lengthOut && (HEAP32[lengthOut >> 2] = maxLength),
sizeOut && (HEAP32[sizeOut >> 2] = method.size),
typeOut && (HEAP32[typeOut >> 2] = method.type));
}
function writeI64(ptr, value) {
HEAPU32[ptr >> 2] = value;
HEAPU32[(ptr + 4) >> 2] = (value - HEAPU32[ptr >> 2]) / 4294967296;
}
function glGetParameter(pname, outPtr, type) {
if (outPtr) {
var scalarValue = undefinedSentinel;
switch (pname) {
case 36346:
scalarValue = 1;
break;
case 36344:
0 != type && 1 != type && GL.Jg(1280);
return;
case 34814:
case 36345:
scalarValue = 0;
break;
case 34466:
var parameterValue = GLctx.getParameter(34467);
scalarValue = parameterValue ? parameterValue.length : 0;
break;
case 33309:
if (2 > GL.Xg.version) {
GL.Jg(1282);
return;
}
scalarValue = 2 * (GLctx.getSupportedExtensions() || []).length;
break;
case 33307:
case 33308:
if (2 > GL.Xg.version) {
GL.Jg(1280);
return;
}
scalarValue = 33307 == pname ? 3 : 0;
}
if (scalarValue === undefinedSentinel)
switch (((parameterValue = GLctx.getParameter(pname)), typeof parameterValue)) {
case "number":
scalarValue = parameterValue;
break;
case "boolean":
scalarValue = parameterValue ? 1 : 0;
break;
case "string":
GL.Jg(1280);
return;
case "object":
if (null === parameterValue)
switch (pname) {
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
scalarValue = 0;
break;
default:
GL.Jg(1280);
return;
}
else {
if (
parameterValue instanceof Float32Array ||
parameterValue instanceof Uint32Array ||
parameterValue instanceof Int32Array ||
parameterValue instanceof Array
) {
for (pname = 0; pname < parameterValue.length; ++pname)
switch (type) {
case 0:
HEAP32[(outPtr + 4 * pname) >> 2] = parameterValue[pname];
break;
case 2:
HEAPF32[(outPtr + 4 * pname) >> 2] = parameterValue[pname];
break;
case 4:
HEAP8[(outPtr + pname) >> 0] = parameterValue[pname] ? 1 : 0;
}
return;
}
try {
scalarValue = parameterValue.name | 0;
} catch (parameterError) {
GL.Jg(1280);
printErr(
"GL_INVALID_ENUM in glGet" +
type +
"v: Unknown object returned from WebGL getParameter(" +
pname +
")! (error: " +
parameterError +
")"
);
return;
}
}
break;
default:
GL.Jg(1280);
printErr(
"GL_INVALID_ENUM in glGet" +
type +
"v: Native code calling glGet" +
type +
"v(" +
pname +
") and it returns " +
parameterValue +
" of type " +
typeof parameterValue +
"!"
);
return;
}
switch (type) {
case 1:
writeI64(outPtr, scalarValue);
break;
case 0:
HEAP32[outPtr >> 2] = scalarValue;
break;
case 2:
HEAPF32[outPtr >> 2] = scalarValue;
break;
case 4:
HEAP8[outPtr >> 0] = scalarValue ? 1 : 0;
}
} else GL.Jg(1281);
}
function glGetIndexedParameter(pname, index, outPtr, type) {
if (outPtr) {
index = GLctx.getIndexedParameter(pname, index);
switch (typeof index) {
case "boolean":
pname = index ? 1 : 0;
break;
case "number":
pname = index;
break;
case "object":
if (null === index)
switch (pname) {
case 35983:
case 35368:
pname = 0;
break;
default:
GL.Jg(1280);
return;
}
else if (index instanceof WebGLBuffer) pname = index.name | 0;
else {
GL.Jg(1280);
return;
}
break;
default:
GL.Jg(1280);
return;
}
switch (type) {
case 1:
writeI64(outPtr, pname);
break;
case 0:
HEAP32[outPtr >> 2] = pname;
break;
case 2:
HEAPF32[outPtr >> 2] = pname;
break;
case 4:
HEAP8[outPtr >> 0] = pname ? 1 : 0;
break;
default:
throw "internal emscriptenWebGLGetIndexed() error, bad type: " + type;
}
} else GL.Jg(1281);
}
function glAllocateString(text) {
var bufferSize = lengthBytesUTF8(text) + 1,
dataPtr = _malloc(bufferSize);
stringToUTF8(text, dataPtr, bufferSize);
return dataPtr;
}
function uniformSuffixOffset(name) {
return "]" == name.slice(-1) && name.lastIndexOf("[");
}
function prepareUniformLocations(program) {
var locations = program.Ii,
uniformsByName = program.bl,
uniformIndex;
if (!locations)
for (
program.Ii = locations = {}, program.al = {}, uniformIndex = 0;
uniformIndex < GLctx.getProgramParameter(program, 35718);
++uniformIndex
) {
var activeOrSize = GLctx.getActiveUniform(program, uniformIndex);
var nameOrIndex = activeOrSize.name;
activeOrSize = activeOrSize.size;
var suffixOrBase = uniformSuffixOffset(nameOrIndex);
suffixOrBase = 0 < suffixOrBase ? nameOrIndex.slice(0, suffixOrBase) : nameOrIndex;
var locationIndex = program.$j;
program.$j += activeOrSize;
uniformsByName[suffixOrBase] = [activeOrSize, locationIndex];
for (nameOrIndex = 0; nameOrIndex < activeOrSize; ++nameOrIndex) ((locations[locationIndex] = nameOrIndex), (program.al[locationIndex++] = suffixOrBase));
}
}
function resolveUniformLocation(index) {
var program = GLctx.ul;
if (program) {
var location = program.Ii[index];
"number" == typeof location &&
(program.Ii[index] = location = GLctx.getUniformLocation(program, program.al[index] + (0 < location ? "[" + location + "]" : "")));
return location;
}
GL.Jg(1282);
}
function glGetUniform(program, location, outPtr, type) {
if (outPtr)
if (
((program = GL.Pg[program]),
prepareUniformLocations(program),
(program = GLctx.getUniform(program, resolveUniformLocation(location))),
"number" == typeof program || "boolean" == typeof program)
)
switch (type) {
case 0:
HEAP32[outPtr >> 2] = program;
break;
case 2:
HEAPF32[outPtr >> 2] = program;
}
else
for (location = 0; location < program.length; location++)
switch (type) {
case 0:
HEAP32[(outPtr + 4 * location) >> 2] = program[location];
break;
case 2:
HEAPF32[(outPtr + 4 * location) >> 2] = program[location];
}
else GL.Jg(1281);
}
function glGetVertexAttrib(index, pname, outPtr, type) {
if (outPtr)
if (((index = GLctx.getVertexAttrib(index, pname)), 34975 == pname))
HEAP32[outPtr >> 2] = index && index.name;
else if ("number" == typeof index || "boolean" == typeof index)
switch (type) {
case 0:
HEAP32[outPtr >> 2] = index;
break;
case 2:
HEAPF32[outPtr >> 2] = index;
break;
case 5:
HEAP32[outPtr >> 2] = Math.fround(index);
}
else
for (pname = 0; pname < index.length; pname++)
switch (type) {
case 0:
HEAP32[(outPtr + 4 * pname) >> 2] = index[pname];
break;
case 2:
HEAPF32[(outPtr + 4 * pname) >> 2] = index[pname];
break;
case 5:
HEAP32[(outPtr + 4 * pname) >> 2] = Math.fround(index[pname]);
}
else GL.Jg(1281);
}
function heapForGLType(type) {
type -= 5120;
return 0 == type
? HEAP8
: 1 == type
? HEAPU8
: 2 == type
? HEAP16
: 4 == type
? HEAP32
: 6 == type
? HEAPF32
: 5 == type || 28922 == type || 28520 == type || 30779 == type || 30782 == type
? HEAPU32
: HEAPU16;
}
function heapElementShift(heap) {
return 31 - Math.clz32(heap.BYTES_PER_ELEMENT);
}
function requestFullscreenStrategy(target, strategy) {
if (!JSEvents.fullscreenEnabled()) return -1;
target = findEventTarget(target);
return target
? target.requestFullscreen || target.webkitRequestFullscreen
? JSEvents.nj()
? requestFullscreenNow(target, strategy)
: strategy.Al
? (JSEvents.pk(requestFullscreenNow, 1, [target, strategy]), 1)
: -2
: -3
: -4;
}
function registerBeforeUnloadEvent(target, userData, useCapture, callbackPtr, eventTypeId, eventType) {
target = {
target: findEventTarget(target),
Yg: eventType,
hh: callbackPtr,
kh: function (domEvent) {
domEvent = domEvent || event;
var returnMessage = getWasmTableEntry(callbackPtr)(eventTypeId, 0, userData);
returnMessage && (returnMessage = UTF8ToString(returnMessage));
if (returnMessage) return (domEvent.preventDefault(), (domEvent.returnValue = returnMessage));
},
gh: useCapture
};
JSEvents.mh(target);
}
function registerFocusEvent(target, userData, useCapture, callbackPtr, eventTypeId, eventType) {
JSEvents.vk || (JSEvents.vk = _malloc(256));
target = {
target: findEventTarget(target),
Yg: eventType,
hh: callbackPtr,
kh: function (domEvent) {
domEvent = domEvent || event;
var elementId = domEvent.target.id ? domEvent.target.id : "",
eventPtr = JSEvents.vk;
stringToUTF8(JSEvents.Aj(domEvent.target), eventPtr + 0, 128);
stringToUTF8(elementId, eventPtr + 128, 128);
getWasmTableEntry(callbackPtr)(eventTypeId, eventPtr, userData) && domEvent.preventDefault();
},
gh: useCapture
};
JSEvents.mh(target);
}
function registerFullscreenEvent(target, userData, useCapture, callbackPtr, eventTypeId, eventType) {
JSEvents.wk || (JSEvents.wk = _malloc(280));
JSEvents.mh({
target: target,
Yg: eventType,
hh: callbackPtr,
kh: function (domEvent) {
domEvent = domEvent || event;
var eventPtr = JSEvents.wk,
fullscreenElement =
document.fullscreenElement ||
document.mozFullScreenElement ||
document.webkitFullscreenElement ||
document.msFullscreenElement,
isFullscreen = !!fullscreenElement;
HEAP32[eventPtr >> 2] = isFullscreen;
HEAP32[(eventPtr + 4) >> 2] = JSEvents.fullscreenEnabled();
var reportedElement = isFullscreen ? fullscreenElement : JSEvents.km,
elementId = reportedElement && reportedElement.id ? reportedElement.id : "";
stringToUTF8(JSEvents.Aj(reportedElement), eventPtr + 8, 128);
stringToUTF8(elementId, eventPtr + 136, 128);
HEAP32[(eventPtr + 264) >> 2] = reportedElement ? reportedElement.clientWidth : 0;
HEAP32[(eventPtr + 268) >> 2] = reportedElement ? reportedElement.clientHeight : 0;
HEAP32[(eventPtr + 272) >> 2] = screen.width;
HEAP32[(eventPtr + 276) >> 2] = screen.height;
isFullscreen && (JSEvents.km = fullscreenElement);
getWasmTableEntry(callbackPtr)(eventTypeId, eventPtr, userData) && domEvent.preventDefault();
},
gh: useCapture
});
}
function registerGamepadEvent(target, userData, useCapture, callbackPtr, eventTypeId, eventType) {
JSEvents.yk || (JSEvents.yk = _malloc(1432));
target = {
target: findEventTarget(target),
oi: !0,
Yg: eventType,
hh: callbackPtr,
kh: function (domEvent) {
domEvent = domEvent || event;
var eventPtr = JSEvents.yk;
fillGamepadEventData(eventPtr, domEvent.gamepad);
getWasmTableEntry(callbackPtr)(eventTypeId, eventPtr, userData) && domEvent.preventDefault();
},
gh: useCapture
};
JSEvents.mh(target);
}
function registerKeyboardEvent(target, userData, useCapture, callbackPtr, eventTypeId, eventType) {
JSEvents.Hk || (JSEvents.Hk = _malloc(176));
target = {
target: findEventTarget(target),
oi: !0,
Yg: eventType,
hh: callbackPtr,
kh: function (domEvent) {
var eventPtr = JSEvents.Hk;
HEAPF64[eventPtr >> 3] = domEvent.timeStamp;
var wordIndex = eventPtr >> 2;
HEAP32[wordIndex + 2] = domEvent.location;
HEAP32[wordIndex + 3] = domEvent.ctrlKey;
HEAP32[wordIndex + 4] = domEvent.shiftKey;
HEAP32[wordIndex + 5] = domEvent.altKey;
HEAP32[wordIndex + 6] = domEvent.metaKey;
HEAP32[wordIndex + 7] = domEvent.repeat;
HEAP32[wordIndex + 8] = domEvent.charCode;
HEAP32[wordIndex + 9] = domEvent.keyCode;
HEAP32[wordIndex + 10] = domEvent.which;
stringToUTF8(domEvent.key || "", eventPtr + 44, 32);
stringToUTF8(domEvent.code || "", eventPtr + 76, 32);
stringToUTF8(domEvent.char || "", eventPtr + 108, 32);
stringToUTF8(domEvent.locale || "", eventPtr + 140, 32);
getWasmTableEntry(callbackPtr)(eventTypeId, eventPtr, userData) && domEvent.preventDefault();
},
gh: useCapture
};
JSEvents.mh(target);
}
function fillMouseEventData(dataPtr, mouseEvent, target) {
HEAPF64[dataPtr >> 3] = mouseEvent.timeStamp;
dataPtr >>= 2;
HEAP32[dataPtr + 2] = mouseEvent.screenX;
HEAP32[dataPtr + 3] = mouseEvent.screenY;
HEAP32[dataPtr + 4] = mouseEvent.clientX;
HEAP32[dataPtr + 5] = mouseEvent.clientY;
HEAP32[dataPtr + 6] = mouseEvent.ctrlKey;
HEAP32[dataPtr + 7] = mouseEvent.shiftKey;
HEAP32[dataPtr + 8] = mouseEvent.altKey;
HEAP32[dataPtr + 9] = mouseEvent.metaKey;
HEAP16[2 * dataPtr + 20] = mouseEvent.button;
HEAP16[2 * dataPtr + 21] = mouseEvent.buttons;
HEAP32[dataPtr + 11] = mouseEvent.movementX;
HEAP32[dataPtr + 12] = mouseEvent.movementY;
target = getBoundingClientRect(target);
HEAP32[dataPtr + 13] = mouseEvent.clientX - target.left;
HEAP32[dataPtr + 14] = mouseEvent.clientY - target.top;
}
function registerMouseEvent(target, userData, useCapture, callbackPtr, eventTypeId, eventType) {
JSEvents.Mj || (JSEvents.Mj = _malloc(72));
target = findEventTarget(target);
JSEvents.mh({
target: target,
oi: "mousemove" != eventType && "mouseenter" != eventType && "mouseleave" != eventType,
Yg: eventType,
hh: callbackPtr,
kh: function (domEvent) {
domEvent = domEvent || event;
fillMouseEventData(JSEvents.Mj, domEvent, target);
getWasmTableEntry(callbackPtr)(eventTypeId, JSEvents.Mj, userData) && domEvent.preventDefault();
},
gh: useCapture
});
}
function registerPointerLockEvent(target, userData, useCapture, callbackPtr, eventTypeId, eventType) {
JSEvents.Ok || (JSEvents.Ok = _malloc(260));
JSEvents.mh({
target: target,
Yg: eventType,
hh: callbackPtr,
kh: function (domEvent) {
domEvent = domEvent || event;
var eventPtr = JSEvents.Ok,
lockedElement = document.pointerLockElement || document.on || document.Kn || document.qn;
HEAP32[eventPtr >> 2] = !!lockedElement;
var elementId = lockedElement && lockedElement.id ? lockedElement.id : "";
stringToUTF8(JSEvents.Aj(lockedElement), eventPtr + 4, 128);
stringToUTF8(elementId, eventPtr + 132, 128);
getWasmTableEntry(callbackPtr)(eventTypeId, eventPtr, userData) && domEvent.preventDefault();
},
gh: useCapture
});
}
function registerUIEvent(target, userData, useCapture, callbackPtr, eventTypeId, eventType) {
JSEvents.$k || (JSEvents.$k = _malloc(36));
target = findEventTarget(target);
JSEvents.mh({
target: target,
Yg: eventType,
hh: callbackPtr,
kh: function (domEvent) {
domEvent = domEvent || event;
if (domEvent.target == target) {
var bodyElement = document.body;
if (bodyElement) {
var eventPtr = JSEvents.$k;
HEAP32[eventPtr >> 2] = domEvent.detail;
HEAP32[(eventPtr + 4) >> 2] = bodyElement.clientWidth;
HEAP32[(eventPtr + 8) >> 2] = bodyElement.clientHeight;
HEAP32[(eventPtr + 12) >> 2] = innerWidth;
HEAP32[(eventPtr + 16) >> 2] = innerHeight;
HEAP32[(eventPtr + 20) >> 2] = outerWidth;
HEAP32[(eventPtr + 24) >> 2] = outerHeight;
HEAP32[(eventPtr + 28) >> 2] = pageXOffset;
HEAP32[(eventPtr + 32) >> 2] = pageYOffset;
getWasmTableEntry(callbackPtr)(eventTypeId, eventPtr, userData) && domEvent.preventDefault();
}
}
},
gh: useCapture
});
}
function registerTouchEvent(target, userData, useCapture, callbackPtr, eventTypeId, eventType) {
JSEvents.Yk || (JSEvents.Yk = _malloc(1696));
target = findEventTarget(target);
JSEvents.mh({
target: target,
oi: "touchstart" == eventType || "touchend" == eventType,
Yg: eventType,
hh: callbackPtr,
kh: function (domEvent) {
for (var touch, byIdentifier = {}, touchesOrEventPtr = domEvent.touches, touchIndex = 0; touchIndex < touchesOrEventPtr.length; ++touchIndex)
((touch = touchesOrEventPtr[touchIndex]), (touch.Fk = touch.Nk = 0), (byIdentifier[touch.identifier] = touch));
for (touchIndex = 0; touchIndex < domEvent.changedTouches.length; ++touchIndex)
((touch = domEvent.changedTouches[touchIndex]), (touch.Fk = 1), (byIdentifier[touch.identifier] = touch));
for (touchIndex = 0; touchIndex < domEvent.targetTouches.length; ++touchIndex) byIdentifier[domEvent.targetTouches[touchIndex].identifier].Nk = 1;
touchesOrEventPtr = JSEvents.Yk;
HEAPF64[touchesOrEventPtr >> 3] = domEvent.timeStamp;
var wordIndex = touchesOrEventPtr >> 2;
HEAP32[wordIndex + 3] = domEvent.ctrlKey;
HEAP32[wordIndex + 4] = domEvent.shiftKey;
HEAP32[wordIndex + 5] = domEvent.altKey;
HEAP32[wordIndex + 6] = domEvent.metaKey;
wordIndex += 7;
var targetBounds = getBoundingClientRect(target),
count = 0;
for (touchIndex in byIdentifier)
if (
((touch = byIdentifier[touchIndex]),
(HEAP32[wordIndex + 0] = touch.identifier),
(HEAP32[wordIndex + 1] = touch.screenX),
(HEAP32[wordIndex + 2] = touch.screenY),
(HEAP32[wordIndex + 3] = touch.clientX),
(HEAP32[wordIndex + 4] = touch.clientY),
(HEAP32[wordIndex + 5] = touch.pageX),
(HEAP32[wordIndex + 6] = touch.pageY),
(HEAP32[wordIndex + 7] = touch.Fk),
(HEAP32[wordIndex + 8] = touch.Nk),
(HEAP32[wordIndex + 9] = touch.clientX - targetBounds.left),
(HEAP32[wordIndex + 10] = touch.clientY - targetBounds.top),
(wordIndex += 13),
31 < ++count)
)
break;
HEAP32[(touchesOrEventPtr + 8) >> 2] = count;
getWasmTableEntry(callbackPtr)(eventTypeId, touchesOrEventPtr, userData) && domEvent.preventDefault();
},
gh: useCapture
});
}
function registerVisibilityEvent(target, userData, useCapture, callbackPtr, eventTypeId, eventType) {
JSEvents.cl || (JSEvents.cl = _malloc(8));
JSEvents.mh({
target: target,
Yg: eventType,
hh: callbackPtr,
kh: function (domEvent) {
domEvent = domEvent || event;
var eventPtr = JSEvents.cl,
stateIndex = ["hidden", "visible", "prerender", "unloaded"].indexOf(document.visibilityState);
HEAP32[eventPtr >> 2] = document.hidden;
HEAP32[(eventPtr + 4) >> 2] = stateIndex;
getWasmTableEntry(callbackPtr)(eventTypeId, eventPtr, userData) && domEvent.preventDefault();
},
gh: useCapture
});
}
function registerWheelEvent(target, userData, useCapture, callbackPtr, eventTypeId, eventType) {
JSEvents.dl || (JSEvents.dl = _malloc(104));
JSEvents.mh({
target: target,
oi: !0,
Yg: eventType,
hh: callbackPtr,
kh: function (domEvent) {
domEvent = domEvent || event;
var eventPtr = JSEvents.dl;
fillMouseEventData(eventPtr, domEvent, target);
HEAPF64[(eventPtr + 72) >> 3] = domEvent.deltaX;
HEAPF64[(eventPtr + 80) >> 3] = domEvent.deltaY;
HEAPF64[(eventPtr + 88) >> 3] = domEvent.deltaZ;
HEAP32[(eventPtr + 96) >> 2] = domEvent.deltaMode;
getWasmTableEntry(callbackPtr)(eventTypeId, eventPtr, userData) && domEvent.preventDefault();
},
gh: useCapture
});
}
function fetchXHR(fetchPtr, onSuccess, onError, onProgress, onReadyStateChange) {
function saveResponse(copyToMemory) {
var dataPtr = 0,
byteLength = 0;
copyToMemory &&
((byteLength = xhr.response ? xhr.response.byteLength : 0),
(dataPtr = _malloc(byteLength)),
HEAPU8.set(new Uint8Array(xhr.response), dataPtr));
HEAPU32[(fetchPtr + 12) >> 2] = dataPtr;
Fetch.dh(fetchPtr + 16, byteLength);
}
var urlPtrHeadersOrBody = HEAPU32[(fetchPtr + 8) >> 2];
if (urlPtrHeadersOrBody) {
var urlOrValue = window.__worldLocal.http(UTF8ToString(urlPtrHeadersOrBody)),
attrsOrSize = fetchPtr + 112,
methodOrHeader = UTF8ToString(attrsOrSize);
methodOrHeader || (methodOrHeader = "GET");
var flagsOrSync = HEAPU32[(attrsOrSize + 52) >> 2],
timeoutMs = HEAPU32[(attrsOrSize + 56) >> 2],
includeCredentials = !!HEAPU32[(attrsOrSize + 60) >> 2],
username = HEAPU32[(attrsOrSize + 68) >> 2],
password = HEAPU32[(attrsOrSize + 72) >> 2];
urlPtrHeadersOrBody = HEAPU32[(attrsOrSize + 76) >> 2];
var mimeTypePtr = HEAPU32[(attrsOrSize + 80) >> 2],
requestDataPtr = HEAPU32[(attrsOrSize + 84) >> 2];
attrsOrSize = HEAPU32[(attrsOrSize + 88) >> 2];
var loadToMemory = !!(flagsOrSync & 1),
streamData = !!(flagsOrSync & 2);
flagsOrSync = !!(flagsOrSync & 64);
username = username ? UTF8ToString(username) : undefinedSentinel;
password = password ? UTF8ToString(password) : undefinedSentinel;
var xhr = new XMLHttpRequest();
xhr.withCredentials = includeCredentials;
xhr.open(methodOrHeader, urlOrValue, !flagsOrSync, username, password);
flagsOrSync || (xhr.timeout = timeoutMs);
xhr.In = urlOrValue;
xhr.responseType = "arraybuffer";
mimeTypePtr && ((urlOrValue = UTF8ToString(mimeTypePtr)), xhr.overrideMimeType(urlOrValue));
if (urlPtrHeadersOrBody)
for (;;) {
methodOrHeader = HEAPU32[urlPtrHeadersOrBody >> 2];
if (!methodOrHeader) break;
urlOrValue = HEAPU32[(urlPtrHeadersOrBody + 4) >> 2];
if (!urlOrValue) break;
urlPtrHeadersOrBody += 8;
methodOrHeader = UTF8ToString(methodOrHeader);
urlOrValue = UTF8ToString(urlOrValue);
xhr.setRequestHeader(methodOrHeader, urlOrValue);
}
Fetch.bk.push(xhr);
HEAPU32[(fetchPtr + 0) >> 2] = Fetch.bk.length;
urlPtrHeadersOrBody = requestDataPtr && attrsOrSize ? HEAPU8.slice(requestDataPtr, requestDataPtr + attrsOrSize) : null;
xhr.onload = (loadEvent) => {
saveResponse(loadToMemory && !streamData);
var byteLength = xhr.response ? xhr.response.byteLength : 0;
Fetch.dh(fetchPtr + 24, 0);
byteLength && Fetch.dh(fetchPtr + 32, byteLength);
HEAPU16[(fetchPtr + 40) >> 1] = xhr.readyState;
HEAPU16[(fetchPtr + 42) >> 1] = xhr.status;
xhr.statusText && stringToUTF8(xhr.statusText, fetchPtr + 44, 64);
200 <= xhr.status && 300 > xhr.status
? onSuccess && onSuccess(fetchPtr, xhr, loadEvent)
: onError && onError(fetchPtr, xhr, loadEvent);
};
xhr.onerror = (errorEvent) => {
saveResponse(loadToMemory);
var statusCode = xhr.status;
Fetch.dh(fetchPtr + 24, 0);
Fetch.dh(fetchPtr + 32, xhr.response ? xhr.response.byteLength : 0);
HEAPU16[(fetchPtr + 40) >> 1] = xhr.readyState;
HEAPU16[(fetchPtr + 42) >> 1] = statusCode;
onError && onError(fetchPtr, xhr, errorEvent);
};
xhr.ontimeout = (timeoutEvent) => {
onError && onError(fetchPtr, xhr, timeoutEvent);
};
xhr.onprogress = (progressEvent) => {
var byteLength = loadToMemory && streamData && xhr.response ? xhr.response.byteLength : 0,
chunkPtr = 0;
loadToMemory && streamData && ((chunkPtr = _malloc(byteLength)), HEAPU8.set(new Uint8Array(xhr.response), chunkPtr));
HEAPU32[(fetchPtr + 12) >> 2] = chunkPtr;
Fetch.dh(fetchPtr + 16, byteLength);
Fetch.dh(fetchPtr + 24, progressEvent.loaded - byteLength);
Fetch.dh(fetchPtr + 32, progressEvent.total);
HEAPU16[(fetchPtr + 40) >> 1] = xhr.readyState;
3 <= xhr.readyState && 0 === xhr.status && 0 < progressEvent.loaded && (xhr.status = 200);
HEAPU16[(fetchPtr + 42) >> 1] = xhr.status;
xhr.statusText && stringToUTF8(xhr.statusText, fetchPtr + 44, 64);
onProgress && onProgress(fetchPtr, xhr, progressEvent);
chunkPtr && _free(chunkPtr);
};
xhr.onreadystatechange = (stateEvent) => {
HEAPU16[(fetchPtr + 40) >> 1] = xhr.readyState;
2 <= xhr.readyState && (HEAPU16[(fetchPtr + 42) >> 1] = xhr.status);
onReadyStateChange && onReadyStateChange(fetchPtr, xhr, stateEvent);
};
try {
xhr.send(urlPtrHeadersOrBody);
} catch (sendError) {
onError && onError(fetchPtr, xhr, sendError);
}
} else onError(fetchPtr, 0, "no url specified!");
}
function cacheFetchResult(database, fetchPtr, data, onSuccess, onError) {
if (database) {
var cacheKeyPtr = HEAPU32[(fetchPtr + 112 + 64) >> 2];
cacheKeyPtr || (cacheKeyPtr = HEAPU32[(fetchPtr + 8) >> 2]);
var cacheKey = UTF8ToString(cacheKeyPtr);
try {
var putRequest = database.transaction(["FILES"], "readwrite").objectStore("FILES").put(data, cacheKey);
putRequest.onsuccess = () => {
HEAPU16[(fetchPtr + 40) >> 1] = 4;
HEAPU16[(fetchPtr + 42) >> 1] = 200;
stringToUTF8("OK", fetchPtr + 44, 64);
onSuccess(fetchPtr, 0, cacheKey);
};
putRequest.onerror = (errorEvent) => {
HEAPU16[(fetchPtr + 40) >> 1] = 4;
HEAPU16[(fetchPtr + 42) >> 1] = 413;
stringToUTF8("Payload Too Large", fetchPtr + 44, 64);
onError(fetchPtr, 0, errorEvent);
};
} catch (cacheError) {
onError(fetchPtr, 0, cacheError);
}
} else onError(fetchPtr, 0, "IndexedDB not available!");
}
function loadCachedFetch(database, fetchPtr, onSuccess, onError) {
if (database) {
var cacheKey = HEAPU32[(fetchPtr + 112 + 64) >> 2];
cacheKey || (cacheKey = HEAPU32[(fetchPtr + 8) >> 2]);
cacheKey = UTF8ToString(cacheKey);
try {
var getRequest = database.transaction(["FILES"], "readonly").objectStore("FILES").get(cacheKey);
getRequest.onsuccess = (eventOrData) => {
if (eventOrData.target.result) {
eventOrData = eventOrData.target.result;
var byteLength = eventOrData.byteLength || eventOrData.length,
dataPtr = _malloc(byteLength);
HEAPU8.set(new Uint8Array(eventOrData), dataPtr);
HEAPU32[(fetchPtr + 12) >> 2] = dataPtr;
Fetch.dh(fetchPtr + 16, byteLength);
Fetch.dh(fetchPtr + 24, 0);
Fetch.dh(fetchPtr + 32, byteLength);
HEAPU16[(fetchPtr + 40) >> 1] = 4;
HEAPU16[(fetchPtr + 42) >> 1] = 200;
stringToUTF8("OK", fetchPtr + 44, 64);
onSuccess(fetchPtr, 0, eventOrData);
} else
((HEAPU16[(fetchPtr + 40) >> 1] = 4),
(HEAPU16[(fetchPtr + 42) >> 1] = 404),
stringToUTF8("Not Found", fetchPtr + 44, 64),
onError(fetchPtr, 0, "no data"));
};
getRequest.onerror = (errorEvent) => {
HEAPU16[(fetchPtr + 40) >> 1] = 4;
HEAPU16[(fetchPtr + 42) >> 1] = 404;
stringToUTF8("Not Found", fetchPtr + 44, 64);
onError(fetchPtr, 0, errorEvent);
};
} catch (cacheError) {
onError(fetchPtr, 0, cacheError);
}
} else onError(fetchPtr, 0, "IndexedDB not available!");
}
function deleteCachedFetch(database, fetchPtr, onSuccess, onError) {
if (database) {
var cacheKey = HEAPU32[(fetchPtr + 112 + 64) >> 2];
cacheKey || (cacheKey = HEAPU32[(fetchPtr + 8) >> 2]);
cacheKey = UTF8ToString(cacheKey);
try {
var deleteRequest = database.transaction(["FILES"], "readwrite").objectStore("FILES").delete(cacheKey);
deleteRequest.onsuccess = (eventOrResult) => {
eventOrResult = eventOrResult.target.result;
HEAPU32[(fetchPtr + 12) >> 2] = 0;
Fetch.dh(fetchPtr + 16, 0);
Fetch.dh(fetchPtr + 24, 0);
Fetch.dh(fetchPtr + 32, 0);
HEAPU16[(fetchPtr + 40) >> 1] = 4;
HEAPU16[(fetchPtr + 42) >> 1] = 200;
stringToUTF8("OK", fetchPtr + 44, 64);
onSuccess(fetchPtr, 0, eventOrResult);
};
deleteRequest.onerror = (errorEvent) => {
HEAPU16[(fetchPtr + 40) >> 1] = 4;
HEAPU16[(fetchPtr + 42) >> 1] = 404;
stringToUTF8("Not Found", fetchPtr + 44, 64);
onError(fetchPtr, 0, errorEvent);
};
} catch (cacheError) {
onError(fetchPtr, 0, cacheError);
}
} else onError(fetchPtr, 0, "IndexedDB not available!");
}
function getEnvStrings() {
if (!getEnvStrings.Wk) {
var environment = {
USER: "web_user",
LOGNAME: "web_user",
PATH: "/",
PWD: "/",
HOME: "/home/web_user",
LANG:
(
("object" == typeof navigator && navigator.languages && navigator.languages[0]) ||
"C"
).replace("-", "_") + ".UTF-8",
_: thisProgram || "./this.program"
},
key;
for (key in ENV) ENV[key] === undefinedSentinel ? delete environment[key] : (environment[key] = ENV[key]);
var entries = [];
for (key in environment) entries.push(key + "=" + environment[key]);
getEnvStrings.Wk = entries;
}
return getEnvStrings.Wk;
}
function randomGet(ptr, byteLength) {
randomGet.Rk || (randomGet.Rk = initRandomByte());
for (var byteIndex = 0; byteIndex < byteLength; byteIndex++) HEAP8[(ptr + byteIndex) >> 0] = randomGet.Rk();
return 0;
}
function isLeapYear(year) {
return 0 === year % 4 && (0 !== year % 100 || 0 === year % 400);
}
function strftime(destination, maxSize, formatPtr, timePtr) {
function padLeft(value, width, fill) {
for (value = "number" == typeof value ? value.toString() : value || ""; value.length < width;) value = fill[0] + value;
return value;
}
function zeroPad(value, width) {
return padLeft(value, width, "0");
}
function compareDates(leftDate, rightDate) {
function sign(difference) {
return 0 > difference ? -1 : 0 < difference ? 1 : 0;
}
var comparison;
0 === (comparison = sign(leftDate.getFullYear() - rightDate.getFullYear())) &&
0 === (comparison = sign(leftDate.getMonth() - rightDate.getMonth())) &&
(comparison = sign(leftDate.getDate() - rightDate.getDate()));
return comparison;
}
function isoWeekOneMonday(januaryFourth) {
switch (januaryFourth.getDay()) {
case 0:
return new Date(januaryFourth.getFullYear() - 1, 11, 29);
case 1:
return januaryFourth;
case 2:
return new Date(januaryFourth.getFullYear(), 0, 3);
case 3:
return new Date(januaryFourth.getFullYear(), 0, 2);
case 4:
return new Date(januaryFourth.getFullYear(), 0, 1);
case 5:
return new Date(januaryFourth.getFullYear() - 1, 11, 31);
case 6:
return new Date(januaryFourth.getFullYear() - 1, 11, 30);
}
}
function isoWeekYear(fieldsOrDate) {
var dayCountOrWeekStart = fieldsOrDate.Uh;
for (fieldsOrDate = new Date(new Date(fieldsOrDate.Vh + 1900, 0, 1).getTime()); 0 < dayCountOrWeekStart;) {
var leapOrMonthDays = isLeapYear(fieldsOrDate.getFullYear()),
monthOrNextWeekStart = fieldsOrDate.getMonth();
leapOrMonthDays = (leapOrMonthDays ? leapYearDays : regularYearDays)[monthOrNextWeekStart];
if (dayCountOrWeekStart > leapOrMonthDays - fieldsOrDate.getDate())
((dayCountOrWeekStart -= leapOrMonthDays - fieldsOrDate.getDate() + 1),
fieldsOrDate.setDate(1),
11 > monthOrNextWeekStart ? fieldsOrDate.setMonth(monthOrNextWeekStart + 1) : (fieldsOrDate.setMonth(0), fieldsOrDate.setFullYear(fieldsOrDate.getFullYear() + 1)));
else {
fieldsOrDate.setDate(fieldsOrDate.getDate() + dayCountOrWeekStart);
break;
}
}
monthOrNextWeekStart = new Date(fieldsOrDate.getFullYear() + 1, 0, 4);
dayCountOrWeekStart = isoWeekOneMonday(new Date(fieldsOrDate.getFullYear(), 0, 4));
monthOrNextWeekStart = isoWeekOneMonday(monthOrNextWeekStart);
return 0 >= compareDates(dayCountOrWeekStart, fieldsOrDate) ? (0 >= compareDates(monthOrNextWeekStart, fieldsOrDate) ? fieldsOrDate.getFullYear() + 1 : fieldsOrDate.getFullYear()) : fieldsOrDate.getFullYear() - 1;
}
var zonePtrOrFormats = HEAP32[(timePtr + 40) >> 2];
timePtr = {
Dm: HEAP32[timePtr >> 2],
Cm: HEAP32[(timePtr + 4) >> 2],
ij: HEAP32[(timePtr + 8) >> 2],
Zj: HEAP32[(timePtr + 12) >> 2],
jj: HEAP32[(timePtr + 16) >> 2],
Vh: HEAP32[(timePtr + 20) >> 2],
xh: HEAP32[(timePtr + 24) >> 2],
Uh: HEAP32[(timePtr + 28) >> 2],
Fn: HEAP32[(timePtr + 32) >> 2],
Bm: HEAP32[(timePtr + 36) >> 2],
Em: zonePtrOrFormats ? UTF8ToString(zonePtrOrFormats) : ""
};
formatPtr = UTF8ToString(formatPtr);
zonePtrOrFormats = {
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
for (var tokenOrBytes in zonePtrOrFormats) formatPtr = formatPtr.replace(new RegExp(tokenOrBytes, "g"), zonePtrOrFormats[tokenOrBytes]);
var weekdayNames = "Sunday Monday Tuesday Wednesday Thursday Friday Saturday".split(" "),
monthNames = "January February March April May June July August September October November December".split(
" "
);
zonePtrOrFormats = {
"%a": function (fields) {
return weekdayNames[fields.xh].substring(0, 3);
},
"%A": function (fields) {
return weekdayNames[fields.xh];
},
"%b": function (fields) {
return monthNames[fields.jj].substring(0, 3);
},
"%B": function (fields) {
return monthNames[fields.jj];
},
"%C": function (fields) {
return zeroPad(((fields.Vh + 1900) / 100) | 0, 2);
},
"%d": function (fields) {
return zeroPad(fields.Zj, 2);
},
"%e": function (fields) {
return padLeft(fields.Zj, 2, " ");
},
"%g": function (fields) {
return isoWeekYear(fields).toString().substring(2);
},
"%G": function (fields) {
return isoWeekYear(fields);
},
"%H": function (fields) {
return zeroPad(fields.ij, 2);
},
"%I": function (fieldsOrHour) {
fieldsOrHour = fieldsOrHour.ij;
0 == fieldsOrHour ? (fieldsOrHour = 12) : 12 < fieldsOrHour && (fieldsOrHour -= 12);
return zeroPad(fieldsOrHour, 2);
},
"%j": function (fields) {
for (
var dayOfMonth = fields.Zj, monthDays = isLeapYear(fields.Vh + 1900) ? leapYearDays : regularYearDays, dayOffset = 0, monthIndex = 0;
monthIndex <= fields.jj - 1;
dayOffset += monthDays[monthIndex++]
);
return zeroPad(dayOfMonth + dayOffset, 3);
},
"%m": function (fields) {
return zeroPad(fields.jj + 1, 2);
},
"%M": function (fields) {
return zeroPad(fields.Cm, 2);
},
"%n": function () {
return "\n";
},
"%p": function (fields) {
return 0 <= fields.ij && 12 > fields.ij ? "AM" : "PM";
},
"%S": function (fields) {
return zeroPad(fields.Dm, 2);
},
"%t": function () {
return "\t";
},
"%u": function (fields) {
return fields.xh || 7;
},
"%U": function (fields) {
return zeroPad(Math.floor((fields.Uh + 7 - fields.xh) / 7), 2);
},
"%V": function (fields) {
var week = Math.floor((fields.Uh + 7 - ((fields.xh + 6) % 7)) / 7);
2 >= (fields.xh + 371 - fields.Uh - 2) % 7 && week++;
if (week)
53 == week && ((boundaryWeekday = (fields.xh + 371 - fields.Uh) % 7), 4 == boundaryWeekday || (3 == boundaryWeekday && isLeapYear(fields.Vh)) || (week = 1));
else {
week = 52;
var boundaryWeekday = (fields.xh + 7 - fields.Uh - 1) % 7;
(4 == boundaryWeekday || (5 == boundaryWeekday && isLeapYear((fields.Vh % 400) - 1))) && week++;
}
return zeroPad(week, 2);
},
"%w": function (fields) {
return fields.xh;
},
"%W": function (fields) {
return zeroPad(Math.floor((fields.Uh + 7 - ((fields.xh + 6) % 7)) / 7), 2);
},
"%y": function (fields) {
return (fields.Vh + 1900).toString().substring(2);
},
"%Y": function (fields) {
return fields.Vh + 1900;
},
"%z": function (fieldsOrOffset) {
fieldsOrOffset = fieldsOrOffset.Bm;
var nonnegative = 0 <= fieldsOrOffset;
fieldsOrOffset = Math.abs(fieldsOrOffset) / 60;
return (nonnegative ? "+" : "-") + String("0000" + ((fieldsOrOffset / 60) * 100 + (fieldsOrOffset % 60))).slice(-4);
},
"%Z": function (fields) {
return fields.Em;
},
"%%": function () {
return "%";
}
};
formatPtr = formatPtr.replace(/%%/g, "\x00\x00");
for (tokenOrBytes in zonePtrOrFormats)
formatPtr.includes(tokenOrBytes) && (formatPtr = formatPtr.replace(new RegExp(tokenOrBytes, "g"), zonePtrOrFormats[tokenOrBytes](timePtr)));
formatPtr = formatPtr.replace(/\0\0/g, "%");
tokenOrBytes = intArrayFromString(formatPtr, !1);
if (tokenOrBytes.length > maxSize) return 0;
HEAP8.set(tokenOrBytes, destination);
return tokenOrBytes.length - 1;
}
function callMain(args) {
var mainFunction = k._main;
args = args || [];
args.unshift(thisProgram);
var argc = args.length,
argv = stackAlloc(4 * (argc + 1)),
argvIndex = argv >> 2;
args.forEach((arg) => {
var pointerHeap = HEAP32,
slot = argvIndex++,
byteLength = lengthBytesUTF8(arg) + 1,
argPtr = stackAlloc(byteLength);
stringToUTF8Array(arg, HEAP8, argPtr, byteLength);
pointerHeap[slot] = argPtr;
});
HEAP32[argvIndex] = 0;
try {
var result = mainFunction(argc, argv);
exitRuntime(result, !0);
return result;
} catch (mainError) {
return handleException(mainError);
}
}
function run(args) {
function doRun() {
if (!calledRun && ((calledRun = !0), (k.calledRun = !0), !aborted)) {
k.noFSInit || FS.Ah.Ej || FS.Ah();
FS.Ek = !1;
TTY.Ah();
callRuntimeCallbacks(initCallbacks);
callRuntimeCallbacks(preMainCallbacks);
if (k.onRuntimeInitialized) k.onRuntimeInitialized();
shouldRunNow && callMain(args);
if (k.postRun)
for ("function" == typeof k.postRun && (k.postRun = [k.postRun]); k.postRun.length;)
postRunCallbacks.unshift(k.postRun.shift());
callRuntimeCallbacks(postRunCallbacks);
}
}
args = args || programArgs;
if (!(0 < runDependencies)) {
if (k.preRun)
for ("function" == typeof k.preRun && (k.preRun = [k.preRun]); k.preRun.length;)
preRunCallbacks.unshift(k.preRun.shift());
callRuntimeCallbacks(preRunCallbacks);
0 < runDependencies ||
(k.setStatus
? (k.setStatus("Running..."),
setTimeout(function () {
setTimeout(function () {
k.setStatus("");
}, 1);
doRun();
}, 1))
: doRun());
}
}
var sockets = [],
textInputs = [],
freeTextInputIds = [],
timeoutHandles = [],
freeTimeoutIds = [],
canvasTextDecoder = new TextDecoder("utf8"),
decodedCanvasBytes = 0,
functionToString = function () {}.toString;
"undefined" != typeof window &&
(document.addEventListener(
"paste",
function (domEvent) {
var handlePaste = !0;
domEvent.target && "textInput" == domEvent.target.className && (handlePaste = !1);
if (handlePaste) {
domEvent.preventDefault();
try {
var clipboardPtr = allocateStringIfValid(domEvent.clipboardData.getData("text/plain"));
} catch (clipboardError) {
return;
}
_cp6_on_paste(clipboardPtr);
_free(clipboardPtr);
}
},
{ capture: !0 }
),
(window.onbeforeunload = function () {
if (_cp6_browser_quit_confirmation()) return "Are you sure you want to leave?";
}),
window.addEventListener("blur", function () {
_cp6_window_blur();
}),
document.addEventListener("visibilitychange", function () {
("hidden" === document.visibilityState || document.hidden) && _cp6_window_blur();
}),
window.addEventListener(
"mousedown",
function (domEvent) {
domEvent.preventDefault = function () {};
},
{ capture: !0 }
),
window.addEventListener(
"dragstart",
function (domEvent) {
domEvent.preventDefault();
},
{ capture: !0 }
),
window.addEventListener(
"selectstart",
function (domEvent) {
var intercept = !0;
domEvent.target && "textInput" == domEvent.target.className && (intercept = !1);
intercept || (domEvent.preventDefault = function () {});
domEvent.preventDefault();
},
{ capture: !0 }
),
window.addEventListener(
"keydown",
function (domEvent) {
var preventDefault = !0,
keyCode = domEvent.keyCode;
domEvent.target && "textInput" == domEvent.target.className && (preventDefault = !1);
if (122 == keyCode || 123 == keyCode) preventDefault = !1;
(domEvent.ctrlKey || domEvent.metaKey) && 88 == keyCode && (preventDefault = !1);
(domEvent.ctrlKey || domEvent.metaKey) && 67 == keyCode && (preventDefault = !1);
(domEvent.ctrlKey || domEvent.metaKey) && 86 == keyCode && (preventDefault = !1);
9 == keyCode && domEvent.preventDefault();
preventDefault ? domEvent.preventDefault() : (domEvent.preventDefault = function () {});
},
{ capture: !0 }
),
window.addEventListener(
"keypress",
function (domEvent) {
var intercept = !0;
domEvent.target && "textInput" == domEvent.target.className && (intercept = !1);
intercept || (domEvent.preventDefault = function () {});
},
{ capture: !0 }
),
document.addEventListener(
"copy",
function (domEvent) {
var handleOrPtr = !0;
domEvent.target && "textInput" == domEvent.target.className && (handleOrPtr = !1);
handleOrPtr &&
(domEvent.preventDefault(), (handleOrPtr = _cp6_on_copy())) &&
(domEvent.clipboardData.setData("text/plain", UTF8ToString(handleOrPtr)), _free(handleOrPtr));
},
{ capture: !0 }
),
document.addEventListener(
"cut",
function (domEvent) {
var handleOrPtr = !0;
domEvent.target && "textInput" == domEvent.target.className && (handleOrPtr = !1);
handleOrPtr &&
(domEvent.preventDefault(), (handleOrPtr = _cp6_on_cut())) &&
(domEvent.clipboardData.setData("text/plain", UTF8ToString(handleOrPtr)), _free(handleOrPtr));
},
{ capture: !0 }
),
window.addEventListener("wheel", function (domEvent) {
var scaleDelta = !1;
domEvent.wheelDeltaY
? domEvent.wheelDeltaY === -3 * domEvent.deltaY && (scaleDelta = !0)
: 0 === domEvent.deltaMode && (scaleDelta = !0);
var delta = domEvent.deltaY / 175;
scaleDelta && (delta *= 3);
0 != domEvent.deltaMode &&
(1 == domEvent.deltaMode ? (delta /= 18) : 2 == domEvent.deltaMode && (delta /= 1e3));
_cp6_mouse_wheel(delta);
}),
(window.cp6 = window.cp6 || {}),
(window.cp6.disconnect = function () {
_cp6_force_disconnect();
}),
(window.cp6.forceServerID = function (serverIdOrPtr) {
(serverIdOrPtr = allocateStringIfValid(serverIdOrPtr)) && _cp6_force_server_id(serverIdOrPtr);
_free(serverIdOrPtr);
}),
(window.cp6.simulateContextLoss = function () {
_cp6_simulate_context_loss();
}));
k = k || {};
var canvasContexts = [],
paths = [],
gradients = [],
images = [],
emptyDash = [],
dashPair = [0, 0];
const cornerRadii = [0, 0, 0, 0];
var textMeasureContext =
"undefined" != typeof OffscreenCanvas
? new OffscreenCanvas(1, 1).getContext("2d")
: document.createElement("canvas").getContext("2d");
textMeasureContext.canvas.width = 1;
textMeasureContext.canvas.height = 1;
var rtcCompanions = {},
rtcHandles = {};
"undefined" != typeof window &&
window.addEventListener("beforeunload", function () {
for (var key in rtcHandles) {
var handle = key;
if (rtcCompanions[handle]) {
try {
rtcCompanions[handle].close();
} catch (companionError) {
console.error(companionError);
}
delete rtcCompanions[handle];
}
if (rtcHandles[handle]) {
try {
rtcHandles[handle].close();
} catch (closeError) {
console.error(closeError);
}
delete rtcHandles[handle];
}
_webRTCProxyClosed(handle, 0);
}
});
var moduleOverrides = Object.assign({}, k),
programArgs = [],
thisProgram = "./this.program",
quit = (status, exception) => {
throw exception;
},
scriptDirectory = "",
readBinary;
"undefined" != typeof document &&
document.currentScript &&
(scriptDirectory = document.currentScript.src);
scriptDirectory =
0 !== scriptDirectory.indexOf("blob:")
? scriptDirectory.substr(0, scriptDirectory.replace(/[?#].*/, "").lastIndexOf("/") + 1)
: "";
var readText = (url) => {
var request = new XMLHttpRequest();
request.open("GET", url, !1);
request.send(null);
return request.responseText;
};
var readAsync = (url, onload, onerror) => {
var request = new XMLHttpRequest();
request.open("GET", url, !0);
request.responseType = "arraybuffer";
request.onload = () => {
200 == request.status || (0 == request.status && request.response) ? onload(request.response) : onerror();
};
request.onerror = onerror;
request.send(null);
};
var setWindowTitle = (title) => (document.title = title);
var print = k.print || console.log.bind(console),
printErr = k.printErr || console.warn.bind(console);
Object.assign(k, moduleOverrides);
moduleOverrides = null;
k.arguments && (programArgs = k.arguments);
k.thisProgram && (thisProgram = k.thisProgram);
k.quit && (quit = k.quit);
var wasmBinary;
k.wasmBinary && (wasmBinary = k.wasmBinary);
var noExitRuntime = k.noExitRuntime || !0;
"object" != typeof WebAssembly && abortRuntime("no native wasm support detected");
var wasmMemory,
aborted = !1,
exitStatus,
utf8Decoder = "undefined" != typeof TextDecoder ? new TextDecoder("utf8") : undefinedSentinel,
memoryBuffer,
HEAP8,
HEAPU8,
HEAP16,
HEAPU16,
HEAP32,
HEAPU32,
HEAPF32,
HEAPF64,
wasmTable,
preRunCallbacks = [],
initCallbacks = [],
preMainCallbacks = [],
exitCallbacks = [],
postRunCallbacks = [],
runDependencies = 0,
runDependencyWatcher = null,
dependenciesFulfilled = null;
var wasmBinaryFile = "client.wasm";
isDataURI(wasmBinaryFile) || (wasmBinaryFile = locateFile(wasmBinaryFile));
var i64Scratch,
i64Pair,
asmConsts = {
4612512: (urlOrSlot) => {
urlOrSlot = window.__worldLocal.socket(UTF8ToString(urlOrSlot));
var socket = new WebSocket(urlOrSlot);
new URL(urlOrSlot).hostname != new URL(socket.url).hostname &&
((document.getElementById("loading").style.display = "none"),
(document.getElementById("unsupported").style.display = "none"),
(document.getElementById("errorDialog").style.display = "block"),
(document.getElementById("canvas").style.display = "none"));
socket.binaryType = "arraybuffer";
socket.zh = [];
socket.onopen = function () {
socket.zh.push([2, 0, 0]);
_cp6_check_ws();
};
socket.onerror = function () {
socket.zh.push([3, 0, 0]);
_cp6_check_ws();
};
socket.onclose = function () {
socket.zh.push([4, 0, 0]);
_cp6_check_ws();
};
socket.onmessage = function (eventOrBytes) {
eventOrBytes = new Uint8Array(eventOrBytes.data);
var dataPtr = _malloc(eventOrBytes.length);
HEAP8.set(eventOrBytes, dataPtr);
socket.zh.push([1, dataPtr, eventOrBytes.length]);
_cp6_check_ws();
};
for (urlOrSlot = 0; urlOrSlot < sockets.length; ++urlOrSlot)
if (null == sockets[urlOrSlot]) return ((sockets[urlOrSlot] = socket), urlOrSlot);
sockets.push(socket);
return sockets.length - 1;
},
4613265: (slot) => {
var socket = sockets[slot];
socket.onopen = socket.onclose = socket.onmessage = socket.onerror = function () {};
for (var index = 0; index < socket.zh.length; ++index) _free(socket.zh[index][1]);
socket.zh = null;
try {
socket.close();
} catch (closeError) {}
sockets[slot] = null;
},
4613491: (slot) => 1 == sockets[slot].readyState,
4613535: (slotOrSocket, dataPtr, byteLength) => {
slotOrSocket = sockets[slotOrSocket];
if (1 != slotOrSocket.readyState) return 0;
try {
slotOrSocket.send(HEAP8.subarray(dataPtr, dataPtr + byteLength));
} catch (sendError) {
return 0;
}
return 1;
},
4613672: (slotOrEvent, dataOut, lengthOut) => {
slotOrEvent = sockets[slotOrEvent];
if (0 == slotOrEvent.zh.length) return 0;
slotOrEvent = slotOrEvent.zh.shift();
HEAPU32[dataOut >> 2] = slotOrEvent[1];
HEAP32[lengthOut >> 2] = slotOrEvent[2];
return slotOrEvent[0];
},
4613824: (hashPtr) => {
var webHash = UTF8ToString(hashPtr);
setTimeout(function () {
window.onbeforeunload = null;
var destination = new URL(window.location);
destination.hash = "";
destination.searchParams.set("cp6_web_hash", webHash);
window.location = destination;
}, 500);
},
4614049: () => {
setTimeout(reloadPage, 500);
},
4614082: () => new Date("August 1, 2000 00:00:00").getTimezoneOffset(),
4614152: (textPtr) => allocateUTF8(encodeURIComponent(UTF8ToString(textPtr))),
4614215: () => "undefined" != typeof performance && performance.now,
4614279: () => performance.now(),
4614309: () => Date.now(),
4614332: (sizeOrMetrics, ascentOut, descentOut) => {
sizeOrMetrics = measureGameText("0aA-_", sizeOrMetrics);
HEAPF32[ascentOut >> 2] = -sizeOrMetrics.fontBoundingBoxAscent;
HEAPF32[descentOut >> 2] = sizeOrMetrics.fontBoundingBoxDescent;
},
4614462: (fontSize, textPtr, byteLength) =>
measureGameText(decodeCanvasUtf8(textPtr, byteLength), fontSize).width,
4614526: (contextId) => allocateStringIfValid(canvasContexts[contextId].canvas.toDataURL()),
4614591: () => !1,
4614619: () => /^((?!chrome|android|firefox|edge).)*safari/i.test(window.navigator.userAgent),
4614710: () => !1,
4614936: () => !1,
4615066: () => {
try {
window.screen.orientation.lock("landscape").catch(function () {});
} catch (orientationLockError) {}
},
4615153: () => {
function logConsoleWarning() {
console.log(
"%cDO NOT PASTE ANYTHING IN HERE. IF YOU DIDN'T WRITE THE CODE, YOU DON'T KNOW WHAT IT DOES. IT MIGHT CAUSE YOUR ACCOUNT TO GET BANNED. YOU HAVE BEEN WARNED. DO NOT TRUST OTHERS.",
"background: #f00; color: #fff; border-radius: 2px; padding: 2px;"
);
}
setInterval(logConsoleWarning, 5e3);
logConsoleWarning();
},
4615462: (urlPtr) => {
try {
window.location = UTF8ToString(urlPtr);
} catch (navigationError) {
console.error(navigationError);
}
},
4615539: (urlPtr) => {
try {
window.open(UTF8ToString(urlPtr), "_blank").focus();
} catch (newTabError) {
console.error(newTabError);
}
},
4615629: () => allocateStringIfValid(window.location.hash.slice(1)),
4615688: () => {
var mainCanvas = document.getElementById("canvas"),
overlayCanvas = document.createElement("canvas");
overlayCanvas.id = "canvasOverlay";
mainCanvas.parentNode.insertBefore(overlayCanvas, mainCanvas.nextSibling);
},
4615897: () => document.documentElement.clientWidth || window.innerWidth,
4615967: () => document.documentElement.clientHeight || window.innerHeight,
4616039: () => {
var mainCanvas = document.getElementById("canvas"),
overlayCanvas = document.getElementById("canvasOverlay");
overlayCanvas.width != mainCanvas.width && (overlayCanvas.width = mainCanvas.width);
overlayCanvas.height != mainCanvas.height && (overlayCanvas.height = mainCanvas.height);
},
4616309: (contextId, widthOut, heightOut) => {
HEAP32[widthOut >> 2] = canvasContexts[contextId].canvas.width;
HEAP32[heightOut >> 2] = canvasContexts[contextId].canvas.height;
},
4616412: (enabled) => {
document.getElementById("canvas").dataset.fakeLandscape = enabled ? "true" : "false";
document.getElementById("textInputContainer").dataset.fakeLandscape = enabled ? "true" : "false";
},
4616628: () => "https:" == location.protocol,
4616670: () => false,
4616735: (registrationContext, rpIdPtr, rpIdLength, rpNamePtr, rpNameLength, userIdPtr, userIdLength, userNamePtr, userNameLength, challengePtr, challengeLength, displayNamePtr, displayNameLength) => {
function copyRegistrationBytes(registrationBytes) {
registrationBytes = new Uint8Array(registrationBytes);
var allocatedPtr = _malloc(registrationBytes.length || 1);
HEAP8.set(registrationBytes, allocatedPtr);
return [allocatedPtr, registrationBytes.length];
}
function reportRegistrationFailure() {
_cp6_auth_create_done(registrationContext, 0, 0, 0, 0, 0, 0, 0, 0);
}
var registrationSignal = undefinedSentinel;
try {
var previousAuthController = k.cp6AuthAbortController;
previousAuthController && previousAuthController.abort();
registrationSignal = (k.cp6AuthAbortController = new AbortController()).signal;
} catch (registrationAbortError) {}
try {
navigator.credentials
.create({
signal: registrationSignal,
publicKey: {
authenticatorSelection: {
userVerification: "discouraged",
residentKey: "required",
requireResidentKey: !0
},
attestation: "none",
challenge: HEAPU8.slice(challengePtr, challengePtr + challengeLength),
pubKeyCredParams: [
{ alg: -7, type: "public-key" },
{ alg: -257, type: "public-key" }
],
rp: { id: UTF8ToString(rpIdPtr, rpIdLength), name: UTF8ToString(rpNamePtr, rpNameLength) },
user: {
id: HEAPU8.slice(userIdPtr, userIdPtr + userIdLength),
name: UTF8ToString(userNamePtr, userNameLength),
displayName: UTF8ToString(displayNamePtr, displayNameLength)
}
}
})
.then(
function (credentialOrIndex) {
var keyAlgorithm = 0,
registrationBuffers = null;
try {
var attestationResponse = credentialOrIndex.response,
encodedPublicKey = attestationResponse.getPublicKey();
keyAlgorithm = attestationResponse.getPublicKeyAlgorithm();
encodedPublicKey && (registrationBuffers = [copyRegistrationBytes(credentialOrIndex.rawId), copyRegistrationBytes(encodedPublicKey), copyRegistrationBytes(attestationResponse.clientDataJSON)]);
} catch (registrationReadError) {
(console.warn("[cp6::auth] Couldn't read the credential", registrationReadError), (registrationBuffers = null));
}
if (!registrationBuffers) return reportRegistrationFailure();
_cp6_auth_create_done(registrationContext, 1, registrationBuffers[0][0], registrationBuffers[0][1], registrationBuffers[1][0], registrationBuffers[1][1], keyAlgorithm, registrationBuffers[2][0], registrationBuffers[2][1]);
for (credentialOrIndex = 0; credentialOrIndex < registrationBuffers.length; ++credentialOrIndex) _free(registrationBuffers[credentialOrIndex][0]);
},
function (registrationRejection) {
console.warn("[cp6::auth] Credential request was rejected", registrationRejection);
reportRegistrationFailure();
}
);
} catch (registrationRequestError) {
(console.warn("[cp6::auth] Credential request failed", registrationRequestError), reportRegistrationFailure());
}
},
4618435: (assertionContext, rpIdPtr, rpIdLength, challengePtr, challengeLength) => {
function copyAssertionBytes(assertionBytes) {
assertionBytes = new Uint8Array(assertionBytes || 0);
var allocatedPtr = _malloc(assertionBytes.length || 1);
HEAP8.set(assertionBytes, allocatedPtr);
return [allocatedPtr, assertionBytes.length];
}
function reportAssertionFailure() {
_cp6_auth_get_done(assertionContext, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
var assertionSignal = undefinedSentinel;
try {
var previousAuthController = k.cp6AuthAbortController;
previousAuthController && previousAuthController.abort();
assertionSignal = (k.cp6AuthAbortController = new AbortController()).signal;
} catch (assertionAbortError) {}
try {
navigator.credentials
.get({
signal: assertionSignal,
mediation: "optional",
publicKey: {
challenge: HEAPU8.slice(challengePtr, challengePtr + challengeLength),
rpId: UTF8ToString(rpIdPtr, rpIdLength),
userVerification: "discouraged"
}
})
.then(
function (credentialOrIndex) {
var assertionBuffers = null;
try {
var assertionResponse = credentialOrIndex.response;
assertionBuffers = [
copyAssertionBytes(assertionResponse.clientDataJSON),
copyAssertionBytes(assertionResponse.authenticatorData),
copyAssertionBytes(assertionResponse.signature),
copyAssertionBytes(assertionResponse.userHandle),
copyAssertionBytes(credentialOrIndex.rawId)
];
} catch (assertionReadError) {
(console.warn("[cp6::auth] Couldn't read the credential", assertionReadError), (assertionBuffers = null));
}
if (!assertionBuffers) return reportAssertionFailure();
_cp6_auth_get_done(
assertionContext,
1,
assertionBuffers[0][0],
assertionBuffers[0][1],
assertionBuffers[1][0],
assertionBuffers[1][1],
assertionBuffers[2][0],
assertionBuffers[2][1],
assertionBuffers[3][0],
assertionBuffers[3][1],
assertionBuffers[4][0],
assertionBuffers[4][1]
);
for (credentialOrIndex = 0; credentialOrIndex < assertionBuffers.length; ++credentialOrIndex) _free(assertionBuffers[credentialOrIndex][0]);
},
function (assertionRejection) {
console.warn("[cp6::auth] Credential request was rejected", assertionRejection);
reportAssertionFailure();
}
);
} catch (assertionRequestError) {
(console.warn("[cp6::auth] Credential request failed", assertionRequestError), reportAssertionFailure());
}
},
4619823: () => {
try {
navigator.credentials &&
navigator.credentials.preventSilentAccess &&
navigator.credentials.preventSilentAccess().catch(function () {});
} catch (silentAccessError) {}
},
4619999: (rpIdPtr, rpIdLength, userIdPtr, userIdLength, userNamePtr, userNameLength, displayNamePtr, displayNameLength) => {
try {
PublicKeyCredential.signalCurrentUserDetails &&
PublicKeyCredential.signalCurrentUserDetails({
rpId: UTF8ToString(rpIdPtr, rpIdLength),
userId: UTF8ToString(userIdPtr, userIdLength),
name: UTF8ToString(userNamePtr, userNameLength),
displayName: UTF8ToString(displayNamePtr, displayNameLength)
}).catch(function () {});
} catch (userDetailsSignalError) {}
},
4620284: (rpIdPtr, rpIdLength, credentialIdPtr, credentialIdLength) => {
try {
PublicKeyCredential.signalUnknownCredential &&
PublicKeyCredential.signalUnknownCredential({
rpId: UTF8ToString(rpIdPtr, rpIdLength),
credentialId: UTF8ToString(credentialIdPtr, credentialIdLength)
}).catch(function () {});
} catch (unknownCredentialSignalError) {}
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
4620695: (inputId) => {
textInputs[inputId].blur();
},
4620727: (inputId) => {
textInputs[inputId].focus();
},
4620760: (textPtr) => {
var input = document.createElement("input");
input.type = "text";
input.className = "textInput";
input.value = UTF8ToString(textPtr);
input.style.position = "fixed";
input.onfocus = function () {
_cp6_text_input_focus(inputId);
};
document.getElementById("textInputContainer").appendChild(input);
if (0 < freeTextInputIds.length) {
var inputId = freeTextInputIds.pop();
textInputs[inputId] = input;
} else ((inputId = textInputs.length), textInputs.push(input));
return inputId;
},
4621192: (
inputOrId,
left,
top,
width,
height,
fontSize,
rgb,
shouldFocus,
padding,
maxLength,
verticalOrScale,
centered,
enabled
) => {
inputOrId = textInputs[inputOrId];
verticalOrScale =
document.getElementById("canvas").width /
(verticalOrScale ? window.innerHeight : window.innerWidth);
inputOrId.maxLength = 0 > maxLength ? null : maxLength;
inputOrId.disabled = !enabled;
inputOrId.style.left = left / verticalOrScale + "px";
inputOrId.style.top = top / verticalOrScale + "px";
inputOrId.style.width = (width - 2 * padding) / verticalOrScale + "px";
inputOrId.style.height = height / verticalOrScale + "px";
inputOrId.style.fontSize = ((2048 * fontSize) | 0) / 2048 / verticalOrScale + "px";
inputOrId.style.color =
"rgb(" + (rgb >> 16) + ", " + ((rgb >> 8) & 255) + ", " + (rgb & 255) + ")";
inputOrId.style.paddingLeft = padding / verticalOrScale + "px";
inputOrId.style.paddingRight = padding / verticalOrScale + "px";
inputOrId.style.textAlign = centered ? "center" : "start";
shouldFocus
? document.activeElement != inputOrId && inputOrId.focus()
: document.activeElement == inputOrId && inputOrId.blur();
},
4621882: (inputId) => {
document.getElementById("textInputContainer").removeChild(textInputs[inputId]);
textInputs[inputId] = null;
freeTextInputIds.push(inputId);
},
4622025: (inputId, textPtr) => {
textInputs[inputId].value = UTF8ToString(textPtr);
},
4622086: (inputOrId, anchorOut, focusOut) => {
inputOrId = textInputs[inputOrId];
"backward" == inputOrId.selectionDirection
? ((HEAPU32[anchorOut >> 2] = inputOrId.selectionEnd),
(HEAPU32[focusOut >> 2] = inputOrId.selectionStart))
: ((HEAPU32[anchorOut >> 2] = inputOrId.selectionStart),
(HEAPU32[focusOut >> 2] = inputOrId.selectionEnd));
},
4622312: (inputOrId, anchor, focus) => {
inputOrId = textInputs[inputOrId];
anchor > focus
? ((inputOrId.selectionStart = focus),
(inputOrId.selectionEnd = anchor),
(inputOrId.selectionDirection = "backward"))
: anchor < focus
? ((inputOrId.selectionStart = anchor),
(inputOrId.selectionEnd = focus),
(inputOrId.selectionDirection = "forward"))
: ((inputOrId.selectionStart = inputOrId.selectionEnd = anchor),
(inputOrId.selectionDirection = "none"));
},
4622629: (inputOrId, priorPtr) => {
inputOrId = textInputs[inputOrId];
return inputOrId.value != UTF8ToString(priorPtr) ? allocateStringIfValid(inputOrId.value) : 0;
},
4622740: (inputOrId) => {
inputOrId = textInputs[inputOrId];
document.activeElement != inputOrId && inputOrId.focus();
},
4622819: (globalNamePtr) => !!(UTF8ToString(globalNamePtr) in window),
4622862: (globalNamePtr, memberNamePtr, propertyNamePtr) => !!window[UTF8ToString(globalNamePtr)][UTF8ToString(memberNamePtr)][UTF8ToString(propertyNamePtr)],
4622937: (globalNamePtr, memberNamePtr, propertyNamePtr) => !!window[UTF8ToString(globalNamePtr)][UTF8ToString(memberNamePtr)][UTF8ToString(propertyNamePtr)],
4623012: (globalNamePtr, memberNamePtr, propertyNamePtr) => !!window[UTF8ToString(globalNamePtr)][UTF8ToString(memberNamePtr)][UTF8ToString(propertyNamePtr)],
4623087: (globalNamePtr, memberNamePtr, propertyNamePtr) => !!window[UTF8ToString(globalNamePtr)][UTF8ToString(memberNamePtr)][UTF8ToString(propertyNamePtr)],
4623162: (globalNamePtr, methodNamePtr, argumentPtr) => !!window[UTF8ToString(globalNamePtr)][UTF8ToString(methodNamePtr)](UTF8ToString(argumentPtr)),
4623237: (globalNamePtr, methodNamePtr, argumentPtr) => 0 < window[UTF8ToString(globalNamePtr)][UTF8ToString(methodNamePtr)](UTF8ToString(argumentPtr)).length,
4623321: (globalNamePtr) => UTF8ToString(globalNamePtr) in window,
4623362: (globalNamePtr) => UTF8ToString(globalNamePtr) in window,
4623403: (globalNamePtr) => UTF8ToString(globalNamePtr) in window,
4623444: (contextIdOrPrototype, propertyPtrOrValue, errorFragmentPtr) => {
contextIdOrPrototype = canvasContexts[contextIdOrPrototype];
if (!contextIdOrPrototype) return !1;
propertyPtrOrValue = contextIdOrPrototype[UTF8ToString(propertyPtrOrValue)];
if (!propertyPtrOrValue) return !1;
contextIdOrPrototype = propertyPtrOrValue.__proto__;
try {
((propertyPtrOrValue.__proto__ = Object.create(propertyPtrOrValue)), propertyPtrOrValue++);
} catch (coercionError) {
return -1 != (coercionError + "").indexOf(UTF8ToString(errorFragmentPtr));
} finally {
try {
propertyPtrOrValue.__proto__ = contextIdOrPrototype;
} catch (prototypeRestoreError) {}
}
return !1;
},
4623756: (globalNamePtrOrFunction, memberNamePtr, propertyNamePtr) => {
globalNamePtrOrFunction = window[UTF8ToString(globalNamePtrOrFunction)][UTF8ToString(memberNamePtr)][UTF8ToString(propertyNamePtr)];
return !("function" == typeof globalNamePtrOrFunction && functionToString.apply(globalNamePtrOrFunction).indexOf(!0));
},
4623848: (eventTypePtr, eventFieldPtr, listenerMethodPtr) => {
window[UTF8ToString(listenerMethodPtr)](UTF8ToString(eventTypePtr), function (browserEvent) {
_le_check(browserEvent[UTF8ToString(eventFieldPtr)]);
});
},
4623944: (eventTypePtr, eventFieldPtr, listenerMethodPtr) => {
window[UTF8ToString(listenerMethodPtr)](UTF8ToString(eventTypePtr), function (browserEvent) {
_le_check(browserEvent[UTF8ToString(eventFieldPtr)]);
});
},
4624040: (patternPtrOrRegex) => {
patternPtrOrRegex = new RegExp(UTF8ToString(patternPtrOrRegex));
for (var globalProperty in window) if (patternPtrOrRegex.test(globalProperty)) return !0;
return !1;
},
4624147: (globalNamePtr, propertyNamePtr) => !!window[UTF8ToString(globalNamePtr)][UTF8ToString(propertyNamePtr)],
4624204: () => "https:" == location.protocol,
4624246: () => RegExp("Chrome/14[23].").test(window.navigator.userAgent),
4624324: (delayOrHandle) => {
delayOrHandle = setTimeout(function () {
timeoutHandles[timerId] = null;
freeTimeoutIds.push(timerId);
_cp6_timeout_fire(timerId);
}, delayOrHandle);
if (0 < freeTimeoutIds.length) {
var timerId = freeTimeoutIds.pop();
timeoutHandles[timerId] = delayOrHandle;
} else ((timerId = timeoutHandles.length), timeoutHandles.push(delayOrHandle));
return timerId;
},
4624603: () =>
!!(
window.googletag &&
"undefined" != typeof window.google_srt &&
window.aiptag &&
window.aiptag.cmd &&
window.aiptag.cmd.player &&
window.aiptag.cmd.player.push &&
window.aiptag.adplayer &&
window.aiptag.adplayer.startPreRoll
),
4624894: (keyPtr, valuePtr) => {
window.localStorage[UTF8ToString(keyPtr)] = UTF8ToString(valuePtr);
},
4624956: (keyPtr) => {
delete window.localStorage[UTF8ToString(keyPtr)];
},
4625006: (keyPtr) => allocateStringIfValid(window.localStorage[UTF8ToString(keyPtr)] || null),
4625081: () => allocateStringIfValid("localhost"),
4625128: () => !1,
4625180: () => !1,
4625289: () => !1,
4625345: () => !1,
4625431: (bufferPtr, byteLength) => {
executeCanvasCommands(bufferPtr, byteLength);
},
4625461: () => allocateStringIfValid(new URL(window.location).searchParams.get("state")),
4625543: () => allocateStringIfValid(new URL(window.location).searchParams.get("code")),
4625624: (urlOrPtr) => {
urlOrPtr = new URL(UTF8ToString(urlOrPtr));
var currentPageUrl = new URL(window.location),
hasNewParameter = !1;
urlOrPtr.searchParams.forEach(function (parameterValue, parameterName) {
-1 == currentPageUrl.searchParams.getAll(parameterName).indexOf(parameterValue) && (hasNewParameter = !0);
});
return hasNewParameter ? !1 : !0;
},
4625892: () => {
try {
var cleanedRedirectUrl = new URL(window.location);
cleanedRedirectUrl.searchParams.delete("state");
cleanedRedirectUrl.searchParams.delete("code");
cleanedRedirectUrl.searchParams.delete("oauth2");
window.history.replaceState({}, document.title, cleanedRedirectUrl);
} catch (historyUpdateError) {
console.error(historyUpdateError);
}
},
4626125: () =>
-1 != navigator.userAgent.indexOf("iPhone") ||
-1 != navigator.userAgent.indexOf("iPad") ||
-1 != navigator.userAgent.indexOf("Android") ||
-1 != navigator.userAgent.indexOf("Mobile") ||
-1 != navigator.userAgent.indexOf("Tablet"),
4626367: () =>
-1 != navigator.userAgent.indexOf("iPad") || -1 != navigator.userAgent.indexOf("Tablet"),
4626467: () =>
-1 != navigator.userAgent.indexOf("iPhone") ||
-1 != navigator.userAgent.indexOf("iPad") ||
-1 != navigator.userAgent.indexOf("Macintosh"),
4626617: () => window.innerWidth < window.innerHeight,
4626668: () => allocateStringIfValid(navigator.userAgent),
4626717: () => allocateStringIfValid(document.referrer),
4626764: () => allocateStringIfValid(navigator.language),
4626812: () => {
function finishAudioSample(audioResult) {
didFinishAudio || ((didFinishAudio = !0), _florr_fingerprint_audio_done(audioResult));
}
var didFinishAudio = !1;
try {
var offlineContextConstructor = window.OfflineAudioContext || window.webkitOfflineAudioContext;
if (offlineContextConstructor) {
var offlineContext = new offlineContextConstructor(1, 5e3, 44100),
toneOscillator = offlineContext.createOscillator();
toneOscillator.type = "triangle";
toneOscillator.frequency.value = 1e3;
var compressor = offlineContext.createDynamicsCompressor();
compressor.threshold.value = -50;
compressor.knee.value = 40;
compressor.ratio.value = 12;
compressor.attack.value = 0;
compressor.release.value = 0.25;
toneOscillator.connect(compressor);
compressor.connect(offlineContext.destination);
toneOscillator.start(0);
offlineContext.oncomplete = function (renderEventOrSum) {
try {
var renderedSamples = renderEventOrSum.renderedBuffer.getChannelData(0);
renderEventOrSum = 0;
for (var sampleIndex = 4500; 5e3 > sampleIndex; sampleIndex++) renderEventOrSum += Math.abs(renderedSamples[sampleIndex]);
finishAudioSample(renderEventOrSum);
} catch (sampleReadError) {
finishAudioSample(-2);
}
};
var renderPromise = offlineContext.startRendering();
if (renderPromise && renderPromise["catch"])
renderPromise["catch"](function () {
finishAudioSample(-2);
});
setTimeout(function () {
finishAudioSample(-3);
}, 3e3);
} else finishAudioSample(-1);
} catch (offlineAudioError) {
finishAudioSample(-2);
}
},
4627841: () => allocateStringIfValid(navigator.userAgent),
4627890: () => allocateStringIfValid(navigator.language),
4627938: () => allocateStringIfValid(navigator.vendor || ""),
4627990: () => allocateStringIfValid((navigator.languages || []).join(",")),
4628057: () =>
allocateStringIfValid(
Array.prototype.slice
.apply(window.navigator.mimeTypes)
.map(function (mimeEntry) {
return mimeEntry.type + "," + mimeEntry.suffixes;
})
.join(";")
),
4628206: () =>
allocateStringIfValid(
Array.prototype.slice
.apply(navigator.plugins)
.map(function (pluginEntry) {
return pluginEntry.name;
})
.join(",")
),
4628327: () => Math.round(screen.width * window.devicePixelRatio),
4628390: () => Math.round(screen.height * window.devicePixelRatio),
4628454: () => Math.tanh(0.6),
4628481: () => Math.tanh(0.7),
4628508: () => Math.tanh(0.8),
4628535: () =>
allocateStringIfValid([navigator.hardwareConcurrency, navigator.deviceMemory].join("/")),
4628636: () => {
var localeSummary = "x";
try {
var dateFormatOptions = window.Intl.DateTimeFormat().resolvedOptions(),
hourFormatOptions = new window.Intl.DateTimeFormat(undefinedSentinel, { hour: "numeric" }).resolvedOptions();
localeSummary = [
dateFormatOptions.locale,
dateFormatOptions.calendar,
dateFormatOptions.numberingSystem,
hourFormatOptions.hourCycle,
(1234567.891).toLocaleString()
].join("/");
} catch (localeFormatError) {}
return allocateStringIfValid(localeSummary);
},
4629010: () => {
function digestText(inputText) {
for (var utf16Units = [], unitIndex = 0; unitIndex < inputText.length; unitIndex++) utf16Units.push(inputText.charCodeAt(unitIndex));
return digestValues(utf16Units);
}
function digestValues(numericValues) {
for (var hashState = 2166136261, valueIndex = 0; valueIndex < numericValues.length; valueIndex++) hashState = Math.imul(hashState ^ numericValues[valueIndex], 16777619);
return (hashState >>> 0).toString(16);
}
var graphicsContext = null;
try {
var canvasOrResults = document.createElement("canvas");
canvasOrResults.width = 64;
canvasOrResults.height = 32;
graphicsContext = canvasOrResults.getContext("webgl") || canvasOrResults.getContext("experimental-webgl");
} catch (graphicsContextError) {}
if (!graphicsContext) return allocateStringIfValid("x");
canvasOrResults = [];
try {
var rendererInfoOrIndex = graphicsContext.getExtension("WEBGL_debug_renderer_info"),
rendererOrParameterNames = ("" + (graphicsContext.getParameter(rendererInfoOrIndex ? rendererInfoOrIndex.UNMASKED_RENDERER_WEBGL : graphicsContext.RENDERER) || "")).toLowerCase(),
angleStartOrPrecisionIndex = rendererOrParameterNames.indexOf("angle ("),
angleEnd = rendererOrParameterNames.lastIndexOf(")");
if (-1 != angleStartOrPrecisionIndex && angleEnd > angleStartOrPrecisionIndex) {
var rendererParts = rendererOrParameterNames.substring(angleStartOrPrecisionIndex + 7, angleEnd).split(", ");
rendererOrParameterNames = 2 <= rendererParts.length ? rendererParts[1] : rendererParts[0];
}
rendererOrParameterNames = rendererOrParameterNames.replace("angle metal renderer: ", "");
rendererOrParameterNames = rendererOrParameterNames.replace(RegExp("s+(direct3d|opengl|vulkan|d3dd).*$"), "");
rendererOrParameterNames = rendererOrParameterNames.replace(RegExp("s*\bd+.d+[d.]*\b", "g"), "");
canvasOrResults.push(rendererOrParameterNames.trim());
} catch (rendererQueryError) {
canvasOrResults.push("e");
}
try {
var capabilitiesOrCompileShader = (graphicsContext.getSupportedExtensions() || []).sort();
rendererOrParameterNames =
"MAX_TEXTURE_SIZE MAX_CUBE_MAP_TEXTURE_SIZE MAX_RENDERBUFFER_SIZE MAX_VIEWPORT_DIMS MAX_VERTEX_ATTRIBS MAX_VERTEX_UNIFORM_VECTORS MAX_FRAGMENT_UNIFORM_VECTORS MAX_VARYING_VECTORS MAX_COMBINED_TEXTURE_IMAGE_UNITS MAX_VERTEX_TEXTURE_IMAGE_UNITS MAX_TEXTURE_IMAGE_UNITS ALIASED_LINE_WIDTH_RANGE ALIASED_POINT_SIZE_RANGE".split(
" "
);
for (rendererInfoOrIndex = 0; rendererInfoOrIndex < rendererOrParameterNames.length; rendererInfoOrIndex++) {
var parameterValueOrShaderTypes = graphicsContext.getParameter(graphicsContext[rendererOrParameterNames[rendererInfoOrIndex]]);
capabilitiesOrCompileShader.push(parameterValueOrShaderTypes && "object" == typeof parameterValueOrShaderTypes ? Array.prototype.slice.call(parameterValueOrShaderTypes).join(",") : "" + parameterValueOrShaderTypes);
}
parameterValueOrShaderTypes = ["VERTEX_SHADER", "FRAGMENT_SHADER"];
rendererOrParameterNames = "LOW_FLOAT MEDIUM_FLOAT HIGH_FLOAT LOW_INT MEDIUM_INT HIGH_INT".split(" ");
for (rendererInfoOrIndex = 0; rendererInfoOrIndex < parameterValueOrShaderTypes.length; rendererInfoOrIndex++)
for (angleStartOrPrecisionIndex = 0; angleStartOrPrecisionIndex < rendererOrParameterNames.length; angleStartOrPrecisionIndex++) {
var precisionFormat = graphicsContext.getShaderPrecisionFormat(graphicsContext[parameterValueOrShaderTypes[rendererInfoOrIndex]], graphicsContext[rendererOrParameterNames[angleStartOrPrecisionIndex]]);
capabilitiesOrCompileShader.push(precisionFormat ? precisionFormat.rangeMin + "," + precisionFormat.rangeMax + "," + precisionFormat.precision : "");
}
canvasOrResults.push(digestText(capabilitiesOrCompileShader.join("|")));
} catch (capabilitiesQueryError) {
canvasOrResults.push("e");
}
try {
capabilitiesOrCompileShader = function (shaderTypeOrObject, shaderSourceText) {
shaderTypeOrObject = graphicsContext.createShader(shaderTypeOrObject);
graphicsContext.shaderSource(shaderTypeOrObject, shaderSourceText);
graphicsContext.compileShader(shaderTypeOrObject);
return shaderTypeOrObject;
};
var shaderProgram = graphicsContext.createProgram();
graphicsContext.attachShader(
shaderProgram,
capabilitiesOrCompileShader(
graphicsContext.VERTEX_SHADER,
"attribute vec2 p;varying vec2 v;void main(){v=p;gl_Position=vec4(p,0.0,1.0);}"
)
);
graphicsContext.attachShader(
shaderProgram,
capabilitiesOrCompileShader(
graphicsContext.FRAGMENT_SHADER,
"precision mediump float;varying vec2 v;void main(){gl_FragColor=vec4(sin(v.x*7.0)*0.5+0.5,pow(abs(v.y),1.7),fract(v.x*v.y*13.0),1.0);}"
)
);
graphicsContext.linkProgram(shaderProgram);
graphicsContext.useProgram(shaderProgram);
graphicsContext.bindBuffer(graphicsContext.ARRAY_BUFFER, graphicsContext.createBuffer());
graphicsContext.bufferData(
graphicsContext.ARRAY_BUFFER,
new Float32Array([-0.9, -0.8, 0.85, -0.6, 0.1, 0.9]),
graphicsContext.STATIC_DRAW
);
var positionAttribute = graphicsContext.getAttribLocation(shaderProgram, "p");
graphicsContext.enableVertexAttribArray(positionAttribute);
graphicsContext.vertexAttribPointer(positionAttribute, 2, graphicsContext.FLOAT, !1, 0, 0);
graphicsContext.clearColor(0, 0, 0, 1);
graphicsContext.clear(graphicsContext.COLOR_BUFFER_BIT);
graphicsContext.drawArrays(graphicsContext.TRIANGLES, 0, 3);
var renderedPixels = new Uint8Array(8192);
graphicsContext.readPixels(0, 0, 64, 32, graphicsContext.RGBA, graphicsContext.UNSIGNED_BYTE, renderedPixels);
canvasOrResults.push(digestValues(renderedPixels));
} catch (graphicsRenderError) {
canvasOrResults.push("e");
}
try {
var contextLossExtension = graphicsContext.getExtension("WEBGL_lose_context");
contextLossExtension && contextLossExtension.loseContext();
} catch (contextCleanupError) {}
return allocateStringIfValid(canvasOrResults.join("\n"));
},
4632542: () => "fontBoundingBoxDescent" in window.TextMetrics.prototype,
4632611: () => {
var normalizedHostname = location.hostname;
if ("florr.io" == normalizedHostname || normalizedHostname.endsWith(".florr.io")) normalizedHostname = "florr.io";
return allocateStringIfValid(normalizedHostname);
},
4632750: () => "zh" == window.navigator.language.slice(0, 2),
4632807: () => {
try {
return (window.localStorage, !1);
} catch (storageAccessError) {
return !0;
}
},
4632879: (localePtr) => {
document.documentElement.lang = UTF8ToString(localePtr).replace(/_/g, "-");
},
4632952: () => allocateStringIfValid(window.navigator.languages.join(",")),
4633018: (localePtr) => {
document.documentElement.lang = UTF8ToString(localePtr).replace(/_/g, "-");
},
4633091: () => {
window.florrio = window.florrio || {};
window.florrio.utils = window.florrio.utils || {};
window.florrio.utils.uploadCustomLang = function () {
window
.showOpenFilePicker({
id: "custom-lang-upload",
multiple: !0,
excludeAcceptAllOption: !0,
types: [{ description: "Translation files", accept: { "text/plain": [".txt"] } }]
})
.then(async function (fileHandlesOrText) {
fileHandlesOrText = (
await Promise.all(
fileHandlesOrText.map(async function (handleOrFile) {
handleOrFile = await handleOrFile.getFile();
return "changelog.txt" == handleOrFile.name
? (localStorage.setItem("florrio_custom_changelog", await handleOrFile.text()), "")
: await handleOrFile.text();
})
)
).join("\n");
localStorage.setItem("florrio_custom_lang", fileHandlesOrText);
window.location.reload(!0);
})
.catch(function (languageUploadError) {
console.error(languageUploadError);
});
};
},
4633884: () => "https:" == location.protocol,
4633926: () =>
"undefined" !== typeof AudioContext || "undefined" !== typeof webkitAudioContext ? !0 : !1,
4634073: () =>
("undefined" !== typeof navigator.mediaDevices &&
"undefined" !== typeof navigator.mediaDevices.getUserMedia) ||
"undefined" !== typeof navigator.webkitGetUserMedia
? !0
: !1,
4634307: (isCapture) => {
"undefined" === typeof k.SDL2 && (k.SDL2 = {});
var sdl = k.SDL2;
isCapture ? (sdl.capture = {}) : (sdl.audio = {});
sdl.Ug ||
("undefined" !== typeof AudioContext
? (sdl.Ug = new AudioContext())
: "undefined" !== typeof webkitAudioContext && (sdl.Ug = new webkitAudioContext()),
sdl.Ug && resumeAudioOnGesture(sdl.Ug));
return sdl.Ug === undefinedSentinel ? -1 : 0;
},
4634800: () => k.SDL2.Ug.sampleRate,
4634868: (channels, frames, callbackPtr, userData) => {
function ignoreCaptureError() {}
function connectCaptureStream(captureStream) {
sdlAudioState.capture.Gi !== undefinedSentinel &&
(clearTimeout(sdlAudioState.capture.Gi), (sdlAudioState.capture.Gi = undefinedSentinel));
sdlAudioState.capture.$i = sdlAudioState.Ug.createMediaStreamSource(captureStream);
sdlAudioState.capture.fh = sdlAudioState.Ug.createScriptProcessor(frames, channels, 1);
sdlAudioState.capture.fh.onaudioprocess = function (inputAudioEvent) {
sdlAudioState !== undefinedSentinel &&
sdlAudioState.capture !== undefinedSentinel &&
(inputAudioEvent.outputBuffer.getChannelData(0).fill(0),
(sdlAudioState.capture.pj = inputAudioEvent.inputBuffer),
dynCall("vi", callbackPtr, [userData]));
};
sdlAudioState.capture.$i.connect(sdlAudioState.capture.fh);
sdlAudioState.capture.fh.connect(sdlAudioState.Ug.destination);
sdlAudioState.capture.stream = captureStream;
}
var sdlAudioState = k.SDL2;
sdlAudioState.capture.ej = sdlAudioState.Ug.createBuffer(channels, frames, sdlAudioState.Ug.sampleRate);
sdlAudioState.capture.ej.getChannelData(0).fill(0);
sdlAudioState.capture.Gi = setTimeout(
function () {
sdlAudioState.capture.pj = sdlAudioState.capture.ej;
dynCall("vi", callbackPtr, [userData]);
},
(frames / sdlAudioState.Ug.sampleRate) * 1e3
);
navigator.mediaDevices !== undefinedSentinel &&
navigator.mediaDevices.getUserMedia !== undefinedSentinel
? navigator.mediaDevices.getUserMedia({ audio: !0, video: !1 }).then(connectCaptureStream).catch(ignoreCaptureError)
: navigator.webkitGetUserMedia !== undefinedSentinel &&
navigator.webkitGetUserMedia({ audio: !0, video: !1 }, connectCaptureStream, ignoreCaptureError);
},
4636520: (channels, frames, callbackPtr, userData) => {
var sdl = k.SDL2;
sdl.audio.fh = sdl.Ug.createScriptProcessor(frames, 0, channels);
sdl.audio.fh.onaudioprocess = function (outputAudioEvent) {
sdl !== undefinedSentinel &&
sdl.audio !== undefinedSentinel &&
((sdl.audio.mk = outputAudioEvent.outputBuffer), dynCall("vi", callbackPtr, [userData]));
};
sdl.audio.fh.connect(sdl.Ug.destination);
},
4636930: (destination, frames) => {
for (var sdlAudioState = k.SDL2, channelCount = sdlAudioState.capture.pj.numberOfChannels, channelIndex = 0; channelIndex < channelCount; ++channelIndex) {
var channelSamples = sdlAudioState.capture.pj.getChannelData(channelIndex);
if (channelSamples.length != frames)
throw (
"Web Audio capture buffer length mismatch! Destination size: " +
channelSamples.length +
" samples vs expected " +
frames +
" samples!"
);
if (1 == channelCount) for (var frameIndex = 0; frameIndex < frames; ++frameIndex) setValue(destination + 4 * frameIndex, channelSamples[frameIndex], "float");
else for (frameIndex = 0; frameIndex < frames; ++frameIndex) setValue(destination + 4 * (frameIndex * channelCount + channelIndex), channelSamples[frameIndex], "float");
}
},
4637535: (sourcePtr, frames) => {
for (var sdlAudioState = k.SDL2, channelCount = sdlAudioState.audio.mk.numberOfChannels, channelIndex = 0; channelIndex < channelCount; ++channelIndex) {
var channelSamples = sdlAudioState.audio.mk.getChannelData(channelIndex);
if (channelSamples.length != frames)
throw (
"Web Audio output buffer length mismatch! Destination size: " +
channelSamples.length +
" samples vs expected " +
frames +
" samples!"
);
for (var frameIndex = 0; frameIndex < frames; ++frameIndex) channelSamples[frameIndex] = HEAPF32[(sourcePtr + ((frameIndex * channelCount + channelIndex) << 2)) >> 2];
}
},
4638015: (captureOrTracks) => {
var sdlAudioState = k.SDL2;
if (captureOrTracks) {
sdlAudioState.capture.Gi !== undefinedSentinel && clearTimeout(sdlAudioState.capture.Gi);
if (sdlAudioState.capture.stream !== undefinedSentinel) {
captureOrTracks = sdlAudioState.capture.stream.getAudioTracks();
for (var trackIndex = 0; trackIndex < captureOrTracks.length; trackIndex++)
sdlAudioState.capture.stream.removeTrack(captureOrTracks[trackIndex]);
sdlAudioState.capture.stream = undefinedSentinel;
}
sdlAudioState.capture.fh !== undefinedSentinel &&
((sdlAudioState.capture.fh.onaudioprocess = function () {}),
sdlAudioState.capture.fh.disconnect(),
(sdlAudioState.capture.fh = undefinedSentinel));
sdlAudioState.capture.$i !== undefinedSentinel &&
(sdlAudioState.capture.$i.disconnect(), (sdlAudioState.capture.$i = undefinedSentinel));
sdlAudioState.capture.ej !== undefinedSentinel && (sdlAudioState.capture.ej = undefinedSentinel);
sdlAudioState.capture = undefinedSentinel;
} else
(sdlAudioState.audio.fh != undefinedSentinel &&
(sdlAudioState.audio.fh.disconnect(), (sdlAudioState.audio.fh = undefinedSentinel)),
(sdlAudioState.audio = undefinedSentinel));
sdlAudioState.Ug !== undefinedSentinel &&
sdlAudioState.audio === undefinedSentinel &&
sdlAudioState.capture === undefinedSentinel &&
(sdlAudioState.Ug.close(), (sdlAudioState.Ug = undefinedSentinel));
},
4639187: (widthOrPixelView, heightOrReadIndex, sourcePtrOrLength) => {
k.SDL2 || (k.SDL2 = {});
var sdlVideoState = k.SDL2;
sdlVideoState.sl !== k.canvas && ((sdlVideoState.ph = k.createContext(k.canvas, !1, !0)), (sdlVideoState.sl = k.canvas));
if (sdlVideoState.w !== widthOrPixelView || sdlVideoState.Ql !== heightOrReadIndex || sdlVideoState.Tl !== sdlVideoState.ph)
((sdlVideoState.image = sdlVideoState.ph.createImageData(widthOrPixelView, heightOrReadIndex)), (sdlVideoState.w = widthOrPixelView), (sdlVideoState.Ql = heightOrReadIndex), (sdlVideoState.Tl = sdlVideoState.ph));
widthOrPixelView = sdlVideoState.image.data;
heightOrReadIndex = sourcePtrOrLength >> 2;
var byteIndexOrEnd = 0;
if ("undefined" !== typeof CanvasPixelArray && widthOrPixelView instanceof CanvasPixelArray)
for (sourcePtrOrLength = widthOrPixelView.length; byteIndexOrEnd < sourcePtrOrLength;) {
var packedColor = HEAP32[heightOrReadIndex];
widthOrPixelView[byteIndexOrEnd] = packedColor & 255;
widthOrPixelView[byteIndexOrEnd + 1] = (packedColor >> 8) & 255;
widthOrPixelView[byteIndexOrEnd + 2] = (packedColor >> 16) & 255;
widthOrPixelView[byteIndexOrEnd + 3] = 255;
heightOrReadIndex++;
byteIndexOrEnd += 4;
}
else if (
(sdlVideoState.wl !== widthOrPixelView &&
((sdlVideoState.vl = new Int32Array(widthOrPixelView.buffer)), (sdlVideoState.xl = new Uint8Array(widthOrPixelView.buffer)), (sdlVideoState.wl = widthOrPixelView)),
(widthOrPixelView = sdlVideoState.vl),
(sourcePtrOrLength = widthOrPixelView.length),
widthOrPixelView.set(HEAP32.subarray(heightOrReadIndex, heightOrReadIndex + sourcePtrOrLength)),
(widthOrPixelView = sdlVideoState.xl),
(heightOrReadIndex = 3),
(byteIndexOrEnd = heightOrReadIndex + 4 * sourcePtrOrLength),
0 == sourcePtrOrLength % 8)
)
for (; heightOrReadIndex < byteIndexOrEnd;)
((widthOrPixelView[heightOrReadIndex] = 255),
(heightOrReadIndex = (heightOrReadIndex + 4) | 0),
(widthOrPixelView[heightOrReadIndex] = 255),
(heightOrReadIndex = (heightOrReadIndex + 4) | 0),
(widthOrPixelView[heightOrReadIndex] = 255),
(heightOrReadIndex = (heightOrReadIndex + 4) | 0),
(widthOrPixelView[heightOrReadIndex] = 255),
(heightOrReadIndex = (heightOrReadIndex + 4) | 0),
(widthOrPixelView[heightOrReadIndex] = 255),
(heightOrReadIndex = (heightOrReadIndex + 4) | 0),
(widthOrPixelView[heightOrReadIndex] = 255),
(heightOrReadIndex = (heightOrReadIndex + 4) | 0),
(widthOrPixelView[heightOrReadIndex] = 255),
(heightOrReadIndex = (heightOrReadIndex + 4) | 0),
(widthOrPixelView[heightOrReadIndex] = 255),
(heightOrReadIndex = (heightOrReadIndex + 4) | 0));
else for (; heightOrReadIndex < byteIndexOrEnd;) ((widthOrPixelView[heightOrReadIndex] = 255), (heightOrReadIndex = (heightOrReadIndex + 4) | 0));
sdlVideoState.ph.putImageData(sdlVideoState.image, 0, 0);
},
4640656: (widthOrImageData, heightOrPixels, hotXOrCursorUrl, hotY, sourcePtrOrIndex) => {
var cursorCanvas = document.createElement("canvas");
cursorCanvas.width = widthOrImageData;
cursorCanvas.height = heightOrPixels;
var cursorContext = cursorCanvas.getContext("2d");
widthOrImageData = cursorContext.createImageData(widthOrImageData, heightOrPixels);
heightOrPixels = widthOrImageData.data;
sourcePtrOrIndex >>= 2;
var byteIndex = 0,
pixelLength;
if ("undefined" !== typeof CanvasPixelArray && heightOrPixels instanceof CanvasPixelArray)
for (pixelLength = heightOrPixels.length; byteIndex < pixelLength;) {
var packedColor = HEAP32[sourcePtrOrIndex];
heightOrPixels[byteIndex] = packedColor & 255;
heightOrPixels[byteIndex + 1] = (packedColor >> 8) & 255;
heightOrPixels[byteIndex + 2] = (packedColor >> 16) & 255;
heightOrPixels[byteIndex + 3] = (packedColor >> 24) & 255;
sourcePtrOrIndex++;
byteIndex += 4;
}
else ((heightOrPixels = new Int32Array(heightOrPixels.buffer)), (pixelLength = heightOrPixels.length), heightOrPixels.set(HEAP32.subarray(sourcePtrOrIndex, sourcePtrOrIndex + pixelLength)));
cursorContext.putImageData(widthOrImageData, 0, 0);
hotXOrCursorUrl =
0 === hotXOrCursorUrl && 0 === hotY
? "url(" + cursorCanvas.toDataURL() + "), auto"
: "url(" + cursorCanvas.toDataURL() + ") " + hotXOrCursorUrl + " " + hotY + ", auto";
hotY = _malloc(hotXOrCursorUrl.length + 1);
stringToUTF8(hotXOrCursorUrl, hotY, hotXOrCursorUrl.length + 1);
return hotY;
},
4641645: (cursorPtr) => {
k.canvas && (k.canvas.style.cursor = UTF8ToString(cursorPtr));
},
4641728: () => {
k.canvas && (k.canvas.style.cursor = "none");
},
4641797: () => window.innerWidth,
4641827: () => window.innerHeight,
4641858: (titlePtr, messagePtr) => {
alert(UTF8ToString(titlePtr) + "\n\n" + UTF8ToString(messagePtr));
},
4641915: () => {
var checkoutContainer = document.getElementById("xsolla-container");
if (checkoutContainer) {
var checkoutFrameHost = document.getElementById("xsolla-container2");
checkoutFrameHost &&
(delete window.xsolla_window,
delete checkoutContainer.dataset.active,
checkoutFrameHost.removeChild(document.getElementById("xsolla-iframe")));
}
},
4642221: () => allocateStringIfValid(window.navigator.language || ""),
4642282: () => allocateStringIfValid((window.navigator.languages || []).join(",")),
4642354: () => new Date().getTimezoneOffset(),
4642397: () => allocateStringIfValid(window.navigator.platform || ""),
4642458: () => allocateStringIfValid((window.navigator.userAgent || "").replace(/[0-9.]/gm, "")),
4642546: () => allocateStringIfValid(window.navigator.vendor || ""),
4642605: () => window.navigator.hardwareConcurrency,
4642654: () => {
var checkoutContainer = document.getElementById("xsolla-container");
return checkoutContainer ? !!checkoutContainer.dataset.active : !1;
},
4642783: (urlPtr) => {
var checkoutContainer = document.getElementById("xsolla-container");
if (checkoutContainer) {
var checkoutFrameHost = document.getElementById("xsolla-container2");
if (checkoutFrameHost) {
var checkoutFrame = document.createElement("iframe");
checkoutFrame.setAttribute("id", "xsolla-iframe");
checkoutFrame.setAttribute("src", UTF8ToString(urlPtr));
window.xsolla_window = checkoutFrame.contentWindow;
window.xsolla_listener_setup ||
((window.xsolla_listener_setup = !0),
window.addEventListener("message", function (checkoutMessage) {
checkoutMessage.source == window.xsolla_window && console.log("Received xsolla message:", checkoutMessage);
}),
(urlPtr = document.getElementById("xsolla-close")) &&
urlPtr.addEventListener("click", _xsolla_close_iframe));
checkoutContainer.dataset.active = "true";
checkoutFrameHost.appendChild(checkoutFrame);
}
}
}
},
wasmTableMirror = [],
PATH = {
Hj: (pathText) => "/" === pathText.charAt(0),
zm: (pathText) => /^(\/?|)([\s\S]*?)((?:\.{1,2}|[^\/]+?|)(\.[^.\/]*|))(?:[\/]*)$/.exec(pathText).slice(1),
Nj: (pathParts, allowAboveRoot) => {
for (var upwardCount = 0, partIndex = pathParts.length - 1; 0 <= partIndex; partIndex--) {
var pathPart = pathParts[partIndex];
"." === pathPart ? pathParts.splice(partIndex, 1) : ".." === pathPart ? (pathParts.splice(partIndex, 1), upwardCount++) : upwardCount && (pathParts.splice(partIndex, 1), upwardCount--);
}
if (allowAboveRoot) for (; upwardCount; upwardCount--) pathParts.unshift("..");
return pathParts;
},
normalize: (pathText) => {
var absolutePath = PATH.Hj(pathText),
trailingSlash = "/" === pathText.substr(-1);
(pathText = PATH.Nj(
pathText.split("/").filter((nonemptyPart) => !!nonemptyPart),
!absolutePath
).join("/")) ||
absolutePath ||
(pathText = ".");
pathText && trailingSlash && (pathText += "/");
return (absolutePath ? "/" : "") + pathText;
},
dirname: (pathText) => {
var splitDirectory = PATH.zm(pathText);
pathText = splitDirectory[0];
splitDirectory = splitDirectory[1];
if (!pathText && !splitDirectory) return ".";
splitDirectory && (splitDirectory = splitDirectory.substr(0, splitDirectory.length - 1));
return pathText + splitDirectory;
},
Eh: (pathText) => {
if ("/" === pathText) return "/";
pathText = PATH.normalize(pathText);
pathText = pathText.replace(/\/$/, "");
var lastSlash = pathText.lastIndexOf("/");
return -1 === lastSlash ? pathText : pathText.substr(lastSlash + 1);
},
join: function () {
return PATH.normalize(Array.prototype.slice.call(arguments, 0).join("/"));
},
Nh: (leftPath, rightPath) => PATH.normalize(leftPath + "/" + rightPath)
},
PATH_FS = {
resolve: function () {
for (var resolvedPath = "", absolutePart = !1, argumentIndex = arguments.length - 1; -1 <= argumentIndex && !absolutePart; argumentIndex--) {
absolutePart = 0 <= argumentIndex ? arguments[argumentIndex] : FS.Qi();
if ("string" != typeof absolutePart) throw new TypeError("Arguments to path.resolve must be strings");
if (!absolutePart) return "";
resolvedPath = absolutePart + "/" + resolvedPath;
absolutePart = PATH.Hj(absolutePart);
}
resolvedPath = PATH.Nj(
resolvedPath.split("/").filter((nonemptyPart) => !!nonemptyPart),
!absolutePart
).join("/");
return (absolutePart ? "/" : "") + resolvedPath || ".";
},
Sk: (sourceParts, destinationParts) => {
function trimEmptyParts(parts) {
for (var firstNonempty = 0; firstNonempty < parts.length && "" === parts[firstNonempty]; firstNonempty++);
for (var lastNonempty = parts.length - 1; 0 <= lastNonempty && "" === parts[lastNonempty]; lastNonempty--);
return firstNonempty > lastNonempty ? [] : parts.slice(firstNonempty, lastNonempty - firstNonempty + 1);
}
sourceParts = PATH_FS.resolve(sourceParts).substr(1);
destinationParts = PATH_FS.resolve(destinationParts).substr(1);
sourceParts = trimEmptyParts(sourceParts.split("/"));
destinationParts = trimEmptyParts(destinationParts.split("/"));
for (var relativeParts = Math.min(sourceParts.length, destinationParts.length), commonLength = relativeParts, partIndex = 0; partIndex < relativeParts; partIndex++)
if (sourceParts[partIndex] !== destinationParts[partIndex]) {
commonLength = partIndex;
break;
}
relativeParts = [];
for (partIndex = commonLength; partIndex < sourceParts.length; partIndex++) relativeParts.push("..");
relativeParts = relativeParts.concat(destinationParts.slice(commonLength));
return relativeParts.join("/");
}
},
TTY = {
Zk: [],
Ah: function () {},
En: function () {},
register: function (terminalDevice, terminalOps) {
TTY.Zk[terminalDevice] = { input: [], bh: [], fi: terminalOps };
FS.Sj(terminalDevice, TTY.Og);
},
Og: {
open: function (terminalStream) {
var terminalRecord = TTY.Zk[terminalStream.node.Ci];
if (!terminalRecord) throw new FS.Ig(43);
terminalStream.Tg = terminalRecord;
terminalStream.seekable = !1;
},
close: function (terminalStream) {
terminalStream.Tg.fi.flush(terminalStream.Tg);
},
flush: function (terminalStream) {
terminalStream.Tg.fi.flush(terminalStream.Tg);
},
read: function (terminalStream, targetBytes, targetOffset, requestLength) {
if (!terminalStream.Tg || !terminalStream.Tg.fi.Bk) throw new FS.Ig(60);
for (var bytesRead = 0, readIndex = 0; readIndex < requestLength; readIndex++) {
try {
var inputByte = terminalStream.Tg.fi.Bk(terminalStream.Tg);
} catch (terminalReadError) {
throw new FS.Ig(29);
}
if (inputByte === undefinedSentinel && 0 === bytesRead) throw new FS.Ig(6);
if (null === inputByte || inputByte === undefinedSentinel) break;
bytesRead++;
targetBytes[targetOffset + readIndex] = inputByte;
}
bytesRead && (terminalStream.node.timestamp = Date.now());
return bytesRead;
},
write: function (terminalStream, sourceBytes, sourceOffset, requestLength) {
if (!terminalStream.Tg || !terminalStream.Tg.fi.Pj) throw new FS.Ig(60);
try {
for (var bytesWritten = 0; bytesWritten < requestLength; bytesWritten++) terminalStream.Tg.fi.Pj(terminalStream.Tg, sourceBytes[sourceOffset + bytesWritten]);
} catch (terminalWriteError) {
throw new FS.Ig(29);
}
requestLength && (terminalStream.node.timestamp = Date.now());
return bytesWritten;
}
},
zl: {
Bk: function (terminalRecord) {
if (!terminalRecord.input.length) {
var inputLine = null;
"undefined" != typeof window && "function" == typeof window.prompt
? ((inputLine = window.prompt("Input: ")), null !== inputLine && (inputLine += "\n"))
: "function" == typeof readline && ((inputLine = readline()), null !== inputLine && (inputLine += "\n"));
if (!inputLine) return null;
terminalRecord.input = intArrayFromString(inputLine, !0);
}
return terminalRecord.input.shift();
},
Pj: function (terminalRecord, outputByte) {
null === outputByte || 10 === outputByte
? (print(UTF8ArrayToString(terminalRecord.bh, 0)), (terminalRecord.bh = []))
: 0 != outputByte && terminalRecord.bh.push(outputByte);
},
flush: function (terminalRecord) {
terminalRecord.bh && 0 < terminalRecord.bh.length && (print(UTF8ArrayToString(terminalRecord.bh, 0)), (terminalRecord.bh = []));
}
},
yl: {
Pj: function (terminalRecord, errorByte) {
null === errorByte || 10 === errorByte
? (printErr(UTF8ArrayToString(terminalRecord.bh, 0)), (terminalRecord.bh = []))
: 0 != errorByte && terminalRecord.bh.push(errorByte);
},
flush: function (terminalRecord) {
terminalRecord.bh && 0 < terminalRecord.bh.length && (printErr(UTF8ArrayToString(terminalRecord.bh, 0)), (terminalRecord.bh = []));
}
}
},
MEMFS = {
wh: null,
Sg: function () {
return MEMFS.createNode(null, "/", 16895, 0);
},
createNode: function (parentNode, entryName, entryMode, deviceNumber) {
if (FS.Xl(entryMode) || FS.Yl(entryMode)) throw new FS.Ig(63);
MEMFS.wh ||
(MEMFS.wh = {
dir: {
node: {
th: MEMFS.Lg.th,
$g: MEMFS.Lg.$g,
Oh: MEMFS.Lg.Oh,
Ch: MEMFS.Lg.Ch,
Ei: MEMFS.Lg.Ei,
ji: MEMFS.Lg.ji,
Fi: MEMFS.Lg.Fi,
Di: MEMFS.Lg.Di,
Jh: MEMFS.Lg.Jh
},
stream: { uh: MEMFS.Og.uh }
},
file: {
node: { th: MEMFS.Lg.th, $g: MEMFS.Lg.$g },
stream: {
uh: MEMFS.Og.uh,
read: MEMFS.Og.read,
write: MEMFS.Og.write,
ni: MEMFS.Og.ni,
ai: MEMFS.Og.ai,
di: MEMFS.Og.di
}
},
link: { node: { th: MEMFS.Lg.th, $g: MEMFS.Lg.$g, Sh: MEMFS.Lg.Sh }, stream: {} },
ik: { node: { th: MEMFS.Lg.th, $g: MEMFS.Lg.$g }, stream: FS.ll }
});
entryMode = FS.createNode(parentNode, entryName, entryMode, deviceNumber);
FS.Zg(entryMode.mode)
? ((entryMode.Lg = MEMFS.wh.dir.node), (entryMode.Og = MEMFS.wh.dir.stream), (entryMode.Ng = {}))
: FS.isFile(entryMode.mode)
? ((entryMode.Lg = MEMFS.wh.file.node), (entryMode.Og = MEMFS.wh.file.stream), (entryMode.Rg = 0), (entryMode.Ng = null))
: FS.wi(entryMode.mode)
? ((entryMode.Lg = MEMFS.wh.link.node), (entryMode.Og = MEMFS.wh.link.stream))
: FS.Si(entryMode.mode) && ((entryMode.Lg = MEMFS.wh.ik.node), (entryMode.Og = MEMFS.wh.ik.stream));
entryMode.timestamp = Date.now();
parentNode && ((parentNode.Ng[entryName] = entryMode), (parentNode.timestamp = entryMode.timestamp));
return entryMode;
},
bn: function (fileNode) {
return fileNode.Ng
? fileNode.Ng.subarray
? fileNode.Ng.subarray(0, fileNode.Rg)
: new Uint8Array(fileNode.Ng)
: new Uint8Array(0);
},
tk: function (fileNode, capacity) {
var previousStorage = fileNode.Ng ? fileNode.Ng.length : 0;
previousStorage >= capacity ||
((capacity = Math.max(capacity, (previousStorage * (1048576 > previousStorage ? 2 : 1.125)) >>> 0)),
0 != previousStorage && (capacity = Math.max(capacity, 256)),
(previousStorage = fileNode.Ng),
(fileNode.Ng = new Uint8Array(capacity)),
0 < fileNode.Rg && fileNode.Ng.set(previousStorage.subarray(0, fileNode.Rg), 0));
},
rm: function (fileNode, requestedSize) {
if (fileNode.Rg != requestedSize)
if (0 == requestedSize) ((fileNode.Ng = null), (fileNode.Rg = 0));
else {
var previousStorage = fileNode.Ng;
fileNode.Ng = new Uint8Array(requestedSize);
previousStorage && fileNode.Ng.set(previousStorage.subarray(0, Math.min(requestedSize, fileNode.Rg)));
fileNode.Rg = requestedSize;
}
},
Lg: {
th: function (entryNode) {
var attributes = {};
attributes.Cl = FS.Si(entryNode.mode) ? entryNode.id : 1;
attributes.Fj = entryNode.id;
attributes.mode = entryNode.mode;
attributes.gm = 1;
attributes.uid = 0;
attributes.Pl = 0;
attributes.Ci = entryNode.Ci;
FS.Zg(entryNode.mode)
? (attributes.size = 4096)
: FS.isFile(entryNode.mode)
? (attributes.size = entryNode.Rg)
: (attributes.size = FS.wi(entryNode.mode) ? entryNode.link.length : 0);
attributes.fk = new Date(entryNode.timestamp);
attributes.Lk = new Date(entryNode.timestamp);
attributes.lk = new Date(entryNode.timestamp);
attributes.gl = 4096;
attributes.hl = Math.ceil(attributes.size / attributes.gl);
return attributes;
},
$g: function (entryNode, attributes) {
attributes.mode !== undefinedSentinel && (entryNode.mode = attributes.mode);
attributes.timestamp !== undefinedSentinel && (entryNode.timestamp = attributes.timestamp);
attributes.size !== undefinedSentinel && MEMFS.rm(entryNode, attributes.size);
},
Oh: function () {
throw FS.xj[44];
},
Ch: function (parentNode, entryName, entryMode, deviceNumber) {
return MEMFS.createNode(parentNode, entryName, entryMode, deviceNumber);
},
Ei: function (movingNode, destinationParent, destinationName) {
if (FS.Zg(movingNode.mode)) {
try {
var replacedNode = FS.Bh(destinationParent, destinationName);
} catch (missingDestination) {}
if (replacedNode) for (var childName in replacedNode.Ng) throw new FS.Ig(55);
}
delete movingNode.parent.Ng[movingNode.name];
movingNode.parent.timestamp = Date.now();
movingNode.name = destinationName;
destinationParent.Ng[destinationName] = movingNode;
destinationParent.timestamp = movingNode.parent.timestamp;
movingNode.parent = destinationParent;
},
ji: function (parentNode, entryName) {
delete parentNode.Ng[entryName];
parentNode.timestamp = Date.now();
},
Fi: function (parentNode, entryName) {
var directoryNode = FS.Bh(parentNode, entryName),
childName;
for (childName in directoryNode.Ng) throw new FS.Ig(55);
delete parentNode.Ng[entryName];
parentNode.timestamp = Date.now();
},
Di: function (directoryNode) {
var names = [".", ".."],
childName;
for (childName in directoryNode.Ng) directoryNode.Ng.hasOwnProperty(childName) && names.push(childName);
return names;
},
Jh: function (parentNode, linkName, targetPath) {
parentNode = MEMFS.createNode(parentNode, linkName, 41471, 0);
parentNode.link = targetPath;
return parentNode;
},
Sh: function (linkNode) {
if (!FS.wi(linkNode.mode)) throw new FS.Ig(28);
return linkNode.link;
}
},
Og: {
read: function (fileStream, targetBytes, targetOffset, readLength, position) {
var fileBytes = fileStream.node.Ng;
if (position >= fileStream.node.Rg) return 0;
fileStream = Math.min(fileStream.node.Rg - position, readLength);
if (8 < fileStream && fileBytes.subarray) targetBytes.set(fileBytes.subarray(position, position + fileStream), targetOffset);
else for (readLength = 0; readLength < fileStream; readLength++) targetBytes[targetOffset + readLength] = fileBytes[position + readLength];
return fileStream;
},
write: function (fileStream, sourceBytes, sourceOffset, writeLength, position, canOwn) {
if (!writeLength) return 0;
fileStream = fileStream.node;
fileStream.timestamp = Date.now();
if (sourceBytes.subarray && (!fileStream.Ng || fileStream.Ng.subarray)) {
if (canOwn) return ((fileStream.Ng = sourceBytes.subarray(sourceOffset, sourceOffset + writeLength)), (fileStream.Rg = writeLength));
if (0 === fileStream.Rg && 0 === position) return ((fileStream.Ng = sourceBytes.slice(sourceOffset, sourceOffset + writeLength)), (fileStream.Rg = writeLength));
if (position + writeLength <= fileStream.Rg) return (fileStream.Ng.set(sourceBytes.subarray(sourceOffset, sourceOffset + writeLength), position), writeLength);
}
MEMFS.tk(fileStream, position + writeLength);
if (fileStream.Ng.subarray && sourceBytes.subarray) fileStream.Ng.set(sourceBytes.subarray(sourceOffset, sourceOffset + writeLength), position);
else for (canOwn = 0; canOwn < writeLength; canOwn++) fileStream.Ng[position + canOwn] = sourceBytes[sourceOffset + canOwn];
fileStream.Rg = Math.max(fileStream.Rg, position + writeLength);
return writeLength;
},
uh: function (fileStream, offset, whence) {
1 === whence ? (offset += fileStream.position) : 2 === whence && FS.isFile(fileStream.node.mode) && (offset += fileStream.node.Rg);
if (0 > offset) throw new FS.Ig(28);
return offset;
},
ni: function (fileStream, offset, length) {
MEMFS.tk(fileStream.node, offset + length);
fileStream.node.Rg = Math.max(fileStream.node.Rg, offset + length);
},
ai: function (fileStream, mappingLength, fileOffset, protection, mappingFlags) {
if (!FS.isFile(fileStream.node.mode)) throw new FS.Ig(43);
fileStream = fileStream.node.Ng;
if (mappingFlags & 2 || fileStream.buffer !== memoryBuffer) {
if (0 < fileOffset || fileOffset + mappingLength < fileStream.length)
fileStream = fileStream.subarray ? fileStream.subarray(fileOffset, fileOffset + mappingLength) : Array.prototype.slice.call(fileStream, fileOffset, fileOffset + mappingLength);
fileOffset = !0;
abortRuntime();
mappingLength = void 0;
if (!mappingLength) throw new FS.Ig(48);
HEAP8.set(fileStream, mappingLength);
} else ((fileOffset = !1), (mappingLength = fileStream.byteOffset));
return { xn: mappingLength, Lm: fileOffset };
},
di: function (fileStream, mappedBytes, fileOffset, syncLength, mappingFlags) {
if (!FS.isFile(fileStream.node.mode)) throw new FS.Ig(43);
if (mappingFlags & 2) return 0;
MEMFS.Og.write(fileStream, mappedBytes, 0, syncLength, fileOffset, !1);
return 0;
}
}
},
FS = {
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
Qg: (requestedPath, lookupOptions = {}) => {
requestedPath = PATH_FS.resolve(FS.Qi(), requestedPath);
if (!requestedPath) return { path: "", node: null };
lookupOptions = Object.assign({ vj: !0, Rj: 0 }, lookupOptions);
if (8 < lookupOptions.Rj) throw new FS.Ig(32);
requestedPath = PATH.Nj(
requestedPath.split("/").filter((nonemptyPart) => !!nonemptyPart),
!1
);
for (var resolvedNode = FS.root, resolvedPath = "/", partIndex = 0; partIndex < requestedPath.length; partIndex++) {
var finalComponent = partIndex === requestedPath.length - 1;
if (finalComponent && lookupOptions.parent) break;
resolvedNode = FS.Bh(resolvedNode, requestedPath[partIndex]);
resolvedPath = PATH.Nh(resolvedPath, requestedPath[partIndex]);
FS.Mh(resolvedNode) && (!finalComponent || (finalComponent && lookupOptions.vj)) && (resolvedNode = resolvedNode.yi.root);
if (!finalComponent || lookupOptions.sh)
for (finalComponent = 0; FS.wi(resolvedNode.mode);)
if (
((resolvedNode = FS.Sh(resolvedPath)),
(resolvedPath = PATH_FS.resolve(PATH.dirname(resolvedPath), resolvedNode)),
(resolvedNode = FS.Qg(resolvedPath, { Rj: lookupOptions.Rj + 1 }).node),
40 < finalComponent++)
)
throw new FS.Ig(32);
}
return { path: resolvedPath, node: resolvedNode };
},
Gh: (entryNode) => {
for (var suffix; ;) {
if (FS.Ti(entryNode)) return ((entryNode = entryNode.Sg.Kk), suffix ? ("/" !== entryNode[entryNode.length - 1] ? entryNode + "/" + suffix : entryNode + suffix) : entryNode);
suffix = suffix ? entryNode.name + "/" + suffix : entryNode.name;
entryNode = entryNode.parent;
}
},
Cj: (parentId, entryName) => {
for (var nameHash = 0, charIndex = 0; charIndex < entryName.length; charIndex++) nameHash = ((nameHash << 5) - nameHash + entryName.charCodeAt(charIndex)) | 0;
return ((parentId + nameHash) >>> 0) % FS.vh.length;
},
Ck: (entryNode) => {
var bucketIndex = FS.Cj(entryNode.parent.id, entryNode.name);
entryNode.Qh = FS.vh[bucketIndex];
FS.vh[bucketIndex] = entryNode;
},
Dk: (entryNode) => {
var chainCursor = FS.Cj(entryNode.parent.id, entryNode.name);
if (FS.vh[chainCursor] === entryNode) FS.vh[chainCursor] = entryNode.Qh;
else
for (chainCursor = FS.vh[chainCursor]; chainCursor;) {
if (chainCursor.Qh === entryNode) {
chainCursor.Qh = entryNode.Qh;
break;
}
chainCursor = chainCursor.Qh;
}
},
Bh: (parentNode, entryName) => {
var candidateNode = FS.$l(parentNode);
if (candidateNode) throw new FS.Ig(candidateNode, parentNode);
for (candidateNode = FS.vh[FS.Cj(parentNode.id, entryName)]; candidateNode; candidateNode = candidateNode.Qh) {
var candidateName = candidateNode.name;
if (candidateNode.parent.id === parentNode.id && candidateName === entryName) return candidateNode;
}
return FS.Oh(parentNode, entryName);
},
createNode: (parentNode, entryName, entryMode, deviceNumber) => {
parentNode = new FS.el(parentNode, entryName, entryMode, deviceNumber);
FS.Ck(parentNode);
return parentNode;
},
tj: (entryNode) => {
FS.Dk(entryNode);
},
Ti: (entryNode) => entryNode === entryNode.parent,
Mh: (entryNode) => !!entryNode.yi,
isFile: (entryMode) => 32768 === (entryMode & 61440),
Zg: (entryMode) => 16384 === (entryMode & 61440),
wi: (entryMode) => 40960 === (entryMode & 61440),
Si: (entryMode) => 8192 === (entryMode & 61440),
Xl: (entryMode) => 24576 === (entryMode & 61440),
Yl: (entryMode) => 4096 === (entryMode & 61440),
en: (entryMode) => 49152 === (entryMode & 49152),
Jl: { r: 0, "r+": 2, w: 577, "w+": 578, a: 1089, "a+": 1090 },
cm: (modeString) => {
var openFlags = FS.Jl[modeString];
if ("undefined" == typeof openFlags) throw Error("Unknown file open mode: " + modeString);
return openFlags;
},
uk: (openFlags) => {
var accessString = ["r", "w", "rw"][openFlags & 3];
openFlags & 512 && (accessString += "w");
return accessString;
},
Rh: (entryNode, requestedAccess) => {
if (FS.Ek) return 0;
if (!requestedAccess.includes("r") || entryNode.mode & 292) {
if ((requestedAccess.includes("w") && !(entryNode.mode & 146)) || (requestedAccess.includes("x") && !(entryNode.mode & 73))) return 2;
} else return 2;
return 0;
},
$l: (parentNode) => {
var lookupError = FS.Rh(parentNode, "x");
return lookupError ? lookupError : parentNode.Lg.Oh ? 0 : 2;
},
Lj: (parentNode, entryName) => {
try {
return (FS.Bh(parentNode, entryName), 20);
} catch (missingEntry) {}
return FS.Rh(parentNode, "wx");
},
Zi: (parentNode, entryName, expectDirectory) => {
try {
var targetNode = FS.Bh(parentNode, entryName);
} catch (lookupFailure) {
return lookupFailure.rh;
}
if ((parentNode = FS.Rh(parentNode, "wx"))) return parentNode;
if (expectDirectory) {
if (!FS.Zg(targetNode.mode)) return 54;
if (FS.Ti(targetNode) || FS.Gh(targetNode) === FS.Qi()) return 10;
} else if (FS.Zg(targetNode.mode)) return 31;
return 0;
},
am: (entryNode, openFlags) =>
entryNode
? FS.wi(entryNode.mode)
? 32
: FS.Zg(entryNode.mode) && ("r" !== FS.uk(openFlags) || openFlags & 512)
? 31
: FS.Rh(entryNode, FS.uk(openFlags))
: 44,
fl: 4096,
fm: (firstDescriptor = 0, lastDescriptor = FS.fl) => {
for (; firstDescriptor <= lastDescriptor; firstDescriptor++) if (!FS.streams[firstDescriptor]) return firstDescriptor;
throw new FS.Ig(33);
},
Zh: (descriptor) => FS.streams[descriptor],
kk: (streamFields, firstDescriptor, lastDescriptor) => {
FS.Ki ||
((FS.Ki = function () {
this.dj = {};
}),
(FS.Ki.prototype = {}),
Object.defineProperties(FS.Ki.prototype, {
object: {
get: function () {
return this.node;
},
set: function (newNode) {
this.node = newNode;
}
},
flags: {
get: function () {
return this.dj.flags;
},
set: function (newFlags) {
this.dj.flags = newFlags;
}
},
position: {
get: function () {
return this.dj.position;
},
set: function (newPosition) {
this.dj.position = newPosition;
}
}
}));
streamFields = Object.assign(new FS.Ki(), streamFields);
firstDescriptor = FS.fm(firstDescriptor, lastDescriptor);
streamFields.si = firstDescriptor;
return (FS.streams[firstDescriptor] = streamFields);
},
ml: (descriptor) => {
FS.streams[descriptor] = null;
},
ll: {
open: (deviceStream) => {
deviceStream.Og = FS.Kl(deviceStream.node.Ci).Og;
deviceStream.Og.open && deviceStream.Og.open(deviceStream);
},
uh: () => {
throw new FS.Ig(70);
}
},
Jj: (deviceNumber) => deviceNumber >> 8,
mn: (deviceNumber) => deviceNumber & 255,
Ph: (majorNumber, minorNumber) => (majorNumber << 8) | minorNumber,
Sj: (deviceNumber, streamOps) => {
FS.qk[deviceNumber] = { Og: streamOps };
},
Kl: (deviceNumber) => FS.qk[deviceNumber],
Ak: (pendingMounts) => {
var mountList = [];
for (pendingMounts = [pendingMounts]; pendingMounts.length;) {
var currentMount = pendingMounts.pop();
mountList.push(currentMount);
pendingMounts.push.apply(pendingMounts, currentMount.zi);
}
return mountList;
},
Xk: (populateFromStorage, onComplete) => {
function finishSync(syncError) {
FS.fj--;
return onComplete(syncError);
}
function onMountSynced(mountError) {
if (mountError) {
if (!onMountSynced.Dl) return ((onMountSynced.Dl = !0), finishSync(mountError));
} else ++completedMounts >= mountList.length && finishSync(null);
}
"function" == typeof populateFromStorage && ((onComplete = populateFromStorage), (populateFromStorage = !1));
FS.fj++;
1 < FS.fj &&
printErr(
"warning: " +
FS.fj +
" FS.syncfs operations in flight at once, probably just doing extra work"
);
var mountList = FS.Ak(FS.root.Sg),
completedMounts = 0;
mountList.forEach((mountedVolume) => {
if (!mountedVolume.type.Xk) return onMountSynced(null);
mountedVolume.type.Xk(mountedVolume, populateFromStorage, onMountSynced);
});
},
Sg: (fileSystemType, mountOptions, mountPath) => {
var isRoot = "/" === mountPath,
detached = !mountPath;
if (isRoot && FS.root) throw new FS.Ig(10);
if (!isRoot && !detached) {
var mountPointNode = FS.Qg(mountPath, { vj: !1 });
mountPath = mountPointNode.path;
mountPointNode = mountPointNode.node;
if (FS.Mh(mountPointNode)) throw new FS.Ig(10);
if (!FS.Zg(mountPointNode.mode)) throw new FS.Ig(54);
}
mountOptions = { type: fileSystemType, vn: mountOptions, Kk: mountPath, zi: [] };
fileSystemType = fileSystemType.Sg(mountOptions);
fileSystemType.Sg = mountOptions;
mountOptions.root = fileSystemType;
isRoot ? (FS.root = fileSystemType) : mountPointNode && ((mountPointNode.yi = mountOptions), mountPointNode.Sg && mountPointNode.Sg.zi.push(mountOptions));
return fileSystemType;
},
Hn: (mountPath) => {
mountPath = FS.Qg(mountPath, { vj: !1 });
if (!FS.Mh(mountPath.node)) throw new FS.Ig(28);
mountPath = mountPath.node;
var mountedVolume = mountPath.yi,
subtree = FS.Ak(mountedVolume);
Object.keys(FS.vh).forEach((bucketCursor) => {
for (bucketCursor = FS.vh[bucketCursor]; bucketCursor;) {
var nextNode = bucketCursor.Qh;
subtree.includes(bucketCursor.Sg) && FS.tj(bucketCursor);
bucketCursor = nextNode;
}
});
mountPath.yi = null;
mountPath.Sg.zi.splice(mountPath.Sg.zi.indexOf(mountedVolume), 1);
},
Oh: (parentNode, entryName) => parentNode.Lg.Oh(parentNode, entryName),
Ch: (entryPath, entryMode, deviceNumber) => {
var parentNode = FS.Qg(entryPath, { parent: !0 }).node;
entryPath = PATH.Eh(entryPath);
if (!entryPath || "." === entryPath || ".." === entryPath) throw new FS.Ig(28);
var creationError = FS.Lj(parentNode, entryPath);
if (creationError) throw new FS.Ig(creationError);
if (!parentNode.Lg.Ch) throw new FS.Ig(63);
return parentNode.Lg.Ch(parentNode, entryPath, entryMode, deviceNumber);
},
create: (filePath, permissions) => {
permissions = permissions !== undefinedSentinel ? permissions : 438;
return FS.Ch(filePath, (permissions & 4095) | 32768, 0);
},
lh: (directoryPath, permissions) => {
permissions = permissions !== undefinedSentinel ? permissions : 511;
return FS.Ch(directoryPath, (permissions & 1023) | 16384, 0);
},
nn: (directoryPath, permissions) => {
directoryPath = directoryPath.split("/");
for (var partialPath = "", partIndex = 0; partIndex < directoryPath.length; ++partIndex)
if (directoryPath[partIndex]) {
partialPath += "/" + directoryPath[partIndex];
try {
FS.lh(partialPath, permissions);
} catch (directoryError) {
if (20 != directoryError.rh) throw directoryError;
}
}
},
aj: (devicePath, permissions, deviceNumber) => {
"undefined" == typeof deviceNumber && ((deviceNumber = permissions), (permissions = 438));
return FS.Ch(devicePath, permissions | 8192, deviceNumber);
},
Jh: (targetPath, linkPath) => {
if (!PATH_FS.resolve(targetPath)) throw new FS.Ig(44);
var parentNode = FS.Qg(linkPath, { parent: !0 }).node;
if (!parentNode) throw new FS.Ig(44);
linkPath = PATH.Eh(linkPath);
var creationError = FS.Lj(parentNode, linkPath);
if (creationError) throw new FS.Ig(creationError);
if (!parentNode.Lg.Jh) throw new FS.Ig(63);
return parentNode.Lg.Jh(parentNode, linkPath, targetPath);
},
Ei: (sourcePath, destinationPath) => {
var sourceDirectory = PATH.dirname(sourcePath),
destinationDirectory = PATH.dirname(destinationPath),
sourceName = PATH.Eh(sourcePath),
destinationName = PATH.Eh(destinationPath);
var destinationParent = FS.Qg(sourcePath, { parent: !0 });
var sourceParent = destinationParent.node;
destinationParent = FS.Qg(destinationPath, { parent: !0 });
destinationParent = destinationParent.node;
if (!sourceParent || !destinationParent) throw new FS.Ig(44);
if (sourceParent.Sg !== destinationParent.Sg) throw new FS.Ig(75);
var sourceNode = FS.Bh(sourceParent, sourceName);
sourcePath = PATH_FS.Sk(sourcePath, destinationDirectory);
if ("." !== sourcePath.charAt(0)) throw new FS.Ig(28);
sourcePath = PATH_FS.Sk(destinationPath, sourceDirectory);
if ("." !== sourcePath.charAt(0)) throw new FS.Ig(55);
try {
var replacedNode = FS.Bh(destinationParent, destinationName);
} catch (missingDestination) {}
if (sourceNode !== replacedNode) {
destinationPath = FS.Zg(sourceNode.mode);
if ((sourceName = FS.Zi(sourceParent, sourceName, destinationPath))) throw new FS.Ig(sourceName);
if ((sourceName = replacedNode ? FS.Zi(destinationParent, destinationName, destinationPath) : FS.Lj(destinationParent, destinationName))) throw new FS.Ig(sourceName);
if (!sourceParent.Lg.Ei) throw new FS.Ig(63);
if (FS.Mh(sourceNode) || (replacedNode && FS.Mh(replacedNode))) throw new FS.Ig(10);
if (destinationParent !== sourceParent && (sourceName = FS.Rh(sourceParent, "w"))) throw new FS.Ig(sourceName);
FS.Dk(sourceNode);
try {
sourceParent.Lg.Ei(sourceNode, destinationParent, destinationName);
} catch (renameFailure) {
throw renameFailure;
} finally {
FS.Ck(sourceNode);
}
}
},
Fi: (directoryPath) => {
var parentNode = FS.Qg(directoryPath, { parent: !0 }).node;
directoryPath = PATH.Eh(directoryPath);
var directoryNode = FS.Bh(parentNode, directoryPath),
removalError = FS.Zi(parentNode, directoryPath, !0);
if (removalError) throw new FS.Ig(removalError);
if (!parentNode.Lg.Fi) throw new FS.Ig(63);
if (FS.Mh(directoryNode)) throw new FS.Ig(10);
parentNode.Lg.Fi(parentNode, directoryPath);
FS.tj(directoryNode);
},
Di: (directoryPath) => {
directoryPath = FS.Qg(directoryPath, { sh: !0 }).node;
if (!directoryPath.Lg.Di) throw new FS.Ig(54);
return directoryPath.Lg.Di(directoryPath);
},
ji: (filePath) => {
var parentNode = FS.Qg(filePath, { parent: !0 }).node;
if (!parentNode) throw new FS.Ig(44);
filePath = PATH.Eh(filePath);
var fileNode = FS.Bh(parentNode, filePath),
removalError = FS.Zi(parentNode, filePath, !1);
if (removalError) throw new FS.Ig(removalError);
if (!parentNode.Lg.ji) throw new FS.Ig(63);
if (FS.Mh(fileNode)) throw new FS.Ig(10);
parentNode.Lg.ji(parentNode, filePath);
FS.tj(fileNode);
},
Sh: (linkPath) => {
linkPath = FS.Qg(linkPath).node;
if (!linkPath) throw new FS.Ig(44);
if (!linkPath.Lg.Sh) throw new FS.Ig(28);
return PATH_FS.resolve(FS.Gh(linkPath.parent), linkPath.Lg.Sh(linkPath));
},
stat: (entryPath, noFollow) => {
entryPath = FS.Qg(entryPath, { sh: !noFollow }).node;
if (!entryPath) throw new FS.Ig(44);
if (!entryPath.Lg.th) throw new FS.Ig(63);
return entryPath.Lg.th(entryPath);
},
kn: (linkPath) => FS.stat(linkPath, !0),
Ni: (pathOrNode, permissions, noFollow) => {
pathOrNode = "string" == typeof pathOrNode ? FS.Qg(pathOrNode, { sh: !noFollow }).node : pathOrNode;
if (!pathOrNode.Lg.$g) throw new FS.Ig(63);
pathOrNode.Lg.$g(pathOrNode, { mode: (permissions & 4095) | (pathOrNode.mode & -4096), timestamp: Date.now() });
},
fn: (linkPath, permissions) => {
FS.Ni(linkPath, permissions, !0);
},
Ym: (descriptor, permissions) => {
descriptor = FS.Zh(descriptor);
if (!descriptor) throw new FS.Ig(8);
FS.Ni(descriptor.node, permissions);
},
hk: (pathOrNode, ownerId, groupId, noFollow) => {
pathOrNode = "string" == typeof pathOrNode ? FS.Qg(pathOrNode, { sh: !noFollow }).node : pathOrNode;
if (!pathOrNode.Lg.$g) throw new FS.Ig(63);
pathOrNode.Lg.$g(pathOrNode, { timestamp: Date.now() });
},
gn: (linkPath, ownerId, groupId) => {
FS.hk(linkPath, ownerId, groupId, !0);
},
Zm: (descriptor, ownerId, groupId) => {
descriptor = FS.Zh(descriptor);
if (!descriptor) throw new FS.Ig(8);
FS.hk(descriptor.node, ownerId, groupId);
},
truncate: (pathOrNode, requestedSize) => {
if (0 > requestedSize) throw new FS.Ig(28);
pathOrNode = "string" == typeof pathOrNode ? FS.Qg(pathOrNode, { sh: !0 }).node : pathOrNode;
if (!pathOrNode.Lg.$g) throw new FS.Ig(63);
if (FS.Zg(pathOrNode.mode)) throw new FS.Ig(31);
if (!FS.isFile(pathOrNode.mode)) throw new FS.Ig(28);
var accessError = FS.Rh(pathOrNode, "w");
if (accessError) throw new FS.Ig(accessError);
pathOrNode.Lg.$g(pathOrNode, { size: requestedSize, timestamp: Date.now() });
},
an: (descriptor, requestedSize) => {
descriptor = FS.Zh(descriptor);
if (!descriptor) throw new FS.Ig(8);
if (0 === (descriptor.flags & 2097155)) throw new FS.Ig(28);
FS.truncate(descriptor.node, requestedSize);
},
Jn: (entryPath, accessTime, modificationTime) => {
entryPath = FS.Qg(entryPath, { sh: !0 }).node;
entryPath.Lg.$g(entryPath, { timestamp: Math.max(accessTime, modificationTime) });
},
open: (pathOrNode, openFlags, creationMode) => {
if ("" === pathOrNode) throw new FS.Ig(44);
openFlags = "string" == typeof openFlags ? FS.cm(openFlags) : openFlags;
creationMode = openFlags & 64 ? (("undefined" == typeof creationMode ? 438 : creationMode) & 4095) | 32768 : 0;
if ("object" == typeof pathOrNode) var openedNode = pathOrNode;
else {
pathOrNode = PATH.normalize(pathOrNode);
try {
openedNode = FS.Qg(pathOrNode, { sh: !(openFlags & 131072) }).node;
} catch (missingEntry) {}
}
var createdFile = !1;
if (openFlags & 64)
if (openedNode) {
if (openFlags & 128) throw new FS.Ig(20);
} else ((openedNode = FS.Ch(pathOrNode, creationMode, 0)), (createdFile = !0));
if (!openedNode) throw new FS.Ig(44);
FS.Si(openedNode.mode) && (openFlags &= -513);
if (openFlags & 65536 && !FS.Zg(openedNode.mode)) throw new FS.Ig(54);
if (!createdFile && (creationMode = FS.am(openedNode, openFlags))) throw new FS.Ig(creationMode);
openFlags & 512 && !createdFile && FS.truncate(openedNode, 0);
openFlags &= -131713;
openedNode = FS.kk({
node: openedNode,
path: FS.Gh(openedNode),
flags: openFlags,
seekable: !0,
position: 0,
Og: openedNode.Og,
Fm: [],
error: !1
});
openedNode.Og.open && openedNode.Og.open(openedNode);
!k.logReadFiles || openFlags & 1 || (FS.Qj || (FS.Qj = {}), pathOrNode in FS.Qj || (FS.Qj[pathOrNode] = 1));
return openedNode;
},
close: (fileStream) => {
if (FS.ui(fileStream)) throw new FS.Ig(8);
fileStream.Bj && (fileStream.Bj = null);
try {
fileStream.Og.close && fileStream.Og.close(fileStream);
} catch (closeError) {
throw closeError;
} finally {
FS.ml(fileStream.si);
}
fileStream.si = null;
},
ui: (fileStream) => null === fileStream.si,
uh: (fileStream, seekOffset, seekOrigin) => {
if (FS.ui(fileStream)) throw new FS.Ig(8);
if (!fileStream.seekable || !fileStream.Og.uh) throw new FS.Ig(70);
if (0 != seekOrigin && 1 != seekOrigin && 2 != seekOrigin) throw new FS.Ig(28);
fileStream.position = fileStream.Og.uh(fileStream, seekOffset, seekOrigin);
fileStream.Fm = [];
return fileStream.position;
},
read: (fileStream, readBuffer, bufferOffset, byteCount, filePosition) => {
if (0 > byteCount || 0 > filePosition) throw new FS.Ig(28);
if (FS.ui(fileStream)) throw new FS.Ig(8);
if (1 === (fileStream.flags & 2097155)) throw new FS.Ig(8);
if (FS.Zg(fileStream.node.mode)) throw new FS.Ig(31);
if (!fileStream.Og.read) throw new FS.Ig(28);
var hasExplicitPosition = "undefined" != typeof filePosition;
if (!hasExplicitPosition) filePosition = fileStream.position;
else if (!fileStream.seekable) throw new FS.Ig(70);
readBuffer = fileStream.Og.read(fileStream, readBuffer, bufferOffset, byteCount, filePosition);
hasExplicitPosition || (fileStream.position += readBuffer);
return readBuffer;
},
write: (fileStream, writeBuffer, bufferOffset, byteCount, filePosition, canOwnBuffer) => {
if (0 > byteCount || 0 > filePosition) throw new FS.Ig(28);
if (FS.ui(fileStream)) throw new FS.Ig(8);
if (0 === (fileStream.flags & 2097155)) throw new FS.Ig(8);
if (FS.Zg(fileStream.node.mode)) throw new FS.Ig(31);
if (!fileStream.Og.write) throw new FS.Ig(28);
fileStream.seekable && fileStream.flags & 1024 && FS.uh(fileStream, 0, 2);
var hasExplicitPosition = "undefined" != typeof filePosition;
if (!hasExplicitPosition) filePosition = fileStream.position;
else if (!fileStream.seekable) throw new FS.Ig(70);
writeBuffer = fileStream.Og.write(fileStream, writeBuffer, bufferOffset, byteCount, filePosition, canOwnBuffer);
hasExplicitPosition || (fileStream.position += writeBuffer);
return writeBuffer;
},
ni: (fileStream, allocationOffset, allocationLength) => {
if (FS.ui(fileStream)) throw new FS.Ig(8);
if (0 > allocationOffset || 0 >= allocationLength) throw new FS.Ig(28);
if (0 === (fileStream.flags & 2097155)) throw new FS.Ig(8);
if (!FS.isFile(fileStream.node.mode) && !FS.Zg(fileStream.node.mode)) throw new FS.Ig(43);
if (!fileStream.Og.ni) throw new FS.Ig(138);
fileStream.Og.ni(fileStream, allocationOffset, allocationLength);
},
ai: (fileStream, mappingLength, filePosition, protectionFlags, mappingFlags) => {
if (0 !== (protectionFlags & 2) && 0 === (mappingFlags & 2) && 2 !== (fileStream.flags & 2097155)) throw new FS.Ig(2);
if (1 === (fileStream.flags & 2097155)) throw new FS.Ig(2);
if (!fileStream.Og.ai) throw new FS.Ig(43);
return fileStream.Og.ai(fileStream, mappingLength, filePosition, protectionFlags, mappingFlags);
},
di: (fileStream, mappedBytes, fileOffset, byteCount, syncFlags) => (fileStream && fileStream.Og.di ? fileStream.Og.di(fileStream, mappedBytes, fileOffset, byteCount, syncFlags) : 0),
sn: () => 0,
Gj: (fileStream, requestCode, requestArgument) => {
if (!fileStream.Og.Gj) throw new FS.Ig(59);
return fileStream.Og.Gj(fileStream, requestCode, requestArgument);
},
zn: (filePath, readOptions = {}) => {
readOptions.flags = readOptions.flags || 0;
readOptions.encoding = readOptions.encoding || "binary";
if ("utf8" !== readOptions.encoding && "binary" !== readOptions.encoding)
throw Error('Invalid encoding type "' + readOptions.encoding + '"');
var fileContents,
inputStream = FS.open(filePath, readOptions.flags);
filePath = FS.stat(filePath).size;
var fileBytes = new Uint8Array(filePath);
FS.read(inputStream, fileBytes, 0, filePath, 0);
"utf8" === readOptions.encoding ? (fileContents = UTF8ArrayToString(fileBytes, 0)) : "binary" === readOptions.encoding && (fileContents = fileBytes);
FS.close(inputStream);
return fileContents;
},
Pn: (filePath, fileData, writeOptions = {}) => {
writeOptions.flags = writeOptions.flags || 577;
filePath = FS.open(filePath, writeOptions.flags, writeOptions.mode);
if ("string" == typeof fileData) {
var encodedBytes = new Uint8Array(lengthBytesUTF8(fileData) + 1);
fileData = stringToUTF8Array(fileData, encodedBytes, 0, encodedBytes.length);
FS.write(filePath, encodedBytes, 0, fileData, undefinedSentinel, writeOptions.jl);
} else if (ArrayBuffer.isView(fileData)) FS.write(filePath, fileData, 0, fileData.byteLength, undefinedSentinel, writeOptions.jl);
else throw Error("Unsupported data type");
FS.close(filePath);
},
Qi: () => FS.nk,
Nm: (directoryPath) => {
directoryPath = FS.Qg(directoryPath, { sh: !0 });
if (null === directoryPath.node) throw new FS.Ig(44);
if (!FS.Zg(directoryPath.node.mode)) throw new FS.Ig(54);
var permissionError = FS.Rh(directoryPath.node, "x");
if (permissionError) throw new FS.Ig(permissionError);
FS.nk = directoryPath.path;
},
ol: () => {
FS.lh("/tmp");
FS.lh("/home");
FS.lh("/home/web_user");
},
nl: () => {
FS.lh("/dev");
FS.Sj(FS.Ph(1, 3), { read: () => 0, write: (nullStream, discardedBytes, inputOffset, inputLength) => inputLength });
FS.aj("/dev/null", FS.Ph(1, 3));
TTY.register(FS.Ph(5, 0), TTY.zl);
TTY.register(FS.Ph(6, 0), TTY.yl);
FS.aj("/dev/tty", FS.Ph(5, 0));
FS.aj("/dev/tty1", FS.Ph(6, 0));
var randomByteReader = initRandomByte();
FS.Fh("/dev", "random", randomByteReader);
FS.Fh("/dev", "urandom", randomByteReader);
FS.lh("/dev/shm");
FS.lh("/dev/shm/tmp");
},
ql: () => {
FS.lh("/proc");
var procSelfNode = FS.lh("/proc/self");
FS.lh("/proc/self/fd");
FS.Sg(
{
Sg: () => {
var descriptorDirectory = FS.createNode(procSelfNode, "fd", 16895, 73);
descriptorDirectory.Lg = {
Oh: (linkNode, descriptorName) => {
var linkedStream = FS.Zh(+descriptorName);
if (!linkedStream) throw new FS.Ig(8);
linkNode = { parent: null, Sg: { Kk: "fake" }, Lg: { Sh: () => linkedStream.path } };
return (linkNode.parent = linkNode);
}
};
return descriptorDirectory;
}
},
{},
"/proc/self/fd"
);
},
rl: () => {
k.stdin ? FS.Fh("/dev", "stdin", k.stdin) : FS.Jh("/dev/tty", "/dev/stdin");
k.stdout ? FS.Fh("/dev", "stdout", null, k.stdout) : FS.Jh("/dev/tty", "/dev/stdout");
k.stderr ? FS.Fh("/dev", "stderr", null, k.stderr) : FS.Jh("/dev/tty1", "/dev/stderr");
FS.open("/dev/stdin", 0);
FS.open("/dev/stdout", 1);
FS.open("/dev/stderr", 1);
},
sk: () => {
FS.Ig ||
((FS.Ig = function (errorNumber, errorNode) {
this.node = errorNode;
this.vm = function (nextErrorNumber) {
this.rh = nextErrorNumber;
};
this.vm(errorNumber);
this.message = "FS error";
}),
(FS.Ig.prototype = Error()),
(FS.Ig.prototype.constructor = FS.Ig),
[44].forEach((cachedErrorNumber) => {
FS.xj[cachedErrorNumber] = new FS.Ig(cachedErrorNumber);
FS.xj[cachedErrorNumber].stack = "<generic error, no stack>";
}));
},
Xj: () => {
FS.sk();
FS.vh = Array(4096);
FS.Sg(MEMFS, {}, "/");
FS.ol();
FS.nl();
FS.ql();
FS.Hl = { MEMFS: MEMFS };
},
Ah: (stdinHandler, stdoutHandler, stderrHandler) => {
FS.Ah.Ej = !0;
FS.sk();
k.stdin = stdinHandler || k.stdin;
k.stdout = stdoutHandler || k.stdout;
k.stderr = stderrHandler || k.stderr;
FS.rl();
},
yn: () => {
FS.Ah.Ej = !1;
for (var streamIndex = 0; streamIndex < FS.streams.length; streamIndex++) {
var openStream = FS.streams[streamIndex];
openStream && FS.close(openStream);
}
},
zj: (allowRead, allowWrite) => {
var permissionBits = 0;
allowRead && (permissionBits |= 365);
allowWrite && (permissionBits |= 146);
return permissionBits;
},
$m: (lookupPath, skipFinalLink) => {
lookupPath = FS.lj(lookupPath, skipFinalLink);
return lookupPath.uj ? lookupPath.object : null;
},
lj: (requestedPath, skipFinalLink) => {
try {
var lookupResult = FS.Qg(requestedPath, { sh: !skipFinalLink });
requestedPath = lookupResult.path;
} catch (initialLookupError) {}
var pathInfo = {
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
((lookupResult = FS.Qg(requestedPath, { parent: !0 })),
(pathInfo.hm = !0),
(pathInfo.jm = lookupResult.path),
(pathInfo.im = lookupResult.node),
(pathInfo.name = PATH.Eh(requestedPath)),
(lookupResult = FS.Qg(requestedPath, { sh: !skipFinalLink })),
(pathInfo.uj = !0),
(pathInfo.path = lookupResult.path),
(pathInfo.object = lookupResult.node),
(pathInfo.name = lookupResult.node.name),
(pathInfo.Ti = "/" === lookupResult.path));
} catch (pathLookupError) {
pathInfo.error = pathLookupError.rh;
}
return pathInfo;
},
Rm: (parentPath, relativePath) => {
parentPath = "string" == typeof parentPath ? parentPath : FS.Gh(parentPath);
for (relativePath = relativePath.split("/").reverse(); relativePath.length;) {
var pathComponent = relativePath.pop();
if (pathComponent) {
var childPath = PATH.Nh(parentPath, pathComponent);
try {
FS.lh(childPath);
} catch (directoryCreationError) {}
parentPath = childPath;
}
}
return childPath;
},
pl: (parentNode, fileName, initialProperties, allowRead, allowWrite) => {
parentNode = PATH.Nh("string" == typeof parentNode ? parentNode : FS.Gh(parentNode), fileName);
return FS.create(parentNode, FS.zj(allowRead, allowWrite));
},
jk: (parentNode, fileName, fileData, allowRead, allowWrite, canOwnBuffer) => {
var dataFile = fileName;
parentNode && ((parentNode = "string" == typeof parentNode ? parentNode : FS.Gh(parentNode)), (dataFile = fileName ? PATH.Nh(parentNode, fileName) : parentNode));
parentNode = FS.zj(allowRead, allowWrite);
dataFile = FS.create(dataFile, parentNode);
if (fileData) {
if ("string" == typeof fileData) {
fileName = Array(fileData.length);
allowRead = 0;
for (allowWrite = fileData.length; allowRead < allowWrite; ++allowRead) fileName[allowRead] = fileData.charCodeAt(allowRead);
fileData = fileName;
}
FS.Ni(dataFile, parentNode | 146);
fileName = FS.open(dataFile, 577);
FS.write(fileName, fileData, 0, fileData.length, 0, canOwnBuffer);
FS.close(fileName);
FS.Ni(dataFile, parentNode);
}
return dataFile;
},
Fh: (parentNode, deviceName, readByte, writeByte) => {
parentNode = PATH.Nh("string" == typeof parentNode ? parentNode : FS.Gh(parentNode), deviceName);
deviceName = FS.zj(!!readByte, !!writeByte);
FS.Fh.Jj || (FS.Fh.Jj = 64);
var deviceNumber = FS.Ph(FS.Fh.Jj++, 0);
FS.Sj(deviceNumber, {
open: (deviceStream) => {
deviceStream.seekable = !1;
},
close: () => {
writeByte && writeByte.buffer && writeByte.buffer.length && writeByte(10);
},
read: (deviceStream, targetBuffer, targetOffset, requestedLength) => {
for (var bytesRead = 0, inputIndex = 0; inputIndex < requestedLength; inputIndex++) {
try {
var inputByte = readByte();
} catch (deviceReadError) {
throw new FS.Ig(29);
}
if (inputByte === undefinedSentinel && 0 === bytesRead) throw new FS.Ig(6);
if (null === inputByte || inputByte === undefinedSentinel) break;
bytesRead++;
targetBuffer[targetOffset + inputIndex] = inputByte;
}
bytesRead && (deviceStream.node.timestamp = Date.now());
return bytesRead;
},
write: (deviceStream, sourceBuffer, sourceOffset, requestedLength) => {
for (var bytesWritten = 0; bytesWritten < requestedLength; bytesWritten++)
try {
writeByte(sourceBuffer[sourceOffset + bytesWritten]);
} catch (deviceWriteError) {
throw new FS.Ig(29);
}
requestedLength && (deviceStream.node.timestamp = Date.now());
return bytesWritten;
}
});
return FS.aj(parentNode, deviceName, deviceNumber);
},
wj: (lazyNode) => {
if (lazyNode.Gk || lazyNode.Zl || lazyNode.link || lazyNode.Ng) return !0;
if ("undefined" != typeof XMLHttpRequest)
throw Error(
"Lazy loading should have been performed (contents set) in createLazyFile, but it was not. Lazy loading only works in web workers. Use --embed-file or --preload-file in emcc on the main thread."
);
if (readText)
try {
((lazyNode.Ng = intArrayFromString(readText(lazyNode.url), !0)), (lazyNode.Rg = lazyNode.Ng.length));
} catch (lazyLoadError) {
throw new FS.Ig(29);
}
else throw Error("Cannot load without read() or XMLHttpRequest.");
},
Qm: (parentNode, fileName, resourceUrl, allowRead, allowWrite) => {
if ("undefined" != typeof XMLHttpRequest)
throw "Cannot do synchronous binary XHRs outside webworkers in modern browsers. Use --embed-file or --preload-file in emcc";
resourceUrl = { Gk: !1, url: resourceUrl };
var lazyFile = FS.pl(parentNode, fileName, resourceUrl, allowRead, allowWrite);
resourceUrl.Ng ? (lazyFile.Ng = resourceUrl.Ng) : resourceUrl.url && ((lazyFile.Ng = null), (lazyFile.url = resourceUrl.url));
Object.defineProperties(lazyFile, {
Rg: {
get: function () {
return this.Ng.length;
}
}
});
var wrappedOperations = {};
Object.keys(lazyFile.Og).forEach((operationName) => {
var originalOperation = lazyFile.Og[operationName];
wrappedOperations[operationName] = function () {
FS.wj(lazyFile);
return originalOperation.apply(null, arguments);
};
});
wrappedOperations.read = (lazyStream, readBuffer, bufferOffset, readLength, filePosition) => {
FS.wj(lazyFile);
lazyStream = lazyStream.node.Ng;
if (filePosition >= lazyStream.length) readBuffer = 0;
else {
readLength = Math.min(lazyStream.length - filePosition, readLength);
if (lazyStream.slice) for (var byteIndex = 0; byteIndex < readLength; byteIndex++) readBuffer[bufferOffset + byteIndex] = lazyStream[filePosition + byteIndex];
else for (byteIndex = 0; byteIndex < readLength; byteIndex++) readBuffer[bufferOffset + byteIndex] = lazyStream.get(filePosition + byteIndex);
readBuffer = readLength;
}
return readBuffer;
};
wrappedOperations.ai = () => {
FS.wj(lazyFile);
abortRuntime();
throw new FS.Ig(48);
};
lazyFile.Og = wrappedOperations;
return lazyFile;
},
Sm: (parentPath, fileName, sourceData, allowRead, allowWrite, onPreloaded, onPreloadError, skipFileCreation, canOwnBuffer, beforeFileCreation) => {
function processPreload(sourceBytes) {
function finishPreload(processedBytes) {
beforeFileCreation && beforeFileCreation();
skipFileCreation || FS.jk(parentPath, fileName, processedBytes, allowRead, allowWrite, canOwnBuffer);
onPreloaded && onPreloaded();
removeRunDependency(dependencyId);
}
Browser.Rl(sourceBytes, resolvedPath, finishPreload, () => {
onPreloadError && onPreloadError();
removeRunDependency(dependencyId);
}) || finishPreload(sourceBytes);
}
var resolvedPath = fileName ? PATH_FS.resolve(PATH.Nh(parentPath, fileName)) : parentPath,
dependencyId = "cp " + resolvedPath;
addRunDependency(dependencyId);
"string" == typeof sourceData ? asyncLoad(sourceData, (downloadedBytes) => processPreload(downloadedBytes), onPreloadError) : processPreload(sourceData);
},
indexedDB: () =>
window.indexedDB || window.mozIndexedDB || window.webkitIndexedDB || window.msIndexedDB,
ck: () => "EM_FS_" + window.location.pathname,
dk: 20,
li: "FILE_DATA",
Dn: (filePaths, onSaveComplete, onSaveError) => {
onSaveComplete = onSaveComplete || (() => {});
onSaveError = onSaveError || (() => {});
var databaseFactory = FS.indexedDB();
try {
var openRequest = databaseFactory.open(FS.ck(), FS.dk);
} catch (databaseOpenError) {
return onSaveError(databaseOpenError);
}
openRequest.onupgradeneeded = () => {
print("creating db");
openRequest.result.createObjectStore(FS.li);
};
openRequest.onsuccess = () => {
var writeTransaction = openRequest.result.transaction([FS.li], "readwrite"),
fileStore = writeTransaction.objectStore(FS.li),
savedCount = 0,
failedCount = 0,
fileCount = filePaths.length;
filePaths.forEach((savePath) => {
savePath = fileStore.put(FS.lj(savePath).object.Ng, savePath);
savePath.onsuccess = () => {
savedCount++;
savedCount + failedCount == fileCount && (0 == failedCount ? onSaveComplete() : onSaveError());
};
savePath.onerror = () => {
failedCount++;
savedCount + failedCount == fileCount && (0 == failedCount ? onSaveComplete() : onSaveError());
};
});
writeTransaction.onerror = onSaveError;
};
openRequest.onerror = onSaveError;
},
hn: (filePaths, onRestoreComplete, onRestoreError) => {
onRestoreComplete = onRestoreComplete || (() => {});
onRestoreError = onRestoreError || (() => {});
var databaseFactory = FS.indexedDB();
try {
var openRequest = databaseFactory.open(FS.ck(), FS.dk);
} catch (databaseOpenError) {
return onRestoreError(databaseOpenError);
}
openRequest.onupgradeneeded = onRestoreError;
openRequest.onsuccess = () => {
var fileDatabase = openRequest.result;
try {
var readTransaction = fileDatabase.transaction([FS.li], "readonly");
} catch (transactionError) {
onRestoreError(transactionError);
return;
}
var fileStore = readTransaction.objectStore(FS.li),
restoredCount = 0,
failedCount = 0,
fileCount = filePaths.length;
filePaths.forEach((restorePath) => {
var readRequest = fileStore.get(restorePath);
readRequest.onsuccess = () => {
FS.lj(restorePath).uj && FS.ji(restorePath);
FS.jk(PATH.dirname(restorePath), PATH.Eh(restorePath), readRequest.result, !0, !0, !0);
restoredCount++;
restoredCount + failedCount == fileCount && (0 == failedCount ? onRestoreComplete() : onRestoreError());
};
readRequest.onerror = () => {
failedCount++;
restoredCount + failedCount == fileCount && (0 == failedCount ? onRestoreComplete() : onRestoreError());
};
});
readTransaction.onerror = onRestoreError;
};
openRequest.onerror = onRestoreError;
}
},
SYSCALLS = {
Km: 5,
il: function (directoryDescriptor, relativePath, allowEmptyPath) {
if (PATH.Hj(relativePath)) return relativePath;
if (-100 === directoryDescriptor) directoryDescriptor = FS.Qi();
else {
directoryDescriptor = FS.Zh(directoryDescriptor);
if (!directoryDescriptor) throw new FS.Ig(8);
directoryDescriptor = directoryDescriptor.path;
}
if (0 == relativePath.length) {
if (!allowEmptyPath) throw new FS.Ig(44);
return directoryDescriptor;
}
return PATH.Nh(directoryDescriptor, relativePath);
},
Wm: function (statFunction, filePath, statBuffer) {
try {
var fileStats = statFunction(filePath);
} catch (statError) {
if (statError && statError.node && PATH.normalize(filePath) !== PATH.normalize(FS.Gh(statError.node))) return -54;
throw statError;
}
HEAP32[statBuffer >> 2] = fileStats.Cl;
HEAP32[(statBuffer + 4) >> 2] = 0;
HEAP32[(statBuffer + 8) >> 2] = fileStats.Fj;
HEAP32[(statBuffer + 12) >> 2] = fileStats.mode;
HEAP32[(statBuffer + 16) >> 2] = fileStats.gm;
HEAP32[(statBuffer + 20) >> 2] = fileStats.uid;
HEAP32[(statBuffer + 24) >> 2] = fileStats.Pl;
HEAP32[(statBuffer + 28) >> 2] = fileStats.Ci;
HEAP32[(statBuffer + 32) >> 2] = 0;
i64Pair = [
fileStats.size >>> 0,
((i64Scratch = fileStats.size),
1 <= +Math.abs(i64Scratch)
? 0 < i64Scratch
? (Math.min(+Math.floor(i64Scratch / 4294967296), 4294967295) | 0) >>> 0
: ~~+Math.ceil((i64Scratch - +(~~i64Scratch >>> 0)) / 4294967296) >>> 0
: 0)
];
HEAP32[(statBuffer + 40) >> 2] = i64Pair[0];
HEAP32[(statBuffer + 44) >> 2] = i64Pair[1];
HEAP32[(statBuffer + 48) >> 2] = 4096;
HEAP32[(statBuffer + 52) >> 2] = fileStats.hl;
i64Pair = [
Math.floor(fileStats.fk.getTime() / 1e3) >>> 0,
((i64Scratch = Math.floor(fileStats.fk.getTime() / 1e3)),
1 <= +Math.abs(i64Scratch)
? 0 < i64Scratch
? (Math.min(+Math.floor(i64Scratch / 4294967296), 4294967295) | 0) >>> 0
: ~~+Math.ceil((i64Scratch - +(~~i64Scratch >>> 0)) / 4294967296) >>> 0
: 0)
];
HEAP32[(statBuffer + 56) >> 2] = i64Pair[0];
HEAP32[(statBuffer + 60) >> 2] = i64Pair[1];
HEAP32[(statBuffer + 64) >> 2] = 0;
i64Pair = [
Math.floor(fileStats.Lk.getTime() / 1e3) >>> 0,
((i64Scratch = Math.floor(fileStats.Lk.getTime() / 1e3)),
1 <= +Math.abs(i64Scratch)
? 0 < i64Scratch
? (Math.min(+Math.floor(i64Scratch / 4294967296), 4294967295) | 0) >>> 0
: ~~+Math.ceil((i64Scratch - +(~~i64Scratch >>> 0)) / 4294967296) >>> 0
: 0)
];
HEAP32[(statBuffer + 72) >> 2] = i64Pair[0];
HEAP32[(statBuffer + 76) >> 2] = i64Pair[1];
HEAP32[(statBuffer + 80) >> 2] = 0;
i64Pair = [
Math.floor(fileStats.lk.getTime() / 1e3) >>> 0,
((i64Scratch = Math.floor(fileStats.lk.getTime() / 1e3)),
1 <= +Math.abs(i64Scratch)
? 0 < i64Scratch
? (Math.min(+Math.floor(i64Scratch / 4294967296), 4294967295) | 0) >>> 0
: ~~+Math.ceil((i64Scratch - +(~~i64Scratch >>> 0)) / 4294967296) >>> 0
: 0)
];
HEAP32[(statBuffer + 88) >> 2] = i64Pair[0];
HEAP32[(statBuffer + 92) >> 2] = i64Pair[1];
HEAP32[(statBuffer + 96) >> 2] = 0;
i64Pair = [
fileStats.Fj >>> 0,
((i64Scratch = fileStats.Fj),
1 <= +Math.abs(i64Scratch)
? 0 < i64Scratch
? (Math.min(+Math.floor(i64Scratch / 4294967296), 4294967295) | 0) >>> 0
: ~~+Math.ceil((i64Scratch - +(~~i64Scratch >>> 0)) / 4294967296) >>> 0
: 0)
];
HEAP32[(statBuffer + 104) >> 2] = i64Pair[0];
HEAP32[(statBuffer + 108) >> 2] = i64Pair[1];
return 0;
},
Vm: function (mappingAddress, mappedStream, mappingLength, syncFlags, fileOffset) {
FS.di(mappedStream, HEAPU8.slice(mappingAddress, mappingAddress + mappingLength), fileOffset, mappingLength, syncFlags);
},
ki: undefinedSentinel,
get: function () {
SYSCALLS.ki += 4;
return HEAP32[(SYSCALLS.ki - 4) >> 2];
},
Ol: function (stringPointer) {
return UTF8ToString(stringPointer);
},
$h: function (fileDescriptor) {
fileDescriptor = FS.Zh(fileDescriptor);
if (!fileDescriptor) throw new FS.Ig(8);
return fileDescriptor;
}
};
var getNow = () => performance.now();
var Browser = {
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
pause: function () {
Browser.Kg.Ih = null;
Browser.Kg.Wh++;
},
resume: function () {
Browser.Kg.Wh++;
var savedTimingMode = Browser.Kg.gj,
savedTimingValue = Browser.Kg.hj,
savedLoopCallback = Browser.Kg.Xh;
Browser.Kg.Xh = null;
setMainLoop(savedLoopCallback, 0, !1, Browser.Kg.mj, !0);
setMainLoopTiming(savedTimingMode, savedTimingValue);
Browser.Kg.Ih();
},
Hm: function () {
if (k.setStatus) {
var statusMessage = k.statusMessage || "Please wait...",
remainingBlockers = Browser.Kg.Tj,
expectedBlockers = Browser.Kg.Xm;
remainingBlockers
? remainingBlockers < expectedBlockers
? k.setStatus(statusMessage + " (" + (expectedBlockers - remainingBlockers) + "/" + expectedBlockers + ")")
: k.setStatus(statusMessage)
: k.setStatus("");
}
},
tm: function (loopIteration) {
aborted ||
(k.preMainLoop && !1 === k.preMainLoop()) ||
(callUserCallback(loopIteration), k.postMainLoop && k.postMainLoop());
}
},
vi: !1,
Oj: !1,
Jk: [],
On: [],
Ah: function () {
function refreshPointerLock() {
Browser.Oj =
document.pointerLockElement === k.canvas ||
document.mozPointerLockElement === k.canvas ||
document.webkitPointerLockElement === k.canvas ||
document.msPointerLockElement === k.canvas;
}
k.preloadPlugins || (k.preloadPlugins = []);
if (!Browser.Wl) {
Browser.Wl = !0;
try {
Browser.Ri = !0;
} catch (blobSupportError) {
((Browser.Ri = !1),
printErr("warning: no blob constructor, cannot create blobs with mimetypes"));
}
Browser.BlobBuilder =
"undefined" != typeof MozBlobBuilder
? MozBlobBuilder
: "undefined" != typeof WebKitBlobBuilder
? WebKitBlobBuilder
: Browser.Ri
? null
: printErr("warning: no BlobBuilder");
Browser.Li =
"undefined" != typeof window
? window.URL
? window.URL
: window.webkitURL
: undefinedSentinel;
k.Mk ||
"undefined" != typeof Browser.Li ||
(printErr(
"warning: Browser does not support creating object URLs. Built-in browser image decoding will not be available."
),
(k.Mk = !0));
k.preloadPlugins.push({
canHandle: function (imagePath) {
return !k.Mk && /\.(jpg|jpeg|png|bmp)$/i.test(imagePath);
},
handle: function (imageBytes, imagePath, onImageReady, onImageError) {
var imageBlob = null;
if (Browser.Ri)
try {
((imageBlob = new Blob([imageBytes], { type: Browser.yj(imagePath) })),
imageBlob.size !== imageBytes.length &&
(imageBlob = new Blob([new Uint8Array(imageBytes).buffer], { type: Browser.yj(imagePath) })));
} catch (imageBlobError) {
warnOnce(
"Blob constructor present but fails: " + imageBlobError + "; falling back to blob builder"
);
}
imageBlob ||
((imageBlob = new Browser.BlobBuilder()), imageBlob.append(new Uint8Array(imageBytes).buffer), (imageBlob = imageBlob.getBlob()));
var imageObjectUrl = Browser.Li.createObjectURL(imageBlob),
imageElement = new Image();
imageElement.onload = () => {
imageElement.complete || abortRuntime("Image " + imagePath + " could not be decoded");
var decodedCanvas = document.createElement("canvas");
decodedCanvas.width = imageElement.width;
decodedCanvas.height = imageElement.height;
decodedCanvas.getContext("2d").drawImage(imageElement, 0, 0);
Browser.Li.revokeObjectURL(imageObjectUrl);
onImageReady && onImageReady(imageBytes);
};
imageElement.onerror = () => {
print("Image " + imageObjectUrl + " could not be decoded");
onImageError && onImageError();
};
imageElement.src = imageObjectUrl;
}
});
k.preloadPlugins.push({
canHandle: function (audioPath) {
return !k.tn && audioPath.substr(-4) in { ".ogg": 1, ".wav": 1, ".mp3": 1 };
},
handle: function (audioBytes, audioPath, onAudioReady, onAudioError) {
function finishAudio() {
audioSettled || ((audioSettled = !0), onAudioReady && onAudioReady(audioBytes));
}
function failAudio() {
audioSettled || ((audioSettled = !0), new Audio(), onAudioError && onAudioError());
}
var audioSettled = !1;
if (Browser.Ri) {
try {
var audioSource = new Blob([audioBytes], { type: Browser.yj(audioPath) });
} catch (audioBlobError) {
return failAudio();
}
audioSource = Browser.Li.createObjectURL(audioSource);
var audioElement = new Audio();
audioElement.addEventListener("canplaythrough", () => finishAudio(audioElement), !1);
audioElement.onerror = function () {
if (!audioSettled) {
printErr(
"warning: browser could not fully decode audio " +
audioPath +
", trying slower base64 approach"
);
for (var encodedAudio = "", bitBuffer = 0, bufferedBits = 0, audioByteIndex = 0; audioByteIndex < audioBytes.length; audioByteIndex++)
for (bitBuffer = (bitBuffer << 8) | audioBytes[audioByteIndex], bufferedBits += 8; 6 <= bufferedBits;) {
var alphabetIndex = (bitBuffer >> (bufferedBits - 6)) & 63;
bufferedBits -= 6;
encodedAudio += "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"[alphabetIndex];
}
2 == bufferedBits
? ((encodedAudio += "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"[
(bitBuffer & 3) << 4
]),
(encodedAudio += "=="))
: 4 == bufferedBits &&
((encodedAudio += "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"[
(bitBuffer & 15) << 2
]),
(encodedAudio += "="));
audioElement.src = "data:audio/x-" + audioPath.substr(-3) + ";base64," + encodedAudio;
finishAudio(audioElement);
}
};
audioElement.src = audioSource;
safeSetTimeout(function () {
finishAudio(audioElement);
}, 1e4);
} else return failAudio();
}
});
var pointerCanvas = k.canvas;
pointerCanvas &&
((pointerCanvas.requestPointerLock =
pointerCanvas.requestPointerLock ||
pointerCanvas.mozRequestPointerLock ||
pointerCanvas.webkitRequestPointerLock ||
pointerCanvas.msRequestPointerLock ||
(() => {})),
(pointerCanvas.exitPointerLock =
document.exitPointerLock ||
document.mozExitPointerLock ||
document.webkitExitPointerLock ||
document.msExitPointerLock ||
(() => {})),
(pointerCanvas.exitPointerLock = pointerCanvas.exitPointerLock.bind(document)),
document.addEventListener("pointerlockchange", refreshPointerLock, !1),
document.addEventListener("mozpointerlockchange", refreshPointerLock, !1),
document.addEventListener("webkitpointerlockchange", refreshPointerLock, !1),
document.addEventListener("mspointerlockchange", refreshPointerLock, !1),
k.elementPointerLock &&
pointerCanvas.addEventListener(
"click",
(pointerClick) => {
!Browser.Oj &&
k.canvas.requestPointerLock &&
(k.canvas.requestPointerLock(), pointerClick.preventDefault());
},
!1
));
}
},
Rl: function (resourceBytes, resourceName, onResourceReady, onResourceError) {
Browser.Ah();
var pluginFound = !1;
k.preloadPlugins.forEach(function (preloadPlugin) {
!pluginFound && preloadPlugin.canHandle(resourceName) && (preloadPlugin.handle(resourceBytes, resourceName, onResourceReady, onResourceError), (pluginFound = !0));
});
return pluginFound;
},
pi: function (contextCanvas, useWebGl, setInModule, requestedAttributes) {
if (useWebGl && k.ph && contextCanvas == k.canvas) return k.ph;
var contextHandle;
if (useWebGl) {
var contextAttributes = { antialias: !1, alpha: !1, Kj: 2 };
if (requestedAttributes) for (var attributeName in requestedAttributes) contextAttributes[attributeName] = requestedAttributes[attributeName];
if ("undefined" != typeof GL && (contextHandle = GL.pi(contextCanvas, contextAttributes))) var renderingContext = GL.getContext(contextHandle).Dh;
} else renderingContext = contextCanvas.getContext("2d");
if (!renderingContext) return null;
setInModule &&
(useWebGl ||
"undefined" == typeof GLctx ||
abortRuntime(
"cannot set in module if GLctx is used, but we are a non-GL context that would replace it"
),
(k.ph = renderingContext),
useWebGl && GL.xi(contextHandle),
(k.Im = useWebGl),
Browser.Jk.forEach(function (contextCreatedCallback) {
contextCreatedCallback();
}),
Browser.Ah());
return renderingContext;
},
Tm: function () {},
xk: !1,
Vi: undefinedSentinel,
hi: undefinedSentinel,
requestFullscreen: function (lockPointer, resizeCanvas) {
function handleFullscreenChange() {
Browser.vi = !1;
var canvasParent = fullscreenCanvas.parentNode;
(document.fullscreenElement ||
document.mozFullScreenElement ||
document.msFullscreenElement ||
document.webkitFullscreenElement ||
document.webkitCurrentFullScreenElement) === canvasParent
? ((fullscreenCanvas.exitFullscreen = Browser.exitFullscreen),
Browser.Vi && fullscreenCanvas.requestPointerLock(),
(Browser.vi = !0),
Browser.hi ? Browser.wm() : Browser.Ji(fullscreenCanvas))
: (canvasParent.parentNode.insertBefore(fullscreenCanvas, canvasParent),
canvasParent.parentNode.removeChild(canvasParent),
Browser.hi ? Browser.xm() : Browser.Ji(fullscreenCanvas));
if (k.onFullScreen) k.onFullScreen(Browser.vi);
if (k.onFullscreen) k.onFullscreen(Browser.vi);
}
Browser.Vi = lockPointer;
Browser.hi = resizeCanvas;
"undefined" == typeof Browser.Vi && (Browser.Vi = !0);
"undefined" == typeof Browser.hi && (Browser.hi = !1);
var fullscreenCanvas = k.canvas;
Browser.xk ||
((Browser.xk = !0),
document.addEventListener("fullscreenchange", handleFullscreenChange, !1),
document.addEventListener("mozfullscreenchange", handleFullscreenChange, !1),
document.addEventListener("webkitfullscreenchange", handleFullscreenChange, !1),
document.addEventListener("MSFullscreenChange", handleFullscreenChange, !1));
var fullscreenContainer = document.createElement("div");
fullscreenCanvas.parentNode.insertBefore(fullscreenContainer, fullscreenCanvas);
fullscreenContainer.appendChild(fullscreenCanvas);
fullscreenContainer.requestFullscreen =
fullscreenContainer.requestFullscreen ||
fullscreenContainer.mozRequestFullScreen ||
fullscreenContainer.msRequestFullscreen ||
(fullscreenContainer.webkitRequestFullscreen
? () => fullscreenContainer.webkitRequestFullscreen(Element.ALLOW_KEYBOARD_INPUT)
: null) ||
(fullscreenContainer.webkitRequestFullScreen
? () => fullscreenContainer.webkitRequestFullScreen(Element.ALLOW_KEYBOARD_INPUT)
: null);
fullscreenContainer.requestFullscreen();
},
exitFullscreen: function () {
if (!Browser.vi) return !1;
(
document.exitFullscreen ||
document.cancelFullScreen ||
document.mozCancelFullScreen ||
document.msExitFullscreen ||
document.webkitCancelFullScreen ||
function () {}
).apply(document, []);
return !0;
},
ei: 0,
Gl: function (frameCallback) {
var currentTimeMs = Date.now();
if (0 === Browser.ei) Browser.ei = currentTimeMs + 1e3 / 60;
else for (; currentTimeMs + 2 >= Browser.ei;) Browser.ei += 1e3 / 60;
setTimeout(frameCallback, Math.max(Browser.ei - currentTimeMs, 0));
},
requestAnimationFrame: function (frameCallback) {
if ("function" == typeof requestAnimationFrame) requestAnimationFrame(frameCallback);
else {
var fallbackScheduler = Browser.Gl;
fallbackScheduler(frameCallback);
}
},
Cn: function (timeoutCallback) {
return safeSetTimeout(timeoutCallback);
},
Bn: function (frameCallback) {
return Browser.requestAnimationFrame(function () {
callUserCallback(frameCallback);
});
},
yj: function (mediaPath) {
return {
jpg: "image/jpeg",
jpeg: "image/jpeg",
png: "image/png",
bmp: "image/bmp",
ogg: "audio/ogg",
wav: "audio/wav",
mp3: "audio/mpeg"
}[mediaPath.substr(mediaPath.lastIndexOf(".") + 1)];
},
getUserMedia: function (mediaConstraints) {
window.getUserMedia ||
(window.getUserMedia = navigator.getUserMedia || navigator.mozGetUserMedia);
window.getUserMedia(mediaConstraints);
},
Ll: function (mouseEvent) {
return mouseEvent.movementX || mouseEvent.mozMovementX || mouseEvent.webkitMovementX || 0;
},
Ml: function (mouseEvent) {
return mouseEvent.movementY || mouseEvent.mozMovementY || mouseEvent.webkitMovementY || 0;
},
cn: function (wheelEvent) {
switch (wheelEvent.type) {
case "DOMMouseScroll":
var wheelDelta = wheelEvent.detail / 3;
break;
case "mousewheel":
wheelDelta = wheelEvent.wheelDelta / 120;
break;
case "wheel":
wheelDelta = wheelEvent.deltaY;
switch (wheelEvent.deltaMode) {
case 0:
wheelDelta /= 100;
break;
case 1:
wheelDelta /= 3;
break;
case 2:
wheelDelta *= 80;
break;
default:
throw "unrecognized mouse wheel delta mode: " + wheelEvent.deltaMode;
}
break;
default:
throw "unrecognized mouse wheel event: " + wheelEvent.type;
}
return wheelDelta;
},
bi: 0,
ci: 0,
Ai: 0,
Bi: 0,
touches: {},
Ik: {},
Mm: function (pointerEvent) {
if (Browser.Oj)
("mousemove" != pointerEvent.type && "mozMovementX" in pointerEvent
? (Browser.Ai = Browser.Bi = 0)
: ((Browser.Ai = Browser.Ll(pointerEvent)), (Browser.Bi = Browser.Ml(pointerEvent))),
"undefined" != typeof SDL
? ((Browser.bi = SDL.bi + Browser.Ai), (Browser.ci = SDL.ci + Browser.Bi))
: ((Browser.bi += Browser.Ai), (Browser.ci += Browser.Bi)));
else {
var boundsOrPoint = k.canvas.getBoundingClientRect(),
canvasWidth = k.canvas.width,
canvasHeight = k.canvas.height,
scrollOrTouchX = "undefined" != typeof window.scrollX ? window.scrollX : window.pageXOffset,
scrollOrTouchY = "undefined" != typeof window.scrollY ? window.scrollY : window.pageYOffset;
if ("touchstart" === pointerEvent.type || "touchend" === pointerEvent.type || "touchmove" === pointerEvent.type) {
var touchOrMouseX = pointerEvent.Gn;
if (touchOrMouseX !== undefinedSentinel)
if (
((scrollOrTouchX = touchOrMouseX.pageX - (scrollOrTouchX + boundsOrPoint.left)),
(scrollOrTouchY = touchOrMouseX.pageY - (scrollOrTouchY + boundsOrPoint.top)),
(scrollOrTouchX *= canvasWidth / boundsOrPoint.width),
(scrollOrTouchY *= canvasHeight / boundsOrPoint.height),
(boundsOrPoint = { x: scrollOrTouchX, y: scrollOrTouchY }),
"touchstart" === pointerEvent.type)
)
((Browser.Ik[touchOrMouseX.identifier] = boundsOrPoint), (Browser.touches[touchOrMouseX.identifier] = boundsOrPoint));
else if ("touchend" === pointerEvent.type || "touchmove" === pointerEvent.type)
((pointerEvent = Browser.touches[touchOrMouseX.identifier]) || (pointerEvent = boundsOrPoint),
(Browser.Ik[touchOrMouseX.identifier] = pointerEvent),
(Browser.touches[touchOrMouseX.identifier] = boundsOrPoint));
} else
((touchOrMouseX = pointerEvent.pageX - (scrollOrTouchX + boundsOrPoint.left)),
(pointerEvent = pointerEvent.pageY - (scrollOrTouchY + boundsOrPoint.top)),
(touchOrMouseX *= canvasWidth / boundsOrPoint.width),
(pointerEvent *= canvasHeight / boundsOrPoint.height),
(Browser.Ai = touchOrMouseX - Browser.bi),
(Browser.Bi = pointerEvent - Browser.ci),
(Browser.bi = touchOrMouseX),
(Browser.ci = pointerEvent));
}
},
sm: [],
ak: function () {
var canvas = k.canvas;
Browser.sm.forEach(function (listener) {
listener(canvas.width, canvas.height);
});
},
um: function (width, height, skipListeners) {
Browser.Ji(k.canvas, width, height);
skipListeners || Browser.ak();
},
Nn: 0,
Mn: 0,
wm: function () {
"undefined" != typeof SDL && (HEAP32[SDL.screen >> 2] = HEAPU32[SDL.screen >> 2] | 8388608);
Browser.Ji(k.canvas);
Browser.ak();
},
xm: function () {
"undefined" != typeof SDL && (HEAP32[SDL.screen >> 2] = HEAPU32[SDL.screen >> 2] & -8388609);
Browser.Ji(k.canvas);
Browser.ak();
},
Ji: function (canvas, nativeWidth, nativeHeight) {
nativeWidth && nativeHeight ? ((canvas.Jm = nativeWidth), (canvas.Sl = nativeHeight)) : ((nativeWidth = canvas.Jm), (nativeHeight = canvas.Sl));
var displayWidth = nativeWidth,
displayHeight = nativeHeight;
k.forcedAspectRatio &&
0 < k.forcedAspectRatio &&
(displayWidth / displayHeight < k.forcedAspectRatio
? (displayWidth = Math.round(displayHeight * k.forcedAspectRatio))
: (displayHeight = Math.round(displayWidth / k.forcedAspectRatio)));
if (
(document.fullscreenElement ||
document.mozFullScreenElement ||
document.msFullscreenElement ||
document.webkitFullscreenElement ||
document.webkitCurrentFullScreenElement) === canvas.parentNode &&
"undefined" != typeof screen
) {
var scale = Math.min(screen.width / displayWidth, screen.height / displayHeight);
displayWidth = Math.round(displayWidth * scale);
displayHeight = Math.round(displayHeight * scale);
}
Browser.hi
? (canvas.width != displayWidth && (canvas.width = displayWidth),
canvas.height != displayHeight && (canvas.height = displayHeight),
"undefined" != typeof canvas.style &&
(canvas.style.removeProperty("width"), canvas.style.removeProperty("height")))
: (canvas.width != nativeWidth && (canvas.width = nativeWidth),
canvas.height != nativeHeight && (canvas.height = nativeHeight),
"undefined" != typeof canvas.style &&
(displayWidth != nativeWidth || displayHeight != nativeHeight
? (canvas.style.setProperty("width", displayWidth + "px", "important"),
canvas.style.setProperty("height", displayHeight + "px", "important"))
: (canvas.style.removeProperty("width"), canvas.style.removeProperty("height"))));
}
},
EGL = {
errorCode: 12288,
sj: !1,
Xg: 0,
Pi: 0,
Oi: 0,
Wg: { alpha: !1, depth: !1, stencil: !1, antialias: !1 },
ii: {},
Mg: function (errorCode) {
EGL.errorCode = errorCode;
},
kl: function (displayOrAttribute, attributesPtr, configsOut, capacity, numConfigsOut) {
if (62e3 != displayOrAttribute) return (EGL.Mg(12296), 0);
if (attributesPtr)
for (;;) {
displayOrAttribute = HEAP32[attributesPtr >> 2];
if (12321 == displayOrAttribute) EGL.Wg.alpha = 0 < HEAP32[(attributesPtr + 4) >> 2];
else if (12325 == displayOrAttribute) EGL.Wg.depth = 0 < HEAP32[(attributesPtr + 4) >> 2];
else if (12326 == displayOrAttribute) EGL.Wg.stencil = 0 < HEAP32[(attributesPtr + 4) >> 2];
else if (12337 == displayOrAttribute) ((displayOrAttribute = HEAP32[(attributesPtr + 4) >> 2]), (EGL.Wg.antialias = 0 < displayOrAttribute));
else if (12338 == displayOrAttribute) ((displayOrAttribute = HEAP32[(attributesPtr + 4) >> 2]), (EGL.Wg.antialias = 1 == displayOrAttribute));
else if (12544 == displayOrAttribute) EGL.Wg.jn = 12547 != HEAP32[(attributesPtr + 4) >> 2];
else if (12344 == displayOrAttribute) break;
attributesPtr += 8;
}
if (!((configsOut && capacity) || numConfigsOut)) return (EGL.Mg(12300), 0);
numConfigsOut && (HEAP32[numConfigsOut >> 2] = 1);
configsOut && 0 < capacity && (HEAP32[configsOut >> 2] = 62002);
EGL.Mg(12288);
return 1;
}
},
GL = {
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
Jg: function (errorCode) {
GL.Ij || (GL.Ij = errorCode);
},
Yh: function (objects) {
for (var handle = GL.counter++, index = objects.length; index < handle; index++) objects[index] = null;
return handle;
},
Nl: function (shaderOrSource, count, stringsPtr, lengthsPtr) {
shaderOrSource = "";
for (var index = 0; index < count; ++index) {
var byteLength = lengthsPtr ? HEAP32[(lengthsPtr + 4 * index) >> 2] : -1;
shaderOrSource += UTF8ToString(HEAP32[(stringsPtr + 4 * index) >> 2], 0 > byteLength ? undefinedSentinel : byteLength);
}
return shaderOrSource;
},
pi: function (canvas, attributes) {
canvas.zk ||
((canvas.zk = canvas.getContext),
(canvas.getContext = function (contextType, optionsOrContext) {
optionsOrContext = canvas.zk(contextType, optionsOrContext);
return ("webgl" == contextType) == optionsOrContext instanceof WebGLRenderingContext ? optionsOrContext : null;
}));
var context = canvas.getContext("webgl2", attributes);
return context ? GL.mm(context, attributes) : 0;
},
mm: function (context, attributes) {
var handle = GL.Yh(GL.oh),
record = { dn: handle, attributes: attributes, version: attributes.Kj, Dh: context };
context.canvas && (context.canvas.mi = record);
GL.oh[handle] = record;
("undefined" == typeof attributes.rk || attributes.rk) && GL.Ul(record);
return handle;
},
xi: function (contextHandle) {
GL.Xg = GL.oh[contextHandle];
k.ph = GLctx = GL.Xg && GL.Xg.Dh;
return !(contextHandle && !GLctx);
},
getContext: function (contextHandle) {
return GL.oh[contextHandle];
},
Bl: function (contextHandle) {
GL.Xg === GL.oh[contextHandle] && (GL.Xg = null);
"object" == typeof JSEvents && JSEvents.pm(GL.oh[contextHandle].Dh.canvas);
GL.oh[contextHandle] && GL.oh[contextHandle].Dh.canvas && (GL.oh[contextHandle].Dh.canvas.mi = undefinedSentinel);
GL.oh[contextHandle] = null;
},
Ul: function (record) {
record || (record = GL.Xg);
if (!record.Vl) {
record.Vl = !0;
var context = record.Dh;
context.Um = context.getExtension("WEBGL_draw_instanced_base_vertex_base_instance");
context.ln = context.getExtension("WEBGL_multi_draw_instanced_base_vertex_base_instance");
2 <= record.version && (context.eh = context.getExtension("EXT_disjoint_timer_query_webgl2"));
if (2 > record.version || !context.eh) context.eh = context.getExtension("EXT_disjoint_timer_query");
context.rn = context.getExtension("WEBGL_multi_draw");
(context.getSupportedExtensions() || []).forEach(function (extension) {
extension.includes("lose_context") || extension.includes("debug") || context.getExtension(extension);
});
}
}
},
asmArgs = [],
JSEvents = {
Dj: 0,
om: function () {
for (var handlerIndex = JSEvents.jh.length - 1; 0 <= handlerIndex; --handlerIndex) JSEvents.kj(handlerIndex);
JSEvents.jh = [];
JSEvents.ih = [];
},
nm: function () {
JSEvents.qm || (exitCallbacks.push(JSEvents.om), (JSEvents.qm = !0));
},
ih: [],
pk: function (callback, precedence, args) {
function sameArguments(leftArgs, rightArgs) {
if (leftArgs.length != rightArgs.length) return !1;
for (var argIndex in leftArgs) if (leftArgs[argIndex] != rightArgs[argIndex]) return !1;
return !0;
}
for (var index in JSEvents.ih) {
var deferred = JSEvents.ih[index];
if (deferred.Yj == callback && sameArguments(deferred.ek, args)) return;
}
JSEvents.ih.push({ Yj: callback, Pk: precedence, ek: args });
JSEvents.ih.sort(function (leftCall, rightCall) {
return leftCall.Pk < rightCall.Pk;
});
},
Tk: function (callback) {
for (var index = 0; index < JSEvents.ih.length; ++index)
JSEvents.ih[index].Yj == callback && (JSEvents.ih.splice(index, 1), --index);
},
nj: function () {
return JSEvents.Dj && JSEvents.tl.oi;
},
Uk: function () {
if (JSEvents.nj())
for (var index = 0; index < JSEvents.ih.length; ++index) {
var deferred = JSEvents.ih[index];
JSEvents.ih.splice(index, 1);
--index;
deferred.Yj.apply(null, deferred.ek);
}
},
jh: [],
pm: function (target, eventType) {
for (var index = 0; index < JSEvents.jh.length; ++index)
JSEvents.jh[index].target != target || (eventType && eventType != JSEvents.jh[index].Yg) || JSEvents.kj(index--);
},
kj: function (handlerIndex) {
var handler = JSEvents.jh[handlerIndex];
handler.target.removeEventListener(handler.Yg, handler.El, handler.gh);
JSEvents.jh.splice(handlerIndex, 1);
},
mh: function (handler) {
function dispatchEventToHandler(domEvent) {
++JSEvents.Dj;
JSEvents.tl = handler;
JSEvents.Uk();
handler.kh(domEvent);
JSEvents.Uk();
--JSEvents.Dj;
}
if (handler.hh)
((handler.El = dispatchEventToHandler), handler.target.addEventListener(handler.Yg, dispatchEventToHandler, handler.gh), JSEvents.jh.push(handler), JSEvents.nm());
else
for (var index = 0; index < JSEvents.jh.length; ++index)
JSEvents.jh[index].target == handler.target && JSEvents.jh[index].Yg == handler.Yg && JSEvents.kj(index--);
},
Aj: function (target) {
return target
? target == window
? "#window"
: target == screen
? "#screen"
: target && target.nodeName
? target.nodeName
: ""
: "";
},
fullscreenEnabled: function () {
return document.fullscreenEnabled || document.webkitFullscreenEnabled;
}
},
currentFullscreenStrategy = {},
specialEventTargets = [0, document, window],
glArrayCache = [],
Fetch = {
bk: [],
dh: function (destination, value) {
HEAPU32[destination >> 2] = value;
HEAPU32[(destination + 4) >> 2] = (value / 4294967296) | 0;
},
openDatabase: function (name, version, onSuccess, onError) {
try {
var openRequest = indexedDB.open(name, version);
} catch (openError) {
return onError(openError);
}
openRequest.onupgradeneeded = (eventOrDatabase) => {
eventOrDatabase = eventOrDatabase.target.result;
eventOrDatabase.objectStoreNames.contains("FILES") && eventOrDatabase.deleteObjectStore("FILES");
eventOrDatabase.createObjectStore("FILES");
};
openRequest.onsuccess = (successEvent) => onSuccess(successEvent.target.result);
openRequest.onerror = (errorEvent) => onError(errorEvent);
},
Xj: function () {
Fetch.openDatabase(
"emscripten_filesystem",
1,
(database) => {
Fetch.ri = database;
removeRunDependency("library_fetch_init");
},
() => {
Fetch.ri = !1;
removeRunDependency("library_fetch_init");
}
);
("undefined" != typeof ENVIRONMENT_IS_FETCH_WORKER && ENVIRONMENT_IS_FETCH_WORKER) ||
addRunDependency("library_fetch_init");
}
},
powerPreferences = ["default", "low-power", "high-performance"],
ENV = {},
leapYearDays = [31, 29, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31],
regularYearDays = [31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31];
Object.defineProperties(FSNode.prototype, {
read: {
get: function () {
return 365 === (this.mode & 365);
},
set: function (readable) {
readable ? (this.mode |= 365) : (this.mode &= -366);
}
},
write: {
get: function () {
return 146 === (this.mode & 146);
},
set: function (writable) {
writable ? (this.mode |= 146) : (this.mode &= -147);
}
},
Zl: {
get: function () {
return FS.Zg(this.mode);
}
},
Gk: {
get: function () {
return FS.Si(this.mode);
}
}
});
FS.el = FSNode;
FS.Xj();
k.requestFullscreen = function (lockPointer, resizeCanvas) {
Browser.requestFullscreen(lockPointer, resizeCanvas);
};
k.requestAnimationFrame = function (callback) {
Browser.requestAnimationFrame(callback);
};
k.setCanvasSize = function (width, height, skipListeners) {
Browser.um(width, height, skipListeners);
};
k.pauseMainLoop = function () {
Browser.Kg.pause();
};
k.resumeMainLoop = function () {
Browser.Kg.resume();
};
k.getUserMedia = function () {
Browser.getUserMedia();
};
k.createContext = function (canvas, useWebGL, setInModule, attributes) {
return Browser.pi(canvas, useWebGL, setInModule, attributes);
};
for (var GLctx, arrayLength = 0; 32 > arrayLength; ++arrayLength)
glArrayCache.push(Array(arrayLength));
Fetch.Xj();
var wasmImports = {
M: function (fd, command, varargs) {
SYSCALLS.ki = varargs;
try {
var stream = SYSCALLS.$h(fd);
switch (command) {
case 0:
var argument = SYSCALLS.get();
return 0 > argument ? -28 : FS.kk(stream, argument).si;
case 1:
case 2:
return 0;
case 3:
return stream.flags;
case 4:
return ((argument = SYSCALLS.get()), (stream.flags |= argument), 0);
case 5:
return ((argument = SYSCALLS.get()), (HEAP16[(argument + 0) >> 1] = 2), 0);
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
} catch (fsError) {
if ("undefined" == typeof FS || !(fsError instanceof FS.Ig)) throw fsError;
return -fsError.rh;
}
},
Na: function (fd, operation, varargs) {
SYSCALLS.ki = varargs;
try {
var stream = SYSCALLS.$h(fd);
switch (operation) {
case 21509:
case 21505:
return stream.Tg ? 0 : -59;
case 21510:
case 21511:
case 21512:
case 21506:
case 21507:
case 21508:
return stream.Tg ? 0 : -59;
case 21519:
if (!stream.Tg) return -59;
var argument = SYSCALLS.get();
return (HEAP32[argument >> 2] = 0);
case 21520:
return stream.Tg ? -28 : -59;
case 21531:
return ((argument = SYSCALLS.get()), FS.Gj(stream, operation, argument));
case 21523:
return stream.Tg ? 0 : -59;
case 21524:
return stream.Tg ? 0 : -59;
default:
abortRuntime("bad ioctl syscall " + operation);
}
} catch (fsError) {
if ("undefined" == typeof FS || !(fsError instanceof FS.Ig)) throw fsError;
return -fsError.rh;
}
},
Pa: function (directoryFd, pathname, flags, varargs) {
SYSCALLS.ki = varargs;
try {
pathname = SYSCALLS.Ol(pathname);
pathname = SYSCALLS.il(directoryFd, pathname);
var mode = varargs ? SYSCALLS.get() : 0;
return FS.open(pathname, flags, mode).si;
} catch (fsError) {
if ("undefined" == typeof FS || !(fsError instanceof FS.Ig)) throw fsError;
return -fsError.rh;
}
},
N: function () {
return Date.now();
},
e: function (handle) {
delete Fetch.bk[handle - 1];
},
Qa: function () {
return !0;
},
b: function () {
abortRuntime("");
},
Da: function (api) {
if (12448 == api) return (EGL.Mg(12288), 1);
EGL.Mg(12300);
return 0;
},
Dc: function (display, attribs, configs, configCount, countOut) {
return EGL.kl(display, attribs, configs, configCount, countOut);
},
hc: function (display, config, sharedContext, attributes) {
if (62e3 != display) return (EGL.Mg(12296), 0);
for (display = 1; ;) {
config = HEAP32[attributes >> 2];
if (12440 == config) display = HEAP32[(attributes + 4) >> 2];
else if (12344 == config) break;
else return (EGL.Mg(12292), 0);
attributes += 8;
}
if (2 > display || 3 < display) return (EGL.Mg(12293), 0);
EGL.Wg.Kj = display - 1;
EGL.Wg.bm = 0;
EGL.context = GL.pi(k.canvas, EGL.Wg);
if (0 != EGL.context)
return (
EGL.Mg(12288),
GL.xi(EGL.context),
(k.Im = !0),
Browser.Jk.forEach(function (callback) {
callback();
}),
GL.xi(null),
62004
);
EGL.Mg(12297);
return 0;
},
Mb: function (display, config) {
if (62e3 != display) return (EGL.Mg(12296), 0);
if (62002 != config) return (EGL.Mg(12293), 0);
EGL.Mg(12288);
return 62006;
},
Yb: function (display, context) {
if (62e3 != display) return (EGL.Mg(12296), 0);
if (62004 != context) return (EGL.Mg(12294), 0);
GL.Bl(EGL.context);
EGL.Mg(12288);
EGL.Xg == context && (EGL.Xg = 0);
return 1;
},
Bb: function (display, surface) {
if (62e3 != display) return (EGL.Mg(12296), 0);
if (62006 != surface) return (EGL.Mg(12301), 1);
EGL.Pi == surface && (EGL.Pi = 0);
EGL.Oi == surface && (EGL.Oi = 0);
EGL.Mg(12288);
return 1;
},
sc: function (display, config, attribute, valueOut) {
if (62e3 != display) return (EGL.Mg(12296), 0);
if (62002 != config) return (EGL.Mg(12293), 0);
if (!valueOut) return (EGL.Mg(12300), 0);
EGL.Mg(12288);
switch (attribute) {
case 12320:
return ((HEAP32[valueOut >> 2] = EGL.Wg.alpha ? 32 : 24), 1);
case 12321:
return ((HEAP32[valueOut >> 2] = EGL.Wg.alpha ? 8 : 0), 1);
case 12322:
return ((HEAP32[valueOut >> 2] = 8), 1);
case 12323:
return ((HEAP32[valueOut >> 2] = 8), 1);
case 12324:
return ((HEAP32[valueOut >> 2] = 8), 1);
case 12325:
return ((HEAP32[valueOut >> 2] = EGL.Wg.depth ? 24 : 0), 1);
case 12326:
return ((HEAP32[valueOut >> 2] = EGL.Wg.stencil ? 8 : 0), 1);
case 12327:
return ((HEAP32[valueOut >> 2] = 12344), 1);
case 12328:
return ((HEAP32[valueOut >> 2] = 62002), 1);
case 12329:
return ((HEAP32[valueOut >> 2] = 0), 1);
case 12330:
return ((HEAP32[valueOut >> 2] = 4096), 1);
case 12331:
return ((HEAP32[valueOut >> 2] = 16777216), 1);
case 12332:
return ((HEAP32[valueOut >> 2] = 4096), 1);
case 12333:
return ((HEAP32[valueOut >> 2] = 0), 1);
case 12334:
return ((HEAP32[valueOut >> 2] = 0), 1);
case 12335:
return ((HEAP32[valueOut >> 2] = 12344), 1);
case 12337:
return ((HEAP32[valueOut >> 2] = EGL.Wg.antialias ? 4 : 0), 1);
case 12338:
return ((HEAP32[valueOut >> 2] = EGL.Wg.antialias ? 1 : 0), 1);
case 12339:
return ((HEAP32[valueOut >> 2] = 4), 1);
case 12340:
return ((HEAP32[valueOut >> 2] = 12344), 1);
case 12341:
case 12342:
case 12343:
return ((HEAP32[valueOut >> 2] = -1), 1);
case 12345:
case 12346:
return ((HEAP32[valueOut >> 2] = 0), 1);
case 12347:
return ((HEAP32[valueOut >> 2] = 0), 1);
case 12348:
return (HEAP32[valueOut >> 2] = 1);
case 12349:
case 12350:
return ((HEAP32[valueOut >> 2] = 0), 1);
case 12351:
return ((HEAP32[valueOut >> 2] = 12430), 1);
case 12352:
return ((HEAP32[valueOut >> 2] = 4), 1);
case 12354:
return ((HEAP32[valueOut >> 2] = 0), 1);
default:
return (EGL.Mg(12292), 0);
}
},
O: function () {
EGL.Mg(12288);
return 62e3;
},
Ba: function () {
return EGL.errorCode;
},
Zc: function (display, majorOut, minorOut) {
if (62e3 != display) return (EGL.Mg(12296), 0);
majorOut && (HEAP32[majorOut >> 2] = 1);
minorOut && (HEAP32[minorOut >> 2] = 4);
EGL.sj = !0;
EGL.Mg(12288);
return 1;
},
qb: function (display, drawSurface, readSurface, context) {
if (62e3 != display) return (EGL.Mg(12296), 0);
if (0 != context && 62004 != context) return (EGL.Mg(12294), 0);
if ((0 != readSurface && 62006 != readSurface) || (0 != drawSurface && 62006 != drawSurface))
return (EGL.Mg(12301), 0);
GL.xi(context ? EGL.context : null);
EGL.Xg = context;
EGL.Oi = drawSurface;
EGL.Pi = readSurface;
EGL.Mg(12288);
return 1;
},
Ca: function (display, key) {
if (62e3 != display) return (EGL.Mg(12296), 0);
EGL.Mg(12288);
if (EGL.ii[key]) return EGL.ii[key];
switch (key) {
case 12371:
display = allocateUTF8("Emscripten");
break;
case 12372:
display = allocateUTF8("1.4 Emscripten EGL");
break;
case 12373:
display = allocateUTF8("");
break;
case 12429:
display = allocateUTF8("OpenGL_ES");
break;
default:
return (EGL.Mg(12300), 0);
}
return (EGL.ii[key] = display);
},
fb: function () {
if (EGL.sj)
if (k.ph)
if (k.ph.isContextLost()) EGL.Mg(12302);
else return (EGL.Mg(12288), 1);
else EGL.Mg(12290);
else EGL.Mg(12289);
return 0;
},
Wa: function (display, interval) {
if (62e3 != display) return (EGL.Mg(12296), 0);
0 == interval ? setMainLoopTiming(0, 0) : setMainLoopTiming(1, interval);
EGL.Mg(12288);
return 1;
},
Oc: function (display) {
if (62e3 != display) return (EGL.Mg(12296), 0);
EGL.Xg = 0;
EGL.Pi = 0;
EGL.Oi = 0;
EGL.sj = !1;
EGL.Mg(12288);
return 1;
},
Fa: function () {
EGL.Mg(12288);
return 1;
},
Oa: function () {
EGL.Mg(12288);
return 1;
},
c: invokeAsmConst,
a: invokeAsmConst,
d: function (key, signatureOrArgs, argsPtr) {
signatureOrArgs = readAsmConstArgs(signatureOrArgs, argsPtr);
return asmConsts[key].apply(null, signatureOrArgs);
},
ta: function () {
if (!JSEvents.fullscreenEnabled()) return -1;
JSEvents.Tk(requestFullscreenNow);
var documentTarget = specialEventTargets[1];
if (documentTarget.exitFullscreen) documentTarget.fullscreenElement && documentTarget.exitFullscreen();
else if (documentTarget.webkitExitFullscreen) documentTarget.webkitFullscreenElement && documentTarget.webkitExitFullscreen();
else return -1;
return 0;
},
ya: function () {
JSEvents.Tk(requestPointerLockNow);
if (document.exitPointerLock) document.exitPointerLock();
else if (document.dm) document.dm();
else return -1;
return 0;
},
Le: function () {
throw "unwind";
},
h: function () {
return devicePixelRatio;
},
f: function (target, widthOut, heightOut) {
target = findEventTarget(target);
if (!target) return -4;
target = getBoundingClientRect(target);
HEAPF64[widthOut >> 3] = target.width;
HEAPF64[heightOut >> 3] = target.height;
return 0;
},
Wd: function (index, outPtr) {
if (0 > index || index >= JSEvents.Ui.length) return -5;
if (!JSEvents.Ui[index]) return -7;
fillGamepadEventData(outPtr, JSEvents.Ui[index]);
return 0;
},
m: getNow,
fe: function () {
return JSEvents.Ui.length;
},
za: function (widthOut, heightOut) {
HEAP32[widthOut >> 2] = screen.width;
HEAP32[heightOut >> 2] = screen.height;
},
X: function (unit) {
GLctx.activeTexture(unit);
},
W: function (program, shader) {
GLctx.attachShader(GL.Pg[program], GL.ah[shader]);
},
Lc: function (target, query) {
GLctx.beginQuery(target, GL.Vg[query]);
},
ma: function (target, query) {
GLctx.eh.beginQueryEXT(target, GL.Vg[query]);
},
qc: function (primitiveMode) {
GLctx.beginTransformFeedback(primitiveMode);
},
V: function (program, index, namePtr) {
GLctx.bindAttribLocation(GL.Pg[program], index, UTF8ToString(namePtr));
},
U: function (target, buffer) {
35051 == target ? (GLctx.rj = buffer) : 35052 == target && (GLctx.qh = buffer);
GLctx.bindBuffer(target, GL.Lh[buffer]);
},
nc: function (target, index, buffer) {
GLctx.bindBufferBase(target, index, GL.Lh[buffer]);
},
oc: function (target, index, buffer, offset, size) {
GLctx.bindBufferRange(target, index, GL.Lh[buffer], offset, size);
},
T: function (target, framebuffer) {
GLctx.bindFramebuffer(target, GL.ti[framebuffer]);
},
S: function (target, renderbuffer) {
GLctx.bindRenderbuffer(target, GL.gi[renderbuffer]);
},
pb: function (unit, sampler) {
GLctx.bindSampler(unit, GL.nh[sampler]);
},
R: function (target, texture) {
GLctx.bindTexture(target, GL.Th[texture]);
},
hb: function (target, id) {
GLctx.bindTransformFeedback(target, GL.Hi[id]);
},
wc: function (arrayId) {
GLctx.bindVertexArray(GL.yh[arrayId]);
},
da: function (arrayId) {
GLctx.bindVertexArray(GL.yh[arrayId]);
},
Q: function (red, green, blue, alpha) {
GLctx.blendColor(red, green, blue, alpha);
},
Lf: function (mode) {
GLctx.blendEquation(mode);
},
Kf: function (rgbMode, alphaMode) {
GLctx.blendEquationSeparate(rgbMode, alphaMode);
},
Jf: function (source, destination) {
GLctx.blendFunc(source, destination);
},
If: function (srcRGB, dstRGB, srcAlpha, dstAlpha) {
GLctx.blendFuncSeparate(srcRGB, dstRGB, srcAlpha, dstAlpha);
},
zc: function (srcX0, srcY0, srcX1, srcY1, dstX0, dstY0, dstX1, dstY1, mask, filter) {
GLctx.blitFramebuffer(srcX0, srcY0, srcX1, srcY1, dstX0, dstY0, dstX1, dstY1, mask, filter);
},
Hf: function (target, byteLength, dataPtr, usage) {
dataPtr && byteLength
? GLctx.bufferData(target, HEAPU8, usage, dataPtr, byteLength)
: GLctx.bufferData(target, byteLength, usage);
},
Gf: function (target, offset, byteLength, dataPtr) {
byteLength && GLctx.bufferSubData(target, offset, HEAPU8, dataPtr, byteLength);
},
Ff: function (target) {
return GLctx.checkFramebufferStatus(target);
},
Ef: function (mask) {
GLctx.clear(mask);
},
Qb: function (buffer, drawBuffer, depth, stencil) {
GLctx.clearBufferfi(buffer, drawBuffer, depth, stencil);
},
Rb: function (buffer, drawBuffer, valuesPtr) {
GLctx.clearBufferfv(buffer, drawBuffer, HEAPF32, valuesPtr >> 2);
},
Tb: function (buffer, drawBuffer, valuesPtr) {
GLctx.clearBufferiv(buffer, drawBuffer, HEAP32, valuesPtr >> 2);
},
Sb: function (buffer, drawBuffer, valuesPtr) {
GLctx.clearBufferuiv(buffer, drawBuffer, HEAPU32, valuesPtr >> 2);
},
Df: function (red, green, blue, alpha) {
GLctx.clearColor(red, green, blue, alpha);
},
Cf: function (depth) {
GLctx.clearDepth(depth);
},
Bf: function (stencil) {
GLctx.clearStencil(stencil);
},
zb: function (syncId, flags, timeoutLow, timeoutHigh) {
return GLctx.clientWaitSync(GL.Kh[syncId], flags, (timeoutLow >>> 0) + 4294967296 * timeoutHigh);
},
Af: function (red, green, blue, alpha) {
GLctx.colorMask(!!red, !!green, !!blue, !!alpha);
},
zf: function (shader) {
GLctx.compileShader(GL.ah[shader]);
},
yf: function (target, level, format, width, height, border, imageSize, dataPtr) {
GLctx.qh || !imageSize
? GLctx.compressedTexImage2D(target, level, format, width, height, border, imageSize, dataPtr)
: GLctx.compressedTexImage2D(
target,
level,
format,
width,
height,
border,
HEAPU8,
dataPtr,
imageSize
);
},
Rc: function (target, level, format, width, height, depth, border, imageSize, dataPtr) {
GLctx.qh
? GLctx.compressedTexImage3D(
target,
level,
format,
width,
height,
depth,
border,
imageSize,
dataPtr
)
: GLctx.compressedTexImage3D(
target,
level,
format,
width,
height,
depth,
border,
HEAPU8,
dataPtr,
imageSize
);
},
xf: function (target, level, x, y, width, height, format, imageSize, dataPtr) {
GLctx.qh || !imageSize
? GLctx.compressedTexSubImage2D(target, level, x, y, width, height, format, imageSize, dataPtr)
: GLctx.compressedTexSubImage2D(
target,
level,
x,
y,
width,
height,
format,
HEAPU8,
dataPtr,
imageSize
);
},
Qc: function (target, level, x, y, z, width, height, depth, format, imageSize, dataPtr) {
GLctx.qh
? GLctx.compressedTexSubImage3D(
target,
level,
x,
y,
z,
width,
height,
depth,
format,
imageSize,
dataPtr
)
: GLctx.compressedTexSubImage3D(
target,
level,
x,
y,
z,
width,
height,
depth,
format,
HEAPU8,
dataPtr,
imageSize
);
},
Ob: function (readTarget, writeTarget, readOffset, writeOffset, size) {
GLctx.copyBufferSubData(readTarget, writeTarget, readOffset, writeOffset, size);
},
wf: function (target, level, internalFormat, x, y, width, height, border) {
GLctx.copyTexImage2D(target, level, internalFormat, x, y, width, height, border);
},
vf: function (target, level, xOffset, yOffset, x, y, width, height) {
GLctx.copyTexSubImage2D(target, level, xOffset, yOffset, x, y, width, height);
},
Sc: function (target, level, xOffset, yOffset, zOffset, x, y, width, height) {
GLctx.copyTexSubImage3D(target, level, xOffset, yOffset, zOffset, x, y, width, height);
},
uf: function () {
var programId = GL.Yh(GL.Pg),
program = GLctx.createProgram();
program.name = programId;
program.Yi = program.Wi = program.Xi = 0;
program.$j = 1;
GL.Pg[programId] = program;
return programId;
},
tf: function (type) {
var shaderId = GL.Yh(GL.ah);
GL.ah[shaderId] = GLctx.createShader(type);
return shaderId;
},
sf: function (mode) {
GLctx.cullFace(mode);
},
qf: function (count, idsPtr) {
for (var index = 0; index < count; index++) {
var bufferId = HEAP32[(idsPtr + 4 * index) >> 2],
buffer = GL.Lh[bufferId];
buffer &&
(GLctx.deleteBuffer(buffer),
(buffer.name = 0),
(GL.Lh[bufferId] = null),
bufferId == GLctx.rj && (GLctx.rj = 0),
bufferId == GLctx.qh && (GLctx.qh = 0));
}
},
pf: function (count, idsPtr) {
for (var index = 0; index < count; ++index) {
var framebufferId = HEAP32[(idsPtr + 4 * index) >> 2],
framebuffer = GL.ti[framebufferId];
framebuffer && (GLctx.deleteFramebuffer(framebuffer), (framebuffer.name = 0), (GL.ti[framebufferId] = null));
}
},
of: function (program) {
if (program) {
var programObject = GL.Pg[program];
programObject ? (GLctx.deleteProgram(programObject), (programObject.name = 0), (GL.Pg[program] = null)) : GL.Jg(1281);
}
},
Nc: function (count, idsPtr) {
for (var index = 0; index < count; index++) {
var queryId = HEAP32[(idsPtr + 4 * index) >> 2],
query = GL.Vg[queryId];
query && (GLctx.deleteQuery(query), (GL.Vg[queryId] = null));
}
},
oa: function (count, idsPtr) {
for (var index = 0; index < count; index++) {
var queryId = HEAP32[(idsPtr + 4 * index) >> 2],
query = GL.Vg[queryId];
query && (GLctx.eh.deleteQueryEXT(query), (GL.Vg[queryId] = null));
}
},
nf: function (count, idsPtr) {
for (var index = 0; index < count; index++) {
var renderbufferId = HEAP32[(idsPtr + 4 * index) >> 2],
renderbuffer = GL.gi[renderbufferId];
renderbuffer && (GLctx.deleteRenderbuffer(renderbuffer), (renderbuffer.name = 0), (GL.gi[renderbufferId] = null));
}
},
sb: function (count, idsPtr) {
for (var index = 0; index < count; index++) {
var samplerId = HEAP32[(idsPtr + 4 * index) >> 2],
sampler = GL.nh[samplerId];
sampler && (GLctx.deleteSampler(sampler), (sampler.name = 0), (GL.nh[samplerId] = null));
}
},
mf: function (shader) {
if (shader) {
var shaderObject = GL.ah[shader];
shaderObject ? (GLctx.deleteShader(shaderObject), (GL.ah[shader] = null)) : GL.Jg(1281);
}
},
Ab: function (syncId) {
if (syncId) {
var syncObject = GL.Kh[syncId];
syncObject ? (GLctx.deleteSync(syncObject), (syncObject.name = 0), (GL.Kh[syncId] = null)) : GL.Jg(1281);
}
},
lf: function (count, idsPtr) {
for (var index = 0; index < count; index++) {
var textureId = HEAP32[(idsPtr + 4 * index) >> 2],
texture = GL.Th[textureId];
texture && (GLctx.deleteTexture(texture), (texture.name = 0), (GL.Th[textureId] = null));
}
},
gb: function (count, idsPtr) {
for (var index = 0; index < count; index++) {
var feedbackId = HEAP32[(idsPtr + 4 * index) >> 2],
feedback = GL.Hi[feedbackId];
feedback && (GLctx.deleteTransformFeedback(feedback), (feedback.name = 0), (GL.Hi[feedbackId] = null));
}
},
vc: function (count, idsPtr) {
for (var index = 0; index < count; index++) {
var vertexArrayId = HEAP32[(idsPtr + 4 * index) >> 2];
GLctx.deleteVertexArray(GL.yh[vertexArrayId]);
GL.yh[vertexArrayId] = null;
}
},
ca: function (count, idsPtr) {
for (var index = 0; index < count; index++) {
var vertexArrayId = HEAP32[(idsPtr + 4 * index) >> 2];
GLctx.deleteVertexArray(GL.yh[vertexArrayId]);
GL.yh[vertexArrayId] = null;
}
},
kf: function (func) {
GLctx.depthFunc(func);
},
jf: function (enabled) {
GLctx.depthMask(!!enabled);
},
hf: function (near, far) {
GLctx.depthRange(near, far);
},
gf: function (program, shader) {
GLctx.detachShader(GL.Pg[program], GL.ah[shader]);
},
ef: function (capability) {
GLctx.disable(capability);
},
df: function (index) {
GLctx.disableVertexAttribArray(index);
},
cf: function (mode, first, count) {
GLctx.drawArrays(mode, first, count);
},
Fb: function (mode, first, count, instanceCount) {
GLctx.drawArraysInstanced(mode, first, count, instanceCount);
},
_: function (mode, first, count, instanceCount) {
GLctx.drawArraysInstanced(mode, first, count, instanceCount);
},
ad: function (mode, first, count, instanceCount) {
GLctx.drawArraysInstanced(mode, first, count, instanceCount);
},
bd: function (mode, first, count, instanceCount) {
GLctx.drawArraysInstanced(mode, first, count, instanceCount);
},
Sa: function (mode, first, count, instanceCount) {
GLctx.drawArraysInstanced(mode, first, count, instanceCount);
},
Hc: function (count, buffersPtr) {
for (var buffers = glArrayCache[count], index = 0; index < count; index++) buffers[index] = HEAP32[(buffersPtr + 4 * index) >> 2];
GLctx.drawBuffers(buffers);
},
Xc: function (count, buffersPtr) {
for (var buffers = glArrayCache[count], index = 0; index < count; index++) buffers[index] = HEAP32[(buffersPtr + 4 * index) >> 2];
GLctx.drawBuffers(buffers);
},
$: function (count, buffersPtr) {
for (var buffers = glArrayCache[count], index = 0; index < count; index++) buffers[index] = HEAP32[(buffersPtr + 4 * index) >> 2];
GLctx.drawBuffers(buffers);
},
bf: function (mode, count, type, indices) {
GLctx.drawElements(mode, count, type, indices);
},
Eb: function (mode, count, type, indices, instanceCount) {
GLctx.drawElementsInstanced(mode, count, type, indices, instanceCount);
},
Z: function (mode, count, type, indices, instanceCount) {
GLctx.drawElementsInstanced(mode, count, type, indices, instanceCount);
},
Yc: function (mode, count, type, indices, instanceCount) {
GLctx.drawElementsInstanced(mode, count, type, indices, instanceCount);
},
_c: function (mode, count, type, indices, instanceCount) {
GLctx.drawElementsInstanced(mode, count, type, indices, instanceCount);
},
$c: function (mode, count, type, indices, instanceCount) {
GLctx.drawElementsInstanced(mode, count, type, indices, instanceCount);
},
Vc: function (mode, start, end, count, type, indices) {
GLctx.drawElements(mode, count, type, indices);
},
af: function (capability) {
GLctx.enable(capability);
},
$e: function (index) {
GLctx.enableVertexAttribArray(index);
},
Kc: function (target) {
GLctx.endQuery(target);
},
la: function (target) {
GLctx.eh.endQueryEXT(target);
},
pc: function () {
GLctx.endTransformFeedback();
},
Db: function (condition, flags) {
return (condition = GLctx.fenceSync(condition, flags))
? ((flags = GL.Yh(GL.Kh)), (condition.name = flags), (GL.Kh[flags] = condition), flags)
: 0;
},
_e: function () {
GLctx.finish();
},
Ze: function () {
GLctx.flush();
},
Ye: function (target, attachment, renderbufferTarget, renderbuffer) {
GLctx.framebufferRenderbuffer(target, attachment, renderbufferTarget, GL.gi[renderbuffer]);
},
Xe: function (target, attachment, textureTarget, texture, level) {
GLctx.framebufferTexture2D(target, attachment, textureTarget, GL.Th[texture], level);
},
xc: function (target, attachment, texture, level, layer) {
GLctx.framebufferTextureLayer(target, attachment, GL.Th[texture], level, layer);
},
Ve: function (mode) {
GLctx.frontFace(mode);
},
Ue: function (count, idsOut) {
glGenerateObjects(count, idsOut, "createBuffer", GL.Lh);
},
Se: function (count, idsOut) {
glGenerateObjects(count, idsOut, "createFramebuffer", GL.ti);
},
Pc: function (count, idsOut) {
glGenerateObjects(count, idsOut, "createQuery", GL.Vg);
},
pa: function (count, idsOut) {
for (var index = 0; index < count; index++) {
var query = GLctx.eh.createQueryEXT();
if (!query) {
for (GL.Jg(1282); index < count;) HEAP32[(idsOut + 4 * index++) >> 2] = 0;
break;
}
var queryId = GL.Yh(GL.Vg);
query.name = queryId;
GL.Vg[queryId] = query;
HEAP32[(idsOut + 4 * index) >> 2] = queryId;
}
},
Re: function (count, idsOut) {
glGenerateObjects(count, idsOut, "createRenderbuffer", GL.gi);
},
tb: function (count, idsOut) {
glGenerateObjects(count, idsOut, "createSampler", GL.nh);
},
Qe: function (count, idsOut) {
glGenerateObjects(count, idsOut, "createTexture", GL.Th);
},
eb: function (count, idsOut) {
glGenerateObjects(count, idsOut, "createTransformFeedback", GL.Hi);
},
uc: function (count, idsOut) {
glGenerateObjects(count, idsOut, "createVertexArray", GL.yh);
},
ba: function (count, idsOut) {
glGenerateObjects(count, idsOut, "createVertexArray", GL.yh);
},
Te: function (target) {
GLctx.generateMipmap(target);
},
Pe: function (program, index, maxBytes, lengthOut, sizeOut, typeOut, nameOut) {
glGetActiveInfo("getActiveAttrib", program, index, maxBytes, lengthOut, sizeOut, typeOut, nameOut);
},
Oe: function (program, index, maxBytes, lengthOut, sizeOut, typeOut, nameOut) {
glGetActiveInfo(
"getActiveUniform",
program,
index,
maxBytes,
lengthOut,
sizeOut,
typeOut,
nameOut
);
},
Hb: function (program, blockIndex, maxBytes, lengthOut, nameOut) {
program = GL.Pg[program];
if ((program = GLctx.getActiveUniformBlockName(program, blockIndex)))
nameOut && 0 < maxBytes
? ((maxBytes = stringToUTF8(program, nameOut, maxBytes)),
lengthOut && (HEAP32[lengthOut >> 2] = maxBytes))
: lengthOut && (HEAP32[lengthOut >> 2] = 0);
},
Ib: function (program, blockIndex, pname, outPtr) {
if (outPtr)
if (((program = GL.Pg[program]), 35393 == pname))
((pname = GLctx.getActiveUniformBlockName(program, blockIndex)),
(HEAP32[outPtr >> 2] = pname.length + 1));
else {
if (
((program = GLctx.getActiveUniformBlockParameter(program, blockIndex, pname)),
null !== program)
)
if (35395 == pname)
for (pname = 0; pname < program.length; pname++)
HEAP32[(outPtr + 4 * pname) >> 2] = program[pname];
else HEAP32[outPtr >> 2] = program;
}
else GL.Jg(1281);
},
Kb: function (program, count, indicesPtr, pname, outPtr) {
if (outPtr)
if (0 < count && 0 == indicesPtr) GL.Jg(1281);
else {
program = GL.Pg[program];
for (var indices = [], index = 0; index < count; index++) indices.push(HEAP32[(indicesPtr + 4 * index) >> 2]);
if ((program = GLctx.getActiveUniforms(program, indices, pname)))
for (count = program.length, index = 0; index < count; index++)
HEAP32[(outPtr + 4 * index) >> 2] = program[index];
}
else GL.Jg(1281);
},
Ne: function (program, maxCount, countOut, shadersOut) {
program = GLctx.getAttachedShaders(GL.Pg[program]);
var count = program.length;
count > maxCount && (count = maxCount);
HEAP32[countOut >> 2] = count;
for (maxCount = 0; maxCount < count; ++maxCount)
HEAP32[(shadersOut + 4 * maxCount) >> 2] = GL.ah.indexOf(program[maxCount]);
},
Me: function (program, namePtr) {
return GLctx.getAttribLocation(GL.Pg[program], UTF8ToString(namePtr));
},
Ke: function (pname, outPtr) {
glGetParameter(pname, outPtr, 4);
},
ub: function (target, pname, outPtr) {
outPtr ? writeI64(outPtr, GLctx.getBufferParameter(target, pname)) : GL.Jg(1281);
},
Je: function (target, pname, outPtr) {
outPtr ? (HEAP32[outPtr >> 2] = GLctx.getBufferParameter(target, pname)) : GL.Jg(1281);
},
Ie: function () {
var errorCode = GLctx.getError() || GL.Ij;
GL.Ij = 0;
return errorCode;
},
He: function (pname, outPtr) {
glGetParameter(pname, outPtr, 2);
},
bc: function (program, namePtr) {
return GLctx.getFragDataLocation(GL.Pg[program], UTF8ToString(namePtr));
},
Ge: function (target, attachment, pname, outPtr) {
target = GLctx.getFramebufferAttachmentParameter(target, attachment, pname);
if (target instanceof WebGLRenderbuffer || target instanceof WebGLTexture)
target = target.name | 0;
HEAP32[outPtr >> 2] = target;
},
vb: function (target, index, outPtr) {
glGetIndexedParameter(target, index, outPtr, 1);
},
xb: function (pname, outPtr) {
glGetParameter(pname, outPtr, 1);
},
rc: function (target, index, outPtr) {
glGetIndexedParameter(target, index, outPtr, 0);
},
Fe: function (pname, outPtr) {
glGetParameter(pname, outPtr, 0);
},
Ua: function (target, internalFormat, pname, count, outPtr) {
if (0 > count) GL.Jg(1281);
else if (outPtr) {
if (
((target = GLctx.getInternalformatParameter(target, internalFormat, pname)), null !== target)
)
for (
internalFormat = 0;
internalFormat < target.length && internalFormat < count;
++internalFormat
)
HEAP32[(outPtr + 4 * internalFormat) >> 2] = target[internalFormat];
} else GL.Jg(1281);
},
ab: function () {
GL.Jg(1282);
},
De: function (program, maxBytes, lengthOut, logOut) {
program = GLctx.getProgramInfoLog(GL.Pg[program]);
null === program && (program = "(unknown error)");
maxBytes = 0 < maxBytes && logOut ? stringToUTF8(program, logOut, maxBytes) : 0;
lengthOut && (HEAP32[lengthOut >> 2] = maxBytes);
},
Ee: function (program, pname, outPtr) {
if (outPtr)
if (program >= GL.counter) GL.Jg(1281);
else if (((program = GL.Pg[program]), 35716 == pname))
((program = GLctx.getProgramInfoLog(program)),
null === program && (program = "(unknown error)"),
(HEAP32[outPtr >> 2] = program.length + 1));
else if (35719 == pname) {
if (!program.Yi)
for (pname = 0; pname < GLctx.getProgramParameter(program, 35718); ++pname)
program.Yi = Math.max(program.Yi, GLctx.getActiveUniform(program, pname).name.length + 1);
HEAP32[outPtr >> 2] = program.Yi;
} else if (35722 == pname) {
if (!program.Wi)
for (pname = 0; pname < GLctx.getProgramParameter(program, 35721); ++pname)
program.Wi = Math.max(program.Wi, GLctx.getActiveAttrib(program, pname).name.length + 1);
HEAP32[outPtr >> 2] = program.Wi;
} else if (35381 == pname) {
if (!program.Xi)
for (pname = 0; pname < GLctx.getProgramParameter(program, 35382); ++pname)
program.Xi = Math.max(
program.Xi,
GLctx.getActiveUniformBlockName(program, pname).length + 1
);
HEAP32[outPtr >> 2] = program.Xi;
} else HEAP32[outPtr >> 2] = GLctx.getProgramParameter(program, pname);
else GL.Jg(1281);
},
fa: function (query, pname, outPtr) {
outPtr
? ((query = GL.Vg[query]),
(pname =
2 > GL.Xg.version
? GLctx.eh.getQueryObjectEXT(query, pname)
: GLctx.getQueryParameter(query, pname)),
writeI64(outPtr, "boolean" == typeof pname ? (pname ? 1 : 0) : pname))
: GL.Jg(1281);
},
ha: function (query, pname, outPtr) {
outPtr
? ((query = GLctx.eh.getQueryObjectEXT(GL.Vg[query], pname)),
(HEAP32[outPtr >> 2] = "boolean" == typeof query ? (query ? 1 : 0) : query))
: GL.Jg(1281);
},
ea: function (query, pname, outPtr) {
outPtr
? ((query = GL.Vg[query]),
(pname =
2 > GL.Xg.version
? GLctx.eh.getQueryObjectEXT(query, pname)
: GLctx.getQueryParameter(query, pname)),
writeI64(outPtr, "boolean" == typeof pname ? (pname ? 1 : 0) : pname))
: GL.Jg(1281);
},
Ic: function (query, pname, outPtr) {
outPtr
? ((query = GLctx.getQueryParameter(GL.Vg[query], pname)),
(HEAP32[outPtr >> 2] = "boolean" == typeof query ? (query ? 1 : 0) : query))
: GL.Jg(1281);
},
ga: function (query, pname, outPtr) {
outPtr
? ((query = GLctx.eh.getQueryObjectEXT(GL.Vg[query], pname)),
(HEAP32[outPtr >> 2] = "boolean" == typeof query ? (query ? 1 : 0) : query))
: GL.Jg(1281);
},
Jc: function (target, pname, outPtr) {
outPtr ? (HEAP32[outPtr >> 2] = GLctx.getQuery(target, pname)) : GL.Jg(1281);
},
ja: function (target, pname, outPtr) {
outPtr ? (HEAP32[outPtr >> 2] = GLctx.eh.getQueryEXT(target, pname)) : GL.Jg(1281);
},
Ce: function (target, pname, outPtr) {
outPtr ? (HEAP32[outPtr >> 2] = GLctx.getRenderbufferParameter(target, pname)) : GL.Jg(1281);
},
jb: function (sampler, pname, outPtr) {
outPtr ? (HEAPF32[outPtr >> 2] = GLctx.getSamplerParameter(GL.nh[sampler], pname)) : GL.Jg(1281);
},
kb: function (sampler, pname, outPtr) {
outPtr ? (HEAP32[outPtr >> 2] = GLctx.getSamplerParameter(GL.nh[sampler], pname)) : GL.Jg(1281);
},
Ae: function (shader, maxBytes, lengthOut, logOut) {
shader = GLctx.getShaderInfoLog(GL.ah[shader]);
null === shader && (shader = "(unknown error)");
maxBytes = 0 < maxBytes && logOut ? stringToUTF8(shader, logOut, maxBytes) : 0;
lengthOut && (HEAP32[lengthOut >> 2] = maxBytes);
},
ze: function (shaderType, precisionType, rangeOut, precisionOut) {
shaderType = GLctx.getShaderPrecisionFormat(shaderType, precisionType);
HEAP32[rangeOut >> 2] = shaderType.rangeMin;
HEAP32[(rangeOut + 4) >> 2] = shaderType.rangeMax;
HEAP32[precisionOut >> 2] = shaderType.precision;
},
ye: function (shader, maxBytes, lengthOut, sourceOut) {
if ((shader = GLctx.getShaderSource(GL.ah[shader])))
((maxBytes = 0 < maxBytes && sourceOut ? stringToUTF8(shader, sourceOut, maxBytes) : 0),
lengthOut && (HEAP32[lengthOut >> 2] = maxBytes));
},
Be: function (shader, pname, outPtr) {
outPtr
? 35716 == pname
? ((shader = GLctx.getShaderInfoLog(GL.ah[shader])),
null === shader && (shader = "(unknown error)"),
(HEAP32[outPtr >> 2] = shader ? shader.length + 1 : 0))
: 35720 == pname
? ((shader = GLctx.getShaderSource(GL.ah[shader])),
(HEAP32[outPtr >> 2] = shader ? shader.length + 1 : 0))
: (HEAP32[outPtr >> 2] = GLctx.getShaderParameter(GL.ah[shader], pname))
: GL.Jg(1281);
},
xe: function (pname) {
var valueOrPtr = GL.ii[pname];
if (!valueOrPtr) {
switch (pname) {
case 7939:
valueOrPtr = GLctx.getSupportedExtensions() || [];
valueOrPtr = valueOrPtr.concat(
valueOrPtr.map(function (extension) {
return "GL_" + extension;
})
);
valueOrPtr = glAllocateString(valueOrPtr.join(" "));
break;
case 7936:
case 7937:
case 37445:
case 37446:
(valueOrPtr = GLctx.getParameter(pname)) || GL.Jg(1280);
valueOrPtr = valueOrPtr && glAllocateString(valueOrPtr);
break;
case 7938:
valueOrPtr = glAllocateString("OpenGL ES 3.0 (" + GLctx.getParameter(7938) + ")");
break;
case 35724:
valueOrPtr = GLctx.getParameter(35724);
var versionMatch = valueOrPtr.match(/^WebGL GLSL ES ([0-9]\.[0-9][0-9]?)(?:$| .*)/);
null !== versionMatch &&
(3 == versionMatch[1].length && (versionMatch[1] += "0"), (valueOrPtr = "OpenGL ES GLSL ES " + versionMatch[1] + " (" + valueOrPtr + ")"));
valueOrPtr = glAllocateString(valueOrPtr);
break;
default:
GL.Jg(1280);
}
GL.ii[pname] = valueOrPtr;
}
return valueOrPtr;
},
Pb: function (pname, index) {
if (2 > GL.Xg.version) return (GL.Jg(1282), 0);
var extensions = GL.Vk[pname];
if (extensions) return 0 > index || index >= extensions.length ? (GL.Jg(1281), 0) : extensions[index];
switch (pname) {
case 7939:
return (
(extensions = GLctx.getSupportedExtensions() || []),
(extensions = extensions.concat(
extensions.map(function (extension) {
return "GL_" + extension;
})
)),
(extensions = extensions.map(function (extension) {
return glAllocateString(extension);
})),
(extensions = GL.Vk[pname] = extensions),
0 > index || index >= extensions.length ? (GL.Jg(1281), 0) : extensions[index]
);
default:
return (GL.Jg(1280), 0);
}
},
wb: function (syncId, pname, count, lengthOut, valuesOut) {
0 > count
? GL.Jg(1281)
: valuesOut
? ((syncId = GLctx.getSyncParameter(GL.Kh[syncId], pname)),
null !== syncId &&
((HEAP32[valuesOut >> 2] = syncId), lengthOut && (HEAP32[lengthOut >> 2] = 1)))
: GL.Jg(1281);
},
we: function (target, pname, outPtr) {
outPtr ? (HEAPF32[outPtr >> 2] = GLctx.getTexParameter(target, pname)) : GL.Jg(1281);
},
ve: function (target, pname, outPtr) {
outPtr ? (HEAP32[outPtr >> 2] = GLctx.getTexParameter(target, pname)) : GL.Jg(1281);
},
lc: function (program, index, maxBytes, lengthOut, sizeOut, typeOut, nameOut) {
program = GL.Pg[program];
if ((program = GLctx.getTransformFeedbackVarying(program, index)))
(nameOut && 0 < maxBytes
? ((maxBytes = stringToUTF8(program.name, nameOut, maxBytes)),
lengthOut && (HEAP32[lengthOut >> 2] = maxBytes))
: lengthOut && (HEAP32[lengthOut >> 2] = 0),
sizeOut && (HEAP32[sizeOut >> 2] = program.size),
typeOut && (HEAP32[typeOut >> 2] = program.type));
},
Jb: function (program, namePtr) {
return GLctx.getUniformBlockIndex(GL.Pg[program], UTF8ToString(namePtr));
},
Lb: function (program, count, namesPtr, indicesOut) {
if (indicesOut)
if (0 < count && (0 == namesPtr || 0 == indicesOut)) GL.Jg(1281);
else {
program = GL.Pg[program];
for (var uniformNames = [], index = 0; index < count; index++) uniformNames.push(UTF8ToString(HEAP32[(namesPtr + 4 * index) >> 2]));
if ((program = GLctx.getUniformIndices(program, uniformNames)))
for (count = program.length, index = 0; index < count; index++)
HEAP32[(indicesOut + 4 * index) >> 2] = program[index];
}
else GL.Jg(1281);
},
se: function (program, namePtr) {
namePtr = UTF8ToString(namePtr);
if ((program = GL.Pg[program])) {
prepareUniformLocations(program);
var locations = program.Ii,
elementOrLocation = 0,
nameOrRange = namePtr,
suffixOffset = uniformSuffixOffset(namePtr);
0 < suffixOffset && ((elementOrLocation = parseInt(namePtr.slice(suffixOffset + 1)) >>> 0), (nameOrRange = namePtr.slice(0, suffixOffset)));
if (
(nameOrRange = program.bl[nameOrRange]) &&
elementOrLocation < nameOrRange[0] &&
((elementOrLocation += nameOrRange[1]), (locations[elementOrLocation] = locations[elementOrLocation] || GLctx.getUniformLocation(program, namePtr)))
)
return elementOrLocation;
} else GL.Jg(1281);
return -1;
},
ue: function (program, locationId, outPtr) {
glGetUniform(program, locationId, outPtr, 2);
},
te: function (program, locationId, outPtr) {
glGetUniform(program, locationId, outPtr, 0);
},
cc: function (program, locationId, outPtr) {
glGetUniform(program, locationId, outPtr, 0);
},
jc: function (index, pname, outPtr) {
glGetVertexAttrib(index, pname, outPtr, 0);
},
ic: function (index, pname, outPtr) {
glGetVertexAttrib(index, pname, outPtr, 0);
},
oe: function (index, pname, outPtr) {
outPtr ? (HEAP32[outPtr >> 2] = GLctx.getVertexAttribOffset(index, pname)) : GL.Jg(1281);
},
re: function (index, pname, outPtr) {
glGetVertexAttrib(index, pname, outPtr, 2);
},
pe: function (index, pname, outPtr) {
glGetVertexAttrib(index, pname, outPtr, 5);
},
ne: function (target, mode) {
GLctx.hint(target, mode);
},
Za: function (target, count, attachmentsPtr) {
for (var attachments = glArrayCache[count], index = 0; index < count; index++)
attachments[index] = HEAP32[(attachmentsPtr + 4 * index) >> 2];
GLctx.invalidateFramebuffer(target, attachments);
},
Ya: function (target, count, attachmentsPtr, x, y, width, height) {
for (var attachments = glArrayCache[count], index = 0; index < count; index++)
attachments[index] = HEAP32[(attachmentsPtr + 4 * index) >> 2];
GLctx.invalidateSubFramebuffer(target, attachments, x, y, width, height);
},
me: function (objectId) {
return (objectId = GL.Lh[objectId]) ? GLctx.isBuffer(objectId) : 0;
},
le: function (capability) {
return GLctx.isEnabled(capability);
},
ke: function (objectId) {
return (objectId = GL.ti[objectId]) ? GLctx.isFramebuffer(objectId) : 0;
},
je: function (objectId) {
return (objectId = GL.Pg[objectId]) ? GLctx.isProgram(objectId) : 0;
},
Mc: function (objectId) {
return (objectId = GL.Vg[objectId]) ? GLctx.isQuery(objectId) : 0;
},
na: function (objectId) {
return (objectId = GL.Vg[objectId]) ? GLctx.eh.isQueryEXT(objectId) : 0;
},
ie: function (objectId) {
return (objectId = GL.gi[objectId]) ? GLctx.isRenderbuffer(objectId) : 0;
},
rb: function (objectId) {
return (objectId = GL.nh[objectId]) ? GLctx.isSampler(objectId) : 0;
},
he: function (objectId) {
return (objectId = GL.ah[objectId]) ? GLctx.isShader(objectId) : 0;
},
Cb: function (objectId) {
return GLctx.isSync(GL.Kh[objectId]);
},
ge: function (objectId) {
return (objectId = GL.Th[objectId]) ? GLctx.isTexture(objectId) : 0;
},
db: function (objectId) {
return GLctx.isTransformFeedback(GL.Hi[objectId]);
},
tc: function (objectId) {
return (objectId = GL.yh[objectId]) ? GLctx.isVertexArray(objectId) : 0;
},
aa: function (objectId) {
return (objectId = GL.yh[objectId]) ? GLctx.isVertexArray(objectId) : 0;
},
ee: function (width) {
GLctx.lineWidth(width);
},
de: function (program) {
program = GL.Pg[program];
GLctx.linkProgram(program);
program.Ii = 0;
program.bl = {};
},
cb: function () {
GLctx.pauseTransformFeedback();
},
ce: function (pname, value) {
3317 == pname && (GL.Gm = value);
GLctx.pixelStorei(pname, value);
},
be: function (factor, units) {
GLctx.polygonOffset(factor, units);
},
$a: function () {
GL.Jg(1280);
},
_a: function () {
GL.Jg(1280);
},
ka: function (query, target) {
GLctx.eh.queryCounterEXT(GL.Vg[query], target);
},
Wc: function (source) {
GLctx.readBuffer(source);
},
ae: function (x, y, width, height, format, type, outPtr) {
if (GLctx.rj) GLctx.readPixels(x, y, width, height, format, type, outPtr);
else {
var pixelHeap = heapForGLType(type);
GLctx.readPixels(x, y, width, height, format, type, pixelHeap, outPtr >> heapElementShift(pixelHeap));
}
},
$d: function () {},
_d: function (target, internalFormat, width, height) {
GLctx.renderbufferStorage(target, internalFormat, width, height);
},
yc: function (target, samples, internalFormat, width, height) {
GLctx.renderbufferStorageMultisample(target, samples, internalFormat, width, height);
},
bb: function () {
GLctx.resumeTransformFeedback();
},
Zd: function (value, invert) {
GLctx.sampleCoverage(value, !!invert);
},
mb: function (sampler, pname, value) {
GLctx.samplerParameterf(GL.nh[sampler], pname, value);
},
lb: function (sampler, pname, valuesPtr) {
GLctx.samplerParameterf(GL.nh[sampler], pname, HEAPF32[valuesPtr >> 2]);
},
ob: function (sampler, pname, value) {
GLctx.samplerParameteri(GL.nh[sampler], pname, value);
},
nb: function (sampler, pname, valuesPtr) {
GLctx.samplerParameteri(GL.nh[sampler], pname, HEAP32[valuesPtr >> 2]);
},
Yd: function (x, y, width, height) {
GLctx.scissor(x, y, width, height);
},
Xd: function () {
GL.Jg(1280);
},
Vd: function (shader, count, stringsPtr, lengthsPtr) {
count = GL.Nl(shader, count, stringsPtr, lengthsPtr);
GLctx.shaderSource(GL.ah[shader], count);
},
Ud: function (func, reference, mask) {
GLctx.stencilFunc(func, reference, mask);
},
Td: function (face, func, reference, mask) {
GLctx.stencilFuncSeparate(face, func, reference, mask);
},
Sd: function (mask) {
GLctx.stencilMask(mask);
},
Rd: function (face, mask) {
GLctx.stencilMaskSeparate(face, mask);
},
Qd: function (fail, depthFail, pass) {
GLctx.stencilOp(fail, depthFail, pass);
},
Pd: function (face, fail, depthFail, pass) {
GLctx.stencilOpSeparate(face, fail, depthFail, pass);
},
Od: function (target, level, internalFormat, width, height, border, format, type, dataPtr) {
if (GLctx.qh)
GLctx.texImage2D(target, level, internalFormat, width, height, border, format, type, dataPtr);
else if (dataPtr) {
var pixelHeap = heapForGLType(type);
GLctx.texImage2D(
target,
level,
internalFormat,
width,
height,
border,
format,
type,
pixelHeap,
dataPtr >> heapElementShift(pixelHeap)
);
} else GLctx.texImage2D(target, level, internalFormat, width, height, border, format, type, null);
},
Uc: function (target, level, internalFormat, width, height, depth, border, format, type, dataPtr) {
if (GLctx.qh)
GLctx.texImage3D(
target,
level,
internalFormat,
width,
height,
depth,
border,
format,
type,
dataPtr
);
else if (dataPtr) {
var pixelHeap = heapForGLType(type);
GLctx.texImage3D(
target,
level,
internalFormat,
width,
height,
depth,
border,
format,
type,
pixelHeap,
dataPtr >> heapElementShift(pixelHeap)
);
} else
GLctx.texImage3D(
target,
level,
internalFormat,
width,
height,
depth,
border,
format,
type,
null
);
},
Nd: function (target, pname, value) {
GLctx.texParameterf(target, pname, value);
},
Md: function (target, pname, valuesPtr) {
GLctx.texParameterf(target, pname, HEAPF32[valuesPtr >> 2]);
},
Ld: function (target, pname, value) {
GLctx.texParameteri(target, pname, value);
},
Kd: function (target, pname, valuesPtr) {
GLctx.texParameteri(target, pname, HEAP32[valuesPtr >> 2]);
},
Xa: function (target, levels, internalFormat, width, height) {
GLctx.texStorage2D(target, levels, internalFormat, width, height);
},
Va: function (target, levels, internalFormat, width, height, depth) {
GLctx.texStorage3D(target, levels, internalFormat, width, height, depth);
},
Jd: function (target, level, x, y, width, height, format, type, dataPtr) {
if (GLctx.qh) GLctx.texSubImage2D(target, level, x, y, width, height, format, type, dataPtr);
else if (dataPtr) {
var pixelHeap = heapForGLType(type);
GLctx.texSubImage2D(
target,
level,
x,
y,
width,
height,
format,
type,
pixelHeap,
dataPtr >> heapElementShift(pixelHeap)
);
} else GLctx.texSubImage2D(target, level, x, y, width, height, format, type, null);
},
Tc: function (target, level, x, y, z, width, height, depth, format, type, dataPtr) {
if (GLctx.qh)
GLctx.texSubImage3D(target, level, x, y, z, width, height, depth, format, type, dataPtr);
else if (dataPtr) {
var pixelHeap = heapForGLType(type);
GLctx.texSubImage3D(
target,
level,
x,
y,
z,
width,
height,
depth,
format,
type,
pixelHeap,
dataPtr >> heapElementShift(pixelHeap)
);
} else GLctx.texSubImage3D(target, level, x, y, z, width, height, depth, format, type, null);
},
mc: function (program, count, namesPtr, mode) {
program = GL.Pg[program];
for (var varyingNames = [], index = 0; index < count; index++) varyingNames.push(UTF8ToString(HEAP32[(namesPtr + 4 * index) >> 2]));
GLctx.transformFeedbackVaryings(program, varyingNames, mode);
},
Id: function (locationId, xValue) {
GLctx.uniform1f(resolveUniformLocation(locationId), xValue);
},
Hd: function (locationId, count, valuesPtr) {
count && GLctx.uniform1fv(resolveUniformLocation(locationId), HEAPF32, valuesPtr >> 2, count);
},
Gd: function (locationId, xValue) {
GLctx.uniform1i(resolveUniformLocation(locationId), xValue);
},
Fd: function (locationId, count, valuesPtr) {
count && GLctx.uniform1iv(resolveUniformLocation(locationId), HEAP32, valuesPtr >> 2, count);
},
ac: function (locationId, xValue) {
GLctx.uniform1ui(resolveUniformLocation(locationId), xValue);
},
Xb: function (locationId, count, valuesPtr) {
count && GLctx.uniform1uiv(resolveUniformLocation(locationId), HEAPU32, valuesPtr >> 2, count);
},
Ed: function (locationId, xValue, yValue) {
GLctx.uniform2f(resolveUniformLocation(locationId), xValue, yValue);
},
Dd: function (locationId, count, valuesPtr) {
count && GLctx.uniform2fv(resolveUniformLocation(locationId), HEAPF32, valuesPtr >> 2, 2 * count);
},
Cd: function (locationId, xValue, yValue) {
GLctx.uniform2i(resolveUniformLocation(locationId), xValue, yValue);
},
Bd: function (locationId, count, valuesPtr) {
count && GLctx.uniform2iv(resolveUniformLocation(locationId), HEAP32, valuesPtr >> 2, 2 * count);
},
$b: function (locationId, xValue, yValue) {
GLctx.uniform2ui(resolveUniformLocation(locationId), xValue, yValue);
},
Wb: function (locationId, count, valuesPtr) {
count && GLctx.uniform2uiv(resolveUniformLocation(locationId), HEAPU32, valuesPtr >> 2, 2 * count);
},
Ad: function (locationId, xValue, yValue, zValue) {
GLctx.uniform3f(resolveUniformLocation(locationId), xValue, yValue, zValue);
},
zd: function (locationId, count, valuesPtr) {
count && GLctx.uniform3fv(resolveUniformLocation(locationId), HEAPF32, valuesPtr >> 2, 3 * count);
},
yd: function (locationId, xValue, yValue, zValue) {
GLctx.uniform3i(resolveUniformLocation(locationId), xValue, yValue, zValue);
},
xd: function (locationId, count, valuesPtr) {
count && GLctx.uniform3iv(resolveUniformLocation(locationId), HEAP32, valuesPtr >> 2, 3 * count);
},
_b: function (locationId, xValue, yValue, zValue) {
GLctx.uniform3ui(resolveUniformLocation(locationId), xValue, yValue, zValue);
},
Vb: function (locationId, count, valuesPtr) {
count && GLctx.uniform3uiv(resolveUniformLocation(locationId), HEAPU32, valuesPtr >> 2, 3 * count);
},
wd: function (locationId, xValue, yValue, zValue, wValue) {
GLctx.uniform4f(resolveUniformLocation(locationId), xValue, yValue, zValue, wValue);
},
vd: function (locationId, count, valuesPtr) {
count && GLctx.uniform4fv(resolveUniformLocation(locationId), HEAPF32, valuesPtr >> 2, 4 * count);
},
ud: function (locationId, xValue, yValue, zValue, wValue) {
GLctx.uniform4i(resolveUniformLocation(locationId), xValue, yValue, zValue, wValue);
},
td: function (locationId, count, valuesPtr) {
count && GLctx.uniform4iv(resolveUniformLocation(locationId), HEAP32, valuesPtr >> 2, 4 * count);
},
Zb: function (locationId, xValue, yValue, zValue, wValue) {
GLctx.uniform4ui(resolveUniformLocation(locationId), xValue, yValue, zValue, wValue);
},
Ub: function (locationId, count, valuesPtr) {
count && GLctx.uniform4uiv(resolveUniformLocation(locationId), HEAPU32, valuesPtr >> 2, 4 * count);
},
Gb: function (program, blockIndex, binding) {
program = GL.Pg[program];
GLctx.uniformBlockBinding(program, blockIndex, binding);
},
sd: function (locationId, count, transpose, valuesPtr) {
count &&
GLctx.uniformMatrix2fv(
resolveUniformLocation(locationId),
!!transpose,
HEAPF32,
valuesPtr >> 2,
4 * count
);
},
Gc: function (locationId, count, transpose, valuesPtr) {
count &&
GLctx.uniformMatrix2x3fv(
resolveUniformLocation(locationId),
!!transpose,
HEAPF32,
valuesPtr >> 2,
6 * count
);
},
Ec: function (locationId, count, transpose, valuesPtr) {
count &&
GLctx.uniformMatrix2x4fv(
resolveUniformLocation(locationId),
!!transpose,
HEAPF32,
valuesPtr >> 2,
8 * count
);
},
rd: function (locationId, count, transpose, valuesPtr) {
count &&
GLctx.uniformMatrix3fv(
resolveUniformLocation(locationId),
!!transpose,
HEAPF32,
valuesPtr >> 2,
9 * count
);
},
Fc: function (locationId, count, transpose, valuesPtr) {
count &&
GLctx.uniformMatrix3x2fv(
resolveUniformLocation(locationId),
!!transpose,
HEAPF32,
valuesPtr >> 2,
6 * count
);
},
Bc: function (locationId, count, transpose, valuesPtr) {
count &&
GLctx.uniformMatrix3x4fv(
resolveUniformLocation(locationId),
!!transpose,
HEAPF32,
valuesPtr >> 2,
12 * count
);
},
qd: function (locationId, count, transpose, valuesPtr) {
count &&
GLctx.uniformMatrix4fv(
resolveUniformLocation(locationId),
!!transpose,
HEAPF32,
valuesPtr >> 2,
16 * count
);
},
Cc: function (locationId, count, transpose, valuesPtr) {
count &&
GLctx.uniformMatrix4x2fv(
resolveUniformLocation(locationId),
!!transpose,
HEAPF32,
valuesPtr >> 2,
8 * count
);
},
Ac: function (locationId, count, transpose, valuesPtr) {
count &&
GLctx.uniformMatrix4x3fv(
resolveUniformLocation(locationId),
!!transpose,
HEAPF32,
valuesPtr >> 2,
12 * count
);
},
pd: function (program) {
program = GL.Pg[program];
GLctx.useProgram(program);
GLctx.ul = program;
},
od: function (program) {
GLctx.validateProgram(GL.Pg[program]);
},
nd: function (index, xValue) {
GLctx.vertexAttrib1f(index, xValue);
},
md: function (index, valuesPtr) {
GLctx.vertexAttrib1f(index, HEAPF32[valuesPtr >> 2]);
},
ld: function (index, xValue, yValue) {
GLctx.vertexAttrib2f(index, xValue, yValue);
},
kd: function (index, valuesPtr) {
GLctx.vertexAttrib2f(index, HEAPF32[valuesPtr >> 2], HEAPF32[(valuesPtr + 4) >> 2]);
},
jd: function (index, xValue, yValue, zValue) {
GLctx.vertexAttrib3f(index, xValue, yValue, zValue);
},
id: function (index, valuesPtr) {
GLctx.vertexAttrib3f(
index,
HEAPF32[valuesPtr >> 2],
HEAPF32[(valuesPtr + 4) >> 2],
HEAPF32[(valuesPtr + 8) >> 2]
);
},
hd: function (index, xValue, yValue, zValue, wValue) {
GLctx.vertexAttrib4f(index, xValue, yValue, zValue, wValue);
},
gd: function (index, valuesPtr) {
GLctx.vertexAttrib4f(
index,
HEAPF32[valuesPtr >> 2],
HEAPF32[(valuesPtr + 4) >> 2],
HEAPF32[(valuesPtr + 8) >> 2],
HEAPF32[(valuesPtr + 12) >> 2]
);
},
ib: function (index, divisor) {
GLctx.vertexAttribDivisor(index, divisor);
},
Y: function (index, divisor) {
GLctx.vertexAttribDivisor(index, divisor);
},
cd: function (index, divisor) {
GLctx.vertexAttribDivisor(index, divisor);
},
dd: function (index, divisor) {
GLctx.vertexAttribDivisor(index, divisor);
},
Ta: function (index, divisor) {
GLctx.vertexAttribDivisor(index, divisor);
},
gc: function (index, xValue, yValue, zValue, wValue) {
GLctx.vertexAttribI4i(index, xValue, yValue, zValue, wValue);
},
ec: function (index, valuesPtr) {
GLctx.vertexAttribI4i(
index,
HEAP32[valuesPtr >> 2],
HEAP32[(valuesPtr + 4) >> 2],
HEAP32[(valuesPtr + 8) >> 2],
HEAP32[(valuesPtr + 12) >> 2]
);
},
fc: function (index, xValue, yValue, zValue, wValue) {
GLctx.vertexAttribI4ui(index, xValue, yValue, zValue, wValue);
},
dc: function (index, valuesPtr) {
GLctx.vertexAttribI4ui(
index,
HEAPU32[valuesPtr >> 2],
HEAPU32[(valuesPtr + 4) >> 2],
HEAPU32[(valuesPtr + 8) >> 2],
HEAPU32[(valuesPtr + 12) >> 2]
);
},
kc: function (index, size, type, stride, ptr) {
GLctx.vertexAttribIPointer(index, size, type, stride, ptr);
},
fd: function (index, size, type, normalized, stride, ptr) {
GLctx.vertexAttribPointer(index, size, type, !!normalized, stride, ptr);
},
ed: function (x, y, width, height) {
GLctx.viewport(x, y, width, height);
},
yb: function (syncId, flags, timeoutLow, timeoutHigh) {
GLctx.waitSync(GL.Kh[syncId], flags, (timeoutLow >>> 0) + 4294967296 * timeoutHigh);
},
n: function () {
return 0;
},
ra: function () {
return !0;
},
Ka: function (destination, sourcePtr, byteLength) {
HEAPU8.copyWithin(destination, sourcePtr, sourcePtr + byteLength);
},
ua: function (target, defer, strategyPtr) {
return requestFullscreenStrategy(target, {
Vj: HEAP32[strategyPtr >> 2],
oj: HEAP32[(strategyPtr + 4) >> 2],
Il: HEAP32[(strategyPtr + 8) >> 2],
Al: defer,
Mi: HEAP32[(strategyPtr + 12) >> 2],
gk: HEAP32[(strategyPtr + 16) >> 2]
});
},
J: function (target, defer) {
target = findEventTarget(target);
return target
? target.requestPointerLock || target.bj
? JSEvents.nj()
? requestPointerLockNow(target)
: defer
? (JSEvents.pk(requestPointerLockNow, 2, [target]), 1)
: -2
: -1
: -4;
},
l: function (requestedSize) {
requestedSize = requestedSize >>> 0;
var maxHeapSize = 268435456;
if (!wasmMemory || requestedSize > maxHeapSize) return !1;
var oldSize = HEAPU8.length;
if (requestedSize <= oldSize) return !0;
var pageSize = 65536;
var targetSize = Math.min(maxHeapSize, Math.max(requestedSize, Math.ceil(oldSize * 1.5)));
var pages = Math.ceil((targetSize - oldSize) / pageSize);
try {
wasmMemory.grow(pages);
updateMemoryViews();
return !0;
} catch (growError) {
var minPages = Math.ceil((requestedSize - oldSize) / pageSize);
if (minPages > 0 && minPages < pages) {
try {
wasmMemory.grow(minPages);
updateMemoryViews();
return !0;
} catch (minGrowError) {}
}
return !1;
}
},
We: function () {},
qe: function () {
return (JSEvents.Ui = navigator.getGamepads
? navigator.getGamepads()
: navigator.webkitGetGamepads
? navigator.webkitGetGamepads()
: null)
? 0
: -1;
},
p: function (userData, callbackPtr, targetThread) {
if ("undefined" == typeof onbeforeunload) return -1;
if (1 !== targetThread) return -5;
registerBeforeUnloadEvent(2, userData, !0, callbackPtr, 28, "beforeunload");
return 0;
},
B: function (target, userData, useCapture, callbackPtr, targetThread) {
registerFocusEvent(target, userData, useCapture, callbackPtr, 12, "blur", targetThread);
return 0;
},
g: setCanvasElementSize,
k: function (target, width, height) {
target = findEventTarget(target);
if (!target) return -4;
target.style.width = width + "px";
target.style.height = height + "px";
return 0;
},
C: function (target, userData, useCapture, callbackPtr, targetThread) {
registerFocusEvent(target, userData, useCapture, callbackPtr, 13, "focus", targetThread);
return 0;
},
s: function (target, userData, useCapture, callbackPtr, targetThread) {
if (!JSEvents.fullscreenEnabled()) return -1;
target = findEventTarget(target);
if (!target) return -4;
registerFullscreenEvent(
target,
userData,
useCapture,
callbackPtr,
19,
"fullscreenchange",
targetThread
);
registerFullscreenEvent(
target,
userData,
useCapture,
callbackPtr,
19,
"webkitfullscreenchange",
targetThread
);
return 0;
},
j: function (userData, useCapture, callbackPtr, targetThread) {
if (!navigator.getGamepads && !navigator.webkitGetGamepads) return -1;
registerGamepadEvent(2, userData, useCapture, callbackPtr, 26, "gamepadconnected", targetThread);
return 0;
},
i: function (userData, useCapture, callbackPtr, targetThread) {
if (!navigator.getGamepads && !navigator.webkitGetGamepads) return -1;
registerGamepadEvent(
2,
userData,
useCapture,
callbackPtr,
27,
"gamepaddisconnected",
targetThread
);
return 0;
},
v: function (target, userData, useCapture, callbackPtr, targetThread) {
registerKeyboardEvent(target, userData, useCapture, callbackPtr, 2, "keydown", targetThread);
return 0;
},
t: function (target, userData, useCapture, callbackPtr, targetThread) {
registerKeyboardEvent(target, userData, useCapture, callbackPtr, 1, "keypress", targetThread);
return 0;
},
u: function (target, userData, useCapture, callbackPtr, targetThread) {
registerKeyboardEvent(target, userData, useCapture, callbackPtr, 3, "keyup", targetThread);
return 0;
},
ff: function (callbackPtr, fps, simulateInfiniteLoop) {
callbackPtr = getWasmTableEntry(callbackPtr);
setMainLoop(callbackPtr, fps, simulateInfiniteLoop);
},
H: function (target, userData, useCapture, callbackPtr, targetThread) {
registerMouseEvent(target, userData, useCapture, callbackPtr, 5, "mousedown", targetThread);
return 0;
},
F: function (target, userData, useCapture, callbackPtr, targetThread) {
registerMouseEvent(target, userData, useCapture, callbackPtr, 33, "mouseenter", targetThread);
return 0;
},
E: function (target, userData, useCapture, callbackPtr, targetThread) {
registerMouseEvent(target, userData, useCapture, callbackPtr, 34, "mouseleave", targetThread);
return 0;
},
I: function (target, userData, useCapture, callbackPtr, targetThread) {
registerMouseEvent(target, userData, useCapture, callbackPtr, 8, "mousemove", targetThread);
return 0;
},
G: function (target, userData, useCapture, callbackPtr, targetThread) {
registerMouseEvent(target, userData, useCapture, callbackPtr, 6, "mouseup", targetThread);
return 0;
},
w: function (target, userData, useCapture, callbackPtr, targetThread) {
if (
!document ||
!document.body ||
!(document.body.requestPointerLock || document.body.pn || document.body.Ln || document.body.bj)
)
return -1;
target = findEventTarget(target);
if (!target) return -4;
registerPointerLockEvent(
target,
userData,
useCapture,
callbackPtr,
20,
"pointerlockchange",
targetThread
);
registerPointerLockEvent(
target,
userData,
useCapture,
callbackPtr,
20,
"mozpointerlockchange",
targetThread
);
registerPointerLockEvent(
target,
userData,
useCapture,
callbackPtr,
20,
"webkitpointerlockchange",
targetThread
);
registerPointerLockEvent(
target,
userData,
useCapture,
callbackPtr,
20,
"mspointerlockchange",
targetThread
);
return 0;
},
r: function (target, userData, useCapture, callbackPtr, targetThread) {
registerUIEvent(target, userData, useCapture, callbackPtr, 10, "resize", targetThread);
return 0;
},
x: function (target, userData, useCapture, callbackPtr, targetThread) {
registerTouchEvent(target, userData, useCapture, callbackPtr, 25, "touchcancel", targetThread);
return 0;
},
z: function (target, userData, useCapture, callbackPtr, targetThread) {
registerTouchEvent(target, userData, useCapture, callbackPtr, 23, "touchend", targetThread);
return 0;
},
y: function (target, userData, useCapture, callbackPtr, targetThread) {
registerTouchEvent(target, userData, useCapture, callbackPtr, 24, "touchmove", targetThread);
return 0;
},
A: function (target, userData, useCapture, callbackPtr, targetThread) {
registerTouchEvent(target, userData, useCapture, callbackPtr, 22, "touchstart", targetThread);
return 0;
},
q: function (userData, useCapture, callbackPtr, targetThread) {
registerVisibilityEvent(
specialEventTargets[1],
userData,
useCapture,
callbackPtr,
21,
"visibilitychange",
targetThread
);
return 0;
},
D: function (target, userData, useCapture, callbackPtr, targetThread) {
target = findEventTarget(target);
return "undefined" != typeof target.onwheel
? (registerWheelEvent(target, userData, useCapture, callbackPtr, 9, "wheel", targetThread), 0)
: -1;
},
va: function (titlePtr) {
setWindowTitle(UTF8ToString(titlePtr));
},
qa: function (fetchPtr, onSuccess, onError, onProgress, onReadyStateChange) {
function invokeCallback(callback) {
synchronous ? callback() : callUserCallback(callback);
}
var attributesPtr = fetchPtr + 112,
methodOrDataPtr = UTF8ToString(attributesPtr),
successPtr = HEAPU32[(attributesPtr + 36) >> 2],
errorPtr = HEAPU32[(attributesPtr + 40) >> 2],
progressPtr = HEAPU32[(attributesPtr + 44) >> 2],
stateChangePtr = HEAPU32[(attributesPtr + 48) >> 2],
flagsOrFetch = HEAPU32[(attributesPtr + 52) >> 2],
persistFile = !!(flagsOrFetch & 4),
cacheOnly = !!(flagsOrFetch & 32),
replaceCached = !!(flagsOrFetch & 16),
synchronous = !!(flagsOrFetch & 64),
reportSuccess = (resultPtr) => {
invokeCallback(() => {
successPtr ? getWasmTableEntry(successPtr)(resultPtr) : onSuccess && onSuccess(resultPtr);
});
},
reportProgress = (resultPtr) => {
invokeCallback(() => {
progressPtr ? getWasmTableEntry(progressPtr)(resultPtr) : onProgress && onProgress(resultPtr);
});
},
reportError = (resultPtr) => {
invokeCallback(() => {
errorPtr ? getWasmTableEntry(errorPtr)(resultPtr) : onError && onError(resultPtr);
});
},
reportState = (resultPtr) => {
invokeCallback(() => {
stateChangePtr ? getWasmTableEntry(stateChangePtr)(resultPtr) : onReadyStateChange && onReadyStateChange(resultPtr);
});
};
flagsOrFetch = (requestPtr) => {
fetchXHR(requestPtr, reportSuccess, reportError, reportProgress, reportState);
};
var cacheAndReport = (requestPtr, xhr) => {
cacheFetchResult(
Fetch.ri,
requestPtr,
xhr.response,
(resultPtr) => {
invokeCallback(() => {
successPtr ? getWasmTableEntry(successPtr)(resultPtr) : onSuccess && onSuccess(resultPtr);
});
},
(resultPtr) => {
invokeCallback(() => {
successPtr ? getWasmTableEntry(successPtr)(resultPtr) : onSuccess && onSuccess(resultPtr);
});
}
);
},
fetchAndCache = (requestPtr) => {
fetchXHR(requestPtr, cacheAndReport, reportError, reportProgress, reportState);
};
if ("EM_IDB_STORE" === methodOrDataPtr)
((methodOrDataPtr = HEAPU32[(attributesPtr + 84) >> 2]),
cacheFetchResult(Fetch.ri, fetchPtr, HEAPU8.slice(methodOrDataPtr, methodOrDataPtr + HEAPU32[(attributesPtr + 88) >> 2]), reportSuccess, reportError));
else if ("EM_IDB_DELETE" === methodOrDataPtr) deleteCachedFetch(Fetch.ri, fetchPtr, reportSuccess, reportError);
else if (replaceCached) {
if (cacheOnly) return 0;
fetchXHR(fetchPtr, persistFile ? cacheAndReport : reportSuccess, reportError, reportProgress, reportState);
} else loadCachedFetch(Fetch.ri, fetchPtr, reportSuccess, cacheOnly ? reportError : persistFile ? fetchAndCache : flagsOrFetch);
return fetchPtr;
},
xa: function (target, attributes) {
attributes >>= 2;
attributes = {
alpha: !!HEAP32[attributes + 0],
depth: !!HEAP32[attributes + 1],
stencil: !!HEAP32[attributes + 2],
antialias: !!HEAP32[attributes + 3],
premultipliedAlpha: !!HEAP32[attributes + 4],
preserveDrawingBuffer: !!HEAP32[attributes + 5],
powerPreference: powerPreferences[HEAP32[attributes + 6]],
failIfMajorPerformanceCaveat: !!HEAP32[attributes + 7],
Kj: HEAP32[attributes + 8],
bm: HEAP32[attributes + 9],
rk: HEAP32[attributes + 10],
Fl: HEAP32[attributes + 11],
wn: HEAP32[attributes + 12],
An: HEAP32[attributes + 13]
};
target = findEventTarget(target);
return !target || attributes.Fl ? 0 : GL.pi(target, attributes);
},
Aa: function (attributes) {
attributes >>= 2;
for (var wordIndex = 0; 14 > wordIndex; ++wordIndex) HEAP32[attributes + wordIndex] = 0;
HEAP32[attributes + 0] =
HEAP32[attributes + 1] =
HEAP32[attributes + 3] =
HEAP32[attributes + 4] =
HEAP32[attributes + 8] =
HEAP32[attributes + 10] =
1;
},
wa: function (context) {
return GL.xi(context) ? 0 : -5;
},
Ia: function (environPtr, bufferPtr) {
var byteOffset = 0;
getEnvStrings().forEach(function (entry, indexOrPtr) {
var startOrIndex = bufferPtr + byteOffset;
indexOrPtr = HEAPU32[(environPtr + 4 * indexOrPtr) >> 2] = startOrIndex;
for (startOrIndex = 0; startOrIndex < entry.length; ++startOrIndex) HEAP8[indexOrPtr++ >> 0] = entry.charCodeAt(startOrIndex);
HEAP8[indexOrPtr >> 0] = 0;
byteOffset += entry.length + 1;
});
return 0;
},
Ja: function (countOut, sizeOut) {
var entries = getEnvStrings();
HEAPU32[countOut >> 2] = entries.length;
var totalBytes = 0;
entries.forEach(function (entry) {
totalBytes += entry.length + 1;
});
HEAPU32[sizeOut >> 2] = totalBytes;
return 0;
},
Nb: exitRuntime,
L: function (fd) {
try {
var stream = SYSCALLS.$h(fd);
FS.close(stream);
return 0;
} catch (fsError) {
if ("undefined" == typeof FS || !(fsError instanceof FS.Ig)) throw fsError;
return fsError.rh;
}
},
Ma: function (fd, iov, iovCount, bytesReadOut) {
try {
a: {
var stream = SYSCALLS.$h(fd);
fd = iov;
for (var index = (iov = 0); index < iovCount; index++) {
var bufferPtr = HEAPU32[fd >> 2],
length = HEAPU32[(fd + 4) >> 2];
fd += 8;
var bytesRead = FS.read(stream, HEAP8, bufferPtr, length, void 0);
if (0 > bytesRead) {
var result = -1;
break a;
}
iov += bytesRead;
if (bytesRead < length) break;
}
result = iov;
}
HEAP32[bytesReadOut >> 2] = result;
return 0;
} catch (fsError) {
if ("undefined" == typeof FS || !(fsError instanceof FS.Ig)) throw fsError;
return fsError.rh;
}
},
Ea: function (fd, offsetLow, offsetHigh, whence, positionOut) {
try {
offsetLow =
(offsetHigh + 2097152) >>> 0 < 4194305 - !!offsetLow
? (offsetLow >>> 0) + 4294967296 * offsetHigh
: NaN;
if (isNaN(offsetLow)) return 61;
var stream = SYSCALLS.$h(fd);
FS.uh(stream, offsetLow, whence);
i64Pair = [
stream.position >>> 0,
((i64Scratch = stream.position),
1 <= +Math.abs(i64Scratch)
? 0 < i64Scratch
? (Math.min(+Math.floor(i64Scratch / 4294967296), 4294967295) | 0) >>> 0
: ~~+Math.ceil((i64Scratch - +(~~i64Scratch >>> 0)) / 4294967296) >>> 0
: 0)
];
HEAP32[positionOut >> 2] = i64Pair[0];
HEAP32[(positionOut + 4) >> 2] = i64Pair[1];
stream.Bj && 0 === offsetLow && 0 === whence && (stream.Bj = null);
return 0;
} catch (fsError) {
if ("undefined" == typeof FS || !(fsError instanceof FS.Ig)) throw fsError;
return fsError.rh;
}
},
La: function (fd, iov, iovCount, bytesWrittenOut) {
try {
a: {
var stream = SYSCALLS.$h(fd);
fd = iov;
for (var index = (iov = 0); index < iovCount; index++) {
var bufferPtr = HEAPU32[fd >> 2],
length = HEAPU32[(fd + 4) >> 2];
fd += 8;
var bytesWritten = FS.write(stream, HEAP8, bufferPtr, length, void 0);
if (0 > bytesWritten) {
var result = -1;
break a;
}
iov += bytesWritten;
}
result = iov;
}
HEAPU32[bytesWrittenOut >> 2] = result;
return 0;
} catch (fsError) {
if ("undefined" == typeof FS || !(fsError instanceof FS.Ig)) throw fsError;
return fsError.rh;
}
},
Ga: randomGet,
rf: function (mask) {
GLctx.clear(mask);
},
ia: function (red, green, blue, alpha) {
GLctx.clearColor(red, green, blue, alpha);
},
Mf: function (depth) {
GLctx.clearDepth(depth);
},
o: function (stencil) {
GLctx.clearStencil(stencil);
},
P: function (enabled) {
GLctx.depthMask(!!enabled);
},
sa: function (x, y, width, height) {
GLctx.viewport(x, y, width, height);
},
Ra: procExit,
K: function () {},
Ha: function (destination, maxSize, formatPtr, timePtr) {
return strftime(destination, maxSize, formatPtr, timePtr);
}
};
function updateMemoryViews() {
var buffer = wasmMemory.buffer;
memoryBuffer = buffer;
k.HEAP8 = HEAP8 = new Int8Array(buffer);
k.HEAP16 = HEAP16 = new Int16Array(buffer);
k.HEAP32 = HEAP32 = new Int32Array(buffer);
k.HEAPU8 = HEAPU8 = new Uint8Array(buffer);
k.HEAPU16 = HEAPU16 = new Uint16Array(buffer);
k.HEAPU32 = HEAPU32 = new Uint32Array(buffer);
k.HEAPF32 = HEAPF32 = new Float32Array(buffer);
k.HEAPF64 = HEAPF64 = new Float64Array(buffer);
}
(function () {
function receiveInstance(instanceOrBuffer) {
k.asm = instanceOrBuffer.exports;
wasmMemory = k.asm.Nf;
updateMemoryViews();
wasmTable = k.asm.yg;
initCallbacks.unshift(k.asm.Of);
removeRunDependency("wasm-instantiate");
}
function receiveResult(result) {
receiveInstance(result.instance);
}
function instantiateArrayBuffer(onReady) {
return getBinaryPromise()
.then(function (wasmBytes) {
return WebAssembly.instantiate(wasmBytes, importObject);
})
.then(function (result) {
return result;
})
.then(onReady, function (instantiateError) {
printErr("failed to asynchronously prepare wasm: " + instantiateError);
abortRuntime(instantiateError);
});
}
var importObject = { a: wasmImports };
addRunDependency("wasm-instantiate");
if (k.instantiateWasm)
try {
return k.instantiateWasm(importObject, receiveInstance);
} catch (callbackError) {
return (printErr("Module.instantiateWasm callback failed with error: " + callbackError), !1);
}
(function () {
return wasmBinary ||
"function" != typeof WebAssembly.instantiateStreaming ||
isDataURI(wasmBinaryFile) ||
"function" != typeof fetch
? instantiateArrayBuffer(receiveResult)
: fetch(wasmBinaryFile, { credentials: "same-origin" }).then(function (response) {
return WebAssembly.instantiateStreaming(response, importObject).then(receiveResult, function (streamingError) {
printErr("wasm streaming compile failed: " + streamingError);
printErr("falling back to ArrayBuffer instantiation");
return instantiateArrayBuffer(receiveResult);
});
});
})();
return {};
})();
k.___wasm_call_ctors = function () {
return (k.___wasm_call_ctors = k.asm.Of).apply(null, arguments);
};
var _free = (k._free = function () {
return (_free = k._free = k.asm.Pf).apply(null, arguments);
}),
_malloc = (k._malloc = function () {
return (_malloc = k._malloc = k.asm.Qf).apply(null, arguments);
}),
_cp6_check_ws = (k._cp6_check_ws = function () {
return (_cp6_check_ws = k._cp6_check_ws = k.asm.Rf).apply(null, arguments);
}),
_florr_fingerprint_audio_done = (k._florr_fingerprint_audio_done = function () {
return (_florr_fingerprint_audio_done = k._florr_fingerprint_audio_done = k.asm.Sf).apply(
null,
arguments
);
}),
_cp6_canvas_context_lost = (k._cp6_canvas_context_lost = function () {
return (_cp6_canvas_context_lost = k._cp6_canvas_context_lost = k.asm.Tf).apply(null, arguments);
}),
_cp6_canvas_context_restored = (k._cp6_canvas_context_restored = function () {
return (_cp6_canvas_context_restored = k._cp6_canvas_context_restored = k.asm.Uf).apply(
null,
arguments
);
}),
_cp6_simulate_context_loss = (k._cp6_simulate_context_loss = function () {
return (_cp6_simulate_context_loss = k._cp6_simulate_context_loss = k.asm.Vf).apply(
null,
arguments
);
}),
_cp6_browser_quit_confirmation = (k._cp6_browser_quit_confirmation = function () {
return (_cp6_browser_quit_confirmation = k._cp6_browser_quit_confirmation = k.asm.Wf).apply(
null,
arguments
);
});
k._cp6_location_hash_changed = function () {
return (k._cp6_location_hash_changed = k.asm.Xf).apply(null, arguments);
};
k._emscripten_sleep = function () {
return (k._emscripten_sleep = k.asm.Yf).apply(null, arguments);
};
k._webRTCProxyOpen = function () {
return (k._webRTCProxyOpen = k.asm.Zf).apply(null, arguments);
};
k._webRTCProxyMessage = function () {
return (k._webRTCProxyMessage = k.asm._f).apply(null, arguments);
};
var _webRTCProxyClosed = (k._webRTCProxyClosed = function () {
return (_webRTCProxyClosed = k._webRTCProxyClosed = k.asm.$f).apply(null, arguments);
});
k._Util_GenerateMobImage = function () {
return (k._Util_GenerateMobImage = k.asm.ag).apply(null, arguments);
};
k._Util_GeneratePetalImage = function () {
return (k._Util_GeneratePetalImage = k.asm.bg).apply(null, arguments);
};
k._Util_GetMobs = function () {
return (k._Util_GetMobs = k.asm.cg).apply(null, arguments);
};
k._Util_GetPetals = function () {
return (k._Util_GetPetals = k.asm.dg).apply(null, arguments);
};
k._Util_GetTalents = function () {
return (k._Util_GetTalents = k.asm.eg).apply(null, arguments);
};
k._Util_CalculateDropChance = function () {
return (k._Util_CalculateDropChance = k.asm.fg).apply(null, arguments);
};
k._Util_GetAssemblerMatrix = function () {
return (k._Util_GetAssemblerMatrix = k.asm.gg).apply(null, arguments);
};
var _xsolla_close_iframe = (k._xsolla_close_iframe = function () {
return (_xsolla_close_iframe = k._xsolla_close_iframe = k.asm.hg).apply(null, arguments);
}),
_cp6_auth_create_done = (k._cp6_auth_create_done = function () {
return (_cp6_auth_create_done = k._cp6_auth_create_done = k.asm.ig).apply(null, arguments);
}),
_cp6_auth_get_done = (k._cp6_auth_get_done = function () {
return (_cp6_auth_get_done = k._cp6_auth_get_done = k.asm.jg).apply(null, arguments);
}),
_cp6_text_input_focus = (k._cp6_text_input_focus = function () {
return (_cp6_text_input_focus = k._cp6_text_input_focus = k.asm.kg).apply(null, arguments);
}),
_cp6_on_paste = (k._cp6_on_paste = function () {
return (_cp6_on_paste = k._cp6_on_paste = k.asm.lg).apply(null, arguments);
}),
_cp6_on_copy = (k._cp6_on_copy = function () {
return (_cp6_on_copy = k._cp6_on_copy = k.asm.mg).apply(null, arguments);
}),
_cp6_on_cut = (k._cp6_on_cut = function () {
return (_cp6_on_cut = k._cp6_on_cut = k.asm.ng).apply(null, arguments);
}),
_le_check = (k._le_check = function () {
return (_le_check = k._le_check = k.asm.og).apply(null, arguments);
}),
_cp6_force_disconnect = (k._cp6_force_disconnect = function () {
return (_cp6_force_disconnect = k._cp6_force_disconnect = k.asm.pg).apply(null, arguments);
}),
_cp6_force_server_id = (k._cp6_force_server_id = function () {
return (_cp6_force_server_id = k._cp6_force_server_id = k.asm.qg).apply(null, arguments);
}),
_cp6_timeout_fire = (k._cp6_timeout_fire = function () {
return (_cp6_timeout_fire = k._cp6_timeout_fire = k.asm.rg).apply(null, arguments);
}),
_cp6_image_loaded = (k._cp6_image_loaded = function () {
return (_cp6_image_loaded = k._cp6_image_loaded = k.asm.sg).apply(null, arguments);
});
k._aip_complete = function () {
return (k._aip_complete = k.asm.tg).apply(null, arguments);
};
k._main = function () {
return (k._main = k.asm.ug).apply(null, arguments);
};
var _cp6_force_jsinterface_flush = (k._cp6_force_jsinterface_flush = function () {
return (_cp6_force_jsinterface_flush = k._cp6_force_jsinterface_flush = k.asm.vg).apply(
null,
arguments
);
}),
_cp6_mouse_wheel = (k._cp6_mouse_wheel = function () {
return (_cp6_mouse_wheel = k._cp6_mouse_wheel = k.asm.wg).apply(null, arguments);
}),
_cp6_window_blur = (k._cp6_window_blur = function () {
return (_cp6_window_blur = k._cp6_window_blur = k.asm.xg).apply(null, arguments);
}),
stackSave = (k.stackSave = function () {
return (stackSave = k.stackSave = k.asm.zg).apply(null, arguments);
}),
stackRestore = (k.stackRestore = function () {
return (stackRestore = k.stackRestore = k.asm.Ag).apply(null, arguments);
}),
stackAlloc = (k.stackAlloc = function () {
return (stackAlloc = k.stackAlloc = k.asm.Bg).apply(null, arguments);
});
k.dynCall_jiji = function () {
return (k.dynCall_jiji = k.asm.Cg).apply(null, arguments);
};
k.dynCall_ji = function () {
return (k.dynCall_ji = k.asm.Dg).apply(null, arguments);
};
k.dynCall_viijii = function () {
return (k.dynCall_viijii = k.asm.Eg).apply(null, arguments);
};
k.dynCall_iiiiij = function () {
return (k.dynCall_iiiiij = k.asm.Fg).apply(null, arguments);
};
k.dynCall_iiiiijj = function () {
return (k.dynCall_iiiiijj = k.asm.Gg).apply(null, arguments);
};
k.dynCall_iiiiiijj = function () {
return (k.dynCall_iiiiiijj = k.asm.Hg).apply(null, arguments);
};
var calledRun;
dependenciesFulfilled = function retryRun() {
calledRun || run();
calledRun || (dependenciesFulfilled = retryRun);
};
if (k.preInit)
for ("function" == typeof k.preInit && (k.preInit = [k.preInit]); 0 < k.preInit.length;)
k.preInit.pop()();
var shouldRunNow = !0;
k.noInitialRun && (shouldRunNow = !1);
run();
})();
