// src/components/AnimatedBackground.jsx
import React, { useEffect, useRef, useState } from "react";

export default function AnimatedBackground() {
  const canvasRef = useRef(null);
  const rafRef = useRef(null);
  const [activeConstellation, setActiveConstellation] = useState(null);

  useEffect(() => {
    const canvas = canvasRef.current;
    const ctx = canvas.getContext("2d");

    let w = canvas.width = window.innerWidth;
    let h = canvas.height = window.innerHeight;

    const DPR = window.devicePixelRatio || 1;
    canvas.width = w * DPR;
    canvas.height = h * DPR;
    canvas.style.width = w + "px";
    canvas.style.height = h + "px";
    ctx.scale(DPR, DPR);

    let mouse = { x: w / 2, y: h / 2 };
    window.addEventListener("pointermove", e => {
      mouse.x = e.clientX;
      mouse.y = e.clientY;
    });

    // -----------------------------------------------------
    // Noise stars (BACKGROUND)
    // -----------------------------------------------------
    function createNoiseStars() {
      const count = Math.max(100, (w * h) / 25000);
      let arr = [];
      for (let i = 0; i < count; i++) {
        arr.push({
          x: Math.random() * w,
          y: Math.random() * h,
          r: Math.random() * 1.2 + 0.3,
          hue: 160 + Math.random() * 60,
          a: 0.25 + Math.random() * 0.3,
          tw: 0.002 + Math.random() * 0.01,
          vx: (Math.random() - 0.5) * 0.02,
          vy: (Math.random() - 0.5) * 0.02,
        });
      }
      return arr;
    }

    let noiseStars = createNoiseStars();

    const constellations = [
      {
        name: "Ursa Minor",
        color: "#FFF3C4",
        stars: [
          { name: "Polaris", xPct: 50, yPct: 60, isPolaris: true },
          { name: "Yildun", xPct: 48, yPct: 65 },
          { name: "Epsilon", xPct: 46, yPct: 68 },
          { name: "Zeta", xPct: 42, yPct: 67 },
          { name: "Kochab", xPct: 40, yPct: 64 },
          { name: "Pherkad", xPct: 43, yPct: 62 },
        ],
        lines: [[0,1],[1,2],[2,3],[3,4],[4,5],[5,2]],
      },
      {
        name: "Ursa Major",
        color: "#DDF6FF",
        stars: [
          { name: "Dubhe", xPct: 20, yPct: 75 },
          { name: "Merak", xPct: 20, yPct: 68 },
          { name: "Phad", xPct: 24, yPct: 69 },
          { name: "Megrez", xPct: 28, yPct: 69 },
          { name: "Alioth", xPct: 28, yPct: 76 },
          { name: "Mizar", xPct: 33, yPct: 78 },
          { name: "Alkaid", xPct: 37, yPct: 79 },
        ],
        lines: [[0,1],[1,2],[2,3],[3,4],[4,5],[5,6],[3,0]],
      },
      {
        name: "Cassiopeia",
        color: "#FFD8B5",
        stars: [
          { name: "Caph", xPct: 75, yPct: 55 },
          { name: "Shedar", xPct: 78, yPct: 50 },
          { name: "Gamma", xPct: 82, yPct: 55 },
          { name: "Ruchbah", xPct: 85, yPct: 52 },
          { name: "Segin", xPct: 88, yPct: 58 },
        ],
        lines: [[0,1],[1,2],[2,3],[3,4]],
      },
      {
        name: "Orion",
        color: "#FFD2E8",
        stars: [
          { name: "Betelgeuse", xPct: 75, yPct: 30 },
          { name: "Bellatrix", xPct: 60, yPct: 32 },
          { name: "Alnitak", xPct: 71, yPct: 20 },
          { name: "Alnilam", xPct: 69, yPct: 19 },
          { name: "Mintaka", xPct: 66, yPct: 19 },
          { name: "Saiph", xPct: 73, yPct: 8 },
          { name: "Rigel", xPct: 62, yPct: 6 },
        ],
        lines: [[0,1],[0,2],[2,3],[3,4],[2,5],[4,6]],
      },
    ];

    function computePixels() {
      for (let c of constellations) {
        c.pixels = c.stars.map(st => ({
          ...st,
          x: (st.xPct / 100) * w,
          y: (st.yPct / 100) * h,
          baseR: st.isPolaris ? 7.0 : 2.2,  // Polaris bigger
        }));
      }
    }
    computePixels();

    function hexToRgba(hex, a = 1) {
      const h = hex.replace("#", "");
      const n = parseInt(h, 16);
      const r = (n >> 16) & 255;
      const g = (n >> 8) & 255;
      const b = n & 255;
      return `rgba(${r},${g},${b},${a})`;
    }

    function getCentroid(arr) {
      let x = 0, y = 0;
      for (const p of arr) { x += p.x; y += p.y; }
      return { x: x / arr.length, y: y / arr.length };
    }

    function updateActive() {
      const threshold = Math.sqrt(w*w + h*h) * 0.03;
      let found = null;

      for (let i = 0; i < constellations.length; i++) {
        for (let s of constellations[i].pixels) {
          if (Math.hypot(s.x - mouse.x, s.y - mouse.y) < threshold) {
            found = i;
            break;
          }
        }
        if (found !== null) break;
      }

      if (found !== activeConstellation) setActiveConstellation(found);
    }

    // -----------------------------------------------------
    // MAIN DRAW LOOP
    // -----------------------------------------------------
    function draw() {
      ctx.clearRect(0, 0, w, h);

      // Background gradient
      const bg = ctx.createLinearGradient(0, 0, 0, h);
      bg.addColorStop(0, "#050A12");
      bg.addColorStop(1, "#010307");
      ctx.fillStyle = bg;
      ctx.fillRect(0, 0, w, h);

      // ---------------------------------------------
// PARALLAX NEBULA LAYERS (3-layer cloud effect)
// ---------------------------------------------
const mx = (mouse.x / w - 0.5);
const my = (mouse.y / h - 0.5);

// Layer 1 — deep nebula (slowest)
const neb1 = ctx.createRadialGradient(
  w * (0.3 + mx * 0.1),
  h * (0.25 + my * 0.1),
  60,
  w * (0.3 + mx * 0.1),
  h * (0.25 + my * 0.1),
  Math.max(w, h) * 0.7
);
neb1.addColorStop(0, "rgba(10, 30, 50, 0.25)");
neb1.addColorStop(1, "rgba(0,0,0,0)");
ctx.fillStyle = neb1;
ctx.fillRect(0, 0, w, h);

// Layer 2 — purple mid-layer (medium speed)
const neb2 = ctx.createRadialGradient(
  w * (0.65 + mx * 0.15),
  h * (0.35 + my * 0.15),
  40,
  w * (0.65 + mx * 0.15),
  h * (0.35 + my * 0.15),
  Math.max(w, h) * 0.55
);
neb2.addColorStop(0, "rgba(90, 30, 120, 0.18)");
neb2.addColorStop(1, "rgba(0,0,0,0)");
ctx.fillStyle = neb2;
ctx.fillRect(0, 0, w, h);

// Layer 3 — foreground mist (fastest)
const neb3 = ctx.createRadialGradient(
  w * (0.48 + mx * 0.25),
  h * (0.6 + my * 0.25),
  30,
  w * (0.48 + mx * 0.25),
  h * (0.6 + my * 0.25),
  Math.max(w, h) * 0.45
);
neb3.addColorStop(0, "rgba(40, 120, 90, 0.12)");
neb3.addColorStop(1, "rgba(0,0,0,0)");
ctx.fillStyle = neb3;
ctx.fillRect(0, 0, w, h);


      // 1) Draw NOISE STARS (background)
      for (let s of noiseStars) {
        s.x += s.vx; s.y += s.vy;
        if (s.x < 0) s.x = w;
        if (s.x > w) s.x = 0;
        if (s.y < 0) s.y = h;
        if (s.y > h) s.y = 0;

        s.a += (Math.random() - 0.5) * s.tw;
        s.a = Math.max(0.15, Math.min(0.5, s.a));

        const glow = ctx.createRadialGradient(s.x, s.y, 0, s.x, s.y, s.r * 4);
        glow.addColorStop(0, `hsla(${s.hue},80%,70%,${s.a})`);
        glow.addColorStop(1, "transparent");

        ctx.fillStyle = glow;
        ctx.beginPath();
        ctx.arc(s.x, s.y, s.r * 3, 0, Math.PI * 2);
        ctx.fill();

        ctx.fillStyle = `hsla(${s.hue},100%,90%,${s.a})`;
        ctx.beginPath();
        ctx.arc(s.x, s.y, s.r * 0.6, 0, Math.PI * 2);
        ctx.fill();
      }

      updateActive();

      // 2) Draw CONSTELLATION LINES behind stars
      constellations.forEach((c, ci) => {
        const isActive = activeConstellation === ci;
        const centroid = getCentroid(c.pixels);
        const scale = isActive ? 1.08 : 1.0;

        ctx.strokeStyle = hexToRgba(c.color, isActive ? 0.3 : 0.12);
        ctx.lineWidth = isActive ? 1.6 : 1.0;
        ctx.lineCap = "round";

        for (let [a, b] of c.lines) {
          const A = c.pixels[a];
          const B = c.pixels[b];

          ctx.beginPath();
          ctx.moveTo(
            centroid.x + (A.x - centroid.x) * scale,
            centroid.y + (A.y - centroid.y) * scale
          );
          ctx.lineTo(
            centroid.x + (B.x - centroid.x) * scale,
            centroid.y + (B.y - centroid.y) * scale
          );
          ctx.stroke();
        }
      });

      // 3) Draw CONSTELLATION STARS + POLARIS (TOP LAYER)
      constellations.forEach((c, ci) => {
        const isActive = activeConstellation === ci;

        for (let s of c.pixels) {
          const isPolaris = s.isPolaris;

          const radius = isPolaris
            ? s.baseR * 2.8
            : (s.baseR * (isActive ? 1.3 : 1));

          const glowR = radius * (isPolaris ? 16 : 7);

          // Glow
          const g = ctx.createRadialGradient(s.x, s.y, 0, s.x, s.y, glowR);
          g.addColorStop(0, hexToRgba(c.color, isPolaris ? 1 : 0.9));
          g.addColorStop(0.25, hexToRgba(c.color, 0.5));
          g.addColorStop(1, "transparent");

          ctx.fillStyle = g;
          ctx.beginPath();
          ctx.arc(s.x, s.y, glowR, 0, Math.PI * 2);
          ctx.fill();

          // Core
          ctx.fillStyle = isPolaris ? "#ffffff" : "#fff";
          ctx.beginPath();
          ctx.arc(s.x, s.y, radius, 0, Math.PI * 2);
          ctx.fill();
        }

        // Label
        const cxy = getCentroid(c.pixels);
        ctx.font = `${isActive ? 16 : 14}px Inter`;
        ctx.fillStyle = isActive ? "#dfffd4" : "#9fbfa0";
        ctx.fillText(c.name, cxy.x + 10, cxy.y - 15);
      });

      rafRef.current = requestAnimationFrame(draw);
    }

    draw();

    window.addEventListener("resize", () => {
      w = canvas.width = window.innerWidth;
      h = canvas.height = window.innerHeight;
      canvas.width = w * DPR;
      canvas.height = h * DPR;
      canvas.style.width = w + "px";
      canvas.style.height = h + "px";
      ctx.scale(DPR, DPR);

      noiseStars = createNoiseStars();
      computePixels();
    });

    return () => cancelAnimationFrame(rafRef.current);
  }, [activeConstellation]);

  return <canvas ref={canvasRef} className="fixed inset-0 -z-10" />;
}
