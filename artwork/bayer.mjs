// Take one full-color frame at its final pixel dimensions and replace every
// pixel with one of 32 colors. Never resize after laying down the pattern.
import { execFileSync } from 'node:child_process'
import { mkdirSync, renameSync, rmSync } from 'node:fs'
import { dirname } from 'node:path'

const colors = [
  '020610', '061426', '0c233c', '133453', '214871', '355e94', '6286bf', 'a4bdeb',
  '0f131e', '1d2332', '343949', '52596c', '77859b', '9db8c4', 'bdeae6', 'fff3d4',
  '031b24', '072d39', '104452', '176174', '288297', '3bafbd', '68e3df', '1b443d',
  '2d1d24', '552d2c', '914037', 'fc5147', '935d3f', 'c48249', 'f9a633', 'ffda8b'
].map(hex => parseInt(hex, 16))
const palette = colors.map(c => [c >> 16, (c >> 8) & 255, c & 255])

// For each RGB666 bin, start with the closest color. Choose a second one
// by projecting onto each candidate line, penalizing noisy, high-contrast
// pairs. Store the number of cells out of 64 that need the second color.
function makeTable() {
  const table = new Uint8Array(262144 * 3)
  for (let bin = 0; bin < 262144; bin++) {
    const r = (bin >> 12) * 4 + 2
    const g = ((bin >> 6) & 63) * 4 + 2
    const b = (bin & 63) * 4 + 2
    let a = 0, cost = Infinity
    for (const [i, c] of palette.entries()) {
      const error = 2 * (r-c[0])**2 + 3 * (g-c[1])**2 + (b-c[2])**2
      if (error < cost) { a = i; cost = error }
    }
    const first = palette[a]
    const dr = r-first[0], dg = g-first[1], db = b-first[2]
    let other = a, ratio = 0
    for (const [j, c] of palette.entries()) {
      if (j === a) continue
      const x = c[0]-first[0], y = c[1]-first[1], z = c[2]-first[2]
      const d = 2*x*x + 3*y*y + z*z
      const t = Math.max(0, Math.min(1, (2*dr*x + 3*dg*y + db*z)/d))
      const score = 2*(dr-t*x)**2 + 3*(dg-t*y)**2 + (db-t*z)**2 + .13*t*(1-t)*d
      if (score < cost) { cost = score; other = j; ratio = t }
    }
    table.set([a, other, Math.round(64*ratio)], bin*3)
  }
  return table
}

function rank(x, y) {
  let n = 0
  for (let i = 0; i < 3; i++) {
    n = n*4 + 2*((x^y)&1) + (y&1)
    x >>= 1
    y >>= 1
  }
  return n
}

function dither(rgb, width, height) {
  const table = makeTable()
  const pitch = Math.min(width, height) >= 2000 ? 2 : 1
  const side = 8 * pitch
  const pattern = Uint8Array.from({ length: side * side }, (_, n) =>
    rank(Math.floor((n % side) / pitch), Math.floor(n / (side * pitch))))
  for (let y = 0, i = 0; y < height; y++) {
    const row = y % side * side
    for (let x = 0; x < width; x++, i += 3) {
      const bin = ((rgb[i] >> 2) * 4096 + (rgb[i+1] >> 2) * 64 + (rgb[i+2] >> 2)) * 3
      const cell = pattern[row + (x % side)]
      const color = palette[table[bin + (cell < table[bin+2] ? 1 : 0)]]
      rgb[i] = color[0]
      rgb[i+1] = color[1]
      rgb[i+2] = color[2]
    }
  }
}

function read(path, size) {
  const pixels = execFileSync('magick', [path, '-depth', '8', 'rgb:-'], { maxBuffer: size + 65536 })
  if (pixels.length !== size) throw Error('Wrong pixel count in ' + path)
  return pixels
}

// Look for five separated patches of pale cloth on a ring around the hub.
// Average each five-degree sector across several Bayer cells so individual
// dots, spars and the highlights on the tower cannot count as sails.
function checkSails(rgb, path) {
  // Mill centers and radii on the three drawings, before print.cpp crops.
  const [width, height, anchor, cx, cy, rx, ry] = w > 2*h
    ? [2172, 724, .34, 133, 377, 51, 52]
    : w > h ? [1448, 1086, .72, 98, 584, 40, 42]
            : [941, 1672, .5, 70, 969, 36, 41]
  // The crop is a whole number of aspect-ratio units at 4×. On the
  // ultrawide editions the entire windmill lies beyond the left edge.
  const gcd = (a,b) => b ? gcd(b, a%b) : a
  const divisor = gcd(w,h)
  const unitW = w/divisor, unitH = h/divisor
  const units = Math.floor(Math.min(4*width/unitW, 4*height/unitH))
  const scale = 4*divisor/units
  const x = (cx - Math.floor((4*width - unitW*units)/2)/4)*scale
  const y = (cy - Math.round((4*height - unitH*units)*anchor)/4)*scale
  if (x + rx*scale < 0) return
  const cloth = Array.from({length: 72}, (_, i) => {
    let light = 0
    for (let d = -2; d <= 2; ++d) {
      const angle = (5*i + d)*Math.PI/180
      for (let r = 46; r < 74; r += 4) {
        const col = Math.round(x + rx*scale*r/100*Math.cos(angle))
        const row = Math.round(y + ry*scale*r/100*Math.sin(angle))
        light += rgb[3*(row*w + col) + 1]
      }
    }
    return light / 35 >= 62
  })
  // A real sail spans at least 15°. Reject narrow glints on the tower.
  const count = cloth.filter((lit,i) => lit && !cloth.at(i-1) &&
    cloth[(i+1) % cloth.length] && cloth[(i+2) % cloth.length]).length
  if (count !== 5) throw Error('Expected five sails in ' + path + ', found ' + count)
}

function check(rgb, path) {
  if (path.endsWith('1-night-post.webp')) checkSails(rgb, path)
  const seen = new Set()
  for (let i = 0; i < rgb.length; i += 3) {
    seen.add((rgb[i] << 16) | (rgb[i+1] << 8) | rgb[i+2])
    if (seen.size > 32) break
  }
  // A tighter crop may omit an ink. All three full panoramas use all 32.
  if (seen.size < 2 || [...seen].some(c => !colors.includes(c)) ||
      (w === 7680 && h === 2160 && seen.size !== colors.length)) {
    throw Error('Wrong palette in ' + path)
  }
}

const [source, dimensions, output] = process.argv.slice(2)
if (!/^\d+x\d+$/.test(dimensions) || !output) throw Error('Expected source or --check, dimensions and output')
const [w, h] = dimensions.split('x').map(Number)
const size = w * h * 3
if (source === '--check') {
  check(read(output, size), output)
} else {
  const rgb = read(source, size)
  dither(rgb, w, h)
  mkdirSync(dirname(output), { recursive: true })
  const temp = output + '.' + process.pid + '.webp'
  try {
    execFileSync('magick', ['-size', dimensions, '-depth', '8', 'rgb:-',
      '-strip', '-define', 'webp:lossless=true', '-define', 'webp:method=4', temp], { input: rgb })
    const decoded = read(temp, size)
    if (!decoded.equals(rgb)) throw Error('WebP changed the pixel values in ' + output)
    check(decoded, output)
    renameSync(temp, output)
  } finally {
    rmSync(temp, { force: true })
  }
}
