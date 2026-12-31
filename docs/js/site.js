(function () {
  var D = document, calm = matchMedia("(prefers-reduced-motion: reduce)").matches;

  // Hero: a decaying reverb as ridges, time towards the viewer

  function hero() {
    var c = D.getElementById("decay"), g = c.getContext("2d"), LINES = 46, POINTS = 150, NOISES = 3;
    var from = make(), to = make(), mix = 1, w = 0, h = 0, seen = true, last = 0, take = 1;
    function make() {
      var out = [];
      for (var i = 0; i < LINES; i++) {
        var row = new Float32Array(POINTS);
        for (var n = 0; n < NOISES; n++) {
          var step = [14, 6, 2.6][n], weight = [.55, .5, .38][n], k = Math.ceil(POINTS / step) + 3, r = [];
          for (var j = 0; j < k; j++) r.push(Math.random());
          for (var x = 0; x < POINTS; x++) {
            var p = x / step, a = Math.floor(p), u = p - a; u = u * u * (3 - 2 * u);
            row[x] += weight * (r[a] * (1 - u) + r[a + 1] * u);
          }
        }
        out.push(row);
      }
      return out;
    }
    function size() {
      var d = Math.min(devicePixelRatio || 1, 2);
      w = c.clientWidth; h = c.clientHeight; c.width = w * d; c.height = h * d; g.setTransform(d, 0, 0, d, 0, 0);
      draw();
    }
    function draw() {
      g.clearRect(0, 0, w, h);
      var e = mix * mix * (3 - 2 * mix);
      for (var i = 0; i < LINES; i++) {
        var t = i / (LINES - 1), y0 = h * (.4 + .62 * Math.pow(t, 1.25)), spread = 1 + .5 * t;
        g.beginPath();
        for (var x = 0; x < POINTS; x++) {
          var f = x / (POINTS - 1), v = from[i][x] * (1 - e) + to[i][x] * e;
          var shape = Math.pow(Math.sin(Math.PI * Math.min(1, Math.max(0, f * .94 + .04))), .8) * (1 - .35 * f);
          var fall = Math.exp(-t * (2.1 + 4.6 * f));
          var y = y0 - h * .33 * shape * fall * Math.pow(v, 1.5) * 1.05;
          var px = w / 2 + (f - .5) * w * spread * 1.06;
          if (x) g.lineTo(px, y); else g.moveTo(px, y);
        }
        g.lineTo(w * 1.4, h + 4); g.lineTo(-w * .4, h + 4); g.closePath();
        var s = 1 - t;
        g.fillStyle = "rgb(" + Math.round(13 + 25 * s) + "," + Math.round(19 + 35 * s) + "," + Math.round(23 + 41 * s) + ")";
        g.fill();
        g.strokeStyle = "rgba(" + Math.round(150 + 80 * s) + "," + Math.round(190 + 52 * s) + "," + Math.round(206 + 40 * s) + "," + (.2 + .7 * s).toFixed(2) + ")";
        g.lineWidth = 1 + .5 * s;
        g.stroke();
      }
    }
    function next() { from = blend(); to = make(); mix = 0; last = 0; take = take % 8 + 1; D.getElementById("takeno").textContent = "Take " + take + " of 8"; requestAnimationFrame(tick); }
    function blend() { var e = mix * mix * (3 - 2 * mix); return to.map(function (r, i) { return r.map(function (v, x) { return from[i][x] * (1 - e) + v * e; }); }); }
    function tick(now) {
      if (calm || !last) { last = now; if (calm) mix = 1; }
      mix = Math.min(1, mix + (now - last) / 1100); last = now;
      if (seen) draw();
      if (mix < 1) requestAnimationFrame(tick);
    }
    new IntersectionObserver(function (e) { seen = e[0].isIntersecting; }).observe(c);
    new ResizeObserver(size).observe(c);
    D.getElementById("again").addEventListener("click", next);
  }

  // Programs

  function programs() {
    var list = D.getElementById("programs"), q = D.getElementById("q"), bank = D.getElementById("bank"), more = D.getElementById("more"), count = D.getElementById("count");
    var all = [], open = false, top = 0;
    [["Vapor7", window.VAPOR7], ["Vapor480", window.VAPOR480], ["Vapor960", window.VAPOR960], ["Vapor6000", window.VAPOR6000], ["VaporVelvet", window.VAPORVELVET], ["VaporImpossible", window.VAPORIMPOSSIBLE], ["VaporHalls", window.VAPORHALLS], ["VaporPlaces", window.VAPORPLACES]].forEach(function (set) {
      var group = D.createElement("optgroup");
      group.label = set[0];
      group.append(new Option("All of " + set[0], set[0] + "/"));
      Object.keys(set[1]).forEach(function (b) {
        group.append(new Option(b.replace(/([^ \d])(\d)$/, "$1 $2"), set[0] + "/" + b));
        set[1][b].forEach(function (p) { all.push({ key: set[0] + "/" + b, set: set[0], bank: b, name: p[0].replace(/^\d+ /, ""), time: p[1] }); top = Math.max(top, p[1]); });
      });
      bank.add(group);
    });
    function show() {
      var words = q.value.trim().toLowerCase(), hit = all.filter(function (p) { return (!bank.value || p.key === bank.value || bank.value === p.set + "/") && p.name.toLowerCase().indexOf(words) >= 0; });
      list.textContent = "";
      hit.forEach(function (p) {
        var li = D.createElement("li"), s = D.createElement("span"), i = D.createElement("i");
        li.append(p.name, s, i);
        s.textContent = p.set + " · " + p.bank.replace(/([^ \d])(\d)$/, "$1 $2") + " · " + p.time.toFixed(p.time < 0.095 ? 2 : 1) + " s";
        i.style.width = Math.max(2, 100 * Math.sqrt(p.time / top)) + "%";
        list.appendChild(li);
      });
      var short = !open && !words && !bank.value;
      list.dataset.short = short ? "1" : "0";
      more.hidden = !short;
      count.textContent = hit.length === all.length ? all.length + " programs" : hit.length ? hit.length + (hit.length === 1 ? " program" : " programs") : "No program with that name";
    }
    q.addEventListener("input", show); bank.addEventListener("change", show);
    more.addEventListener("click", function () { open = true; show(); });
    show();
  }

  // Commands for each system

  function commands() {
    var tabs = [].slice.call(D.querySelectorAll(".tabs button"));
    function pick(os) {
      tabs.forEach(function (b) { var on = b.dataset.os === os; b.setAttribute("aria-selected", on); b.tabIndex = on ? 0 : -1; });
      D.querySelectorAll(".ex code").forEach(function (c) { c.textContent = (os === "windows" ? ".\\vapor" : "./vapor") + c.dataset.args; });
    }
    tabs.forEach(function (b, i) {
      b.addEventListener("click", function () { pick(b.dataset.os); });
      b.addEventListener("keydown", function (e) {
        var d = e.key === "ArrowRight" ? 1 : e.key === "ArrowLeft" ? -1 : 0;
        if (d) { var n = tabs[(i + d + tabs.length) % tabs.length]; n.focus(); pick(n.dataset.os); }
      });
    });
    var p = navigator.platform || "";
    pick(/Win/.test(p) ? "windows" : /Mac/.test(p) ? "macos" : "linux");
  }

  // Newest release

  function release() {
    fetch("https://api.github.com/repos/chmaha/vapor/releases/latest").then(function (r) { return r.ok ? r.json() : null; }).then(function (r) {
      if (!r || !r.assets) return;
      D.getElementById("soon").textContent = "Version " + r.tag_name.replace(/^v/, "");
      r.assets.forEach(function (a) {
        D.querySelectorAll("[data-asset]").forEach(function (el) { if (a.name.indexOf(el.dataset.asset) >= 0) el.href = a.browser_download_url; });
      });
    }).catch(function () {});
  }

  hero(); programs(); commands(); release();
})();
