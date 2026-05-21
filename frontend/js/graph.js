// Canvas-based graph visualisation with MST highlight overlay

const GraphVis = (() => {
    let canvas, ctx;
    let warehouses = [];
    let routes     = [];
    let mstEdges   = [];
    let nodePos    = {};  // id -> { x, y, angle }

    const NODE_R = 22;

    function init(canvasId) {
        canvas = document.getElementById(canvasId);
        // Set the pixel buffer to match the actual display size
        canvas.width  = canvas.offsetWidth  || 800;
        canvas.height = 420;
        ctx = canvas.getContext('2d');
        canvas.addEventListener('click', onCanvasClick);

        // Re-size buffer if the window resizes
        window.addEventListener('resize', () => {
            canvas.width = canvas.offsetWidth || 800;
            computeLayout();
            draw();
        });
    }

    function computeLayout() {
        nodePos = {};
        if (warehouses.length === 0) return;

        const cx = canvas.width  / 2;
        const cy = canvas.height / 2;
        const n  = warehouses.length;

        if (n === 1) {
            nodePos[warehouses[0].id] = { x: cx, y: cy, angle: -Math.PI / 2 };
            return;
        }

        // Use 55 % of the smaller half-dimension so labels fit inside the canvas
        const r = Math.min(cx, cy) * 0.55;

        warehouses.forEach((w, i) => {
            const angle = (2 * Math.PI * i) / n - Math.PI / 2;
            nodePos[w.id] = {
                x: cx + r * Math.cos(angle),
                y: cy + r * Math.sin(angle),
                angle
            };
        });
    }

    function isMstEdge(src, dst) {
        return mstEdges.some(e =>
            (e.src === src && e.dst === dst) ||
            (e.src === dst && e.dst === src));
    }

    // Draw text with a semi-transparent background rectangle
    function labelWithBg(text, x, y, fg, font) {
        ctx.font = font || '11px Inter, sans-serif';
        const w  = ctx.measureText(text).width;
        const ph = 7, pv = 3;
        ctx.fillStyle = 'rgba(10,18,35,0.82)';
        ctx.beginPath();
        ctx.roundRect
            ? ctx.roundRect(x - w/2 - ph, y - 10 - pv, w + ph*2, 14 + pv*2, 4)
            : ctx.rect(x - w/2 - ph, y - 10 - pv, w + ph*2, 14 + pv*2);
        ctx.fill();
        ctx.fillStyle = fg || '#94a3b8';
        ctx.textAlign    = 'center';
        ctx.textBaseline = 'alphabetic';
        ctx.fillText(text, x, y);
    }

    function draw() {
        if (!canvas) return;
        ctx.clearRect(0, 0, canvas.width, canvas.height);

        // ── All route edges (grey dashed) ─────────────────────────────────
        routes.forEach(r => {
            const a = nodePos[r.src];
            const b = nodePos[r.dst];
            if (!a || !b) return;

            ctx.beginPath();
            ctx.moveTo(a.x, a.y);
            ctx.lineTo(b.x, b.y);
            ctx.strokeStyle = '#334155';
            ctx.lineWidth   = 1.5;
            ctx.setLineDash([5, 5]);
            ctx.stroke();
            ctx.setLineDash([]);
        });

        // ── MST edges (green, solid, thick) ───────────────────────────────
        routes.forEach(r => {
            if (!isMstEdge(r.src, r.dst)) return;
            const a = nodePos[r.src];
            const b = nodePos[r.dst];
            if (!a || !b) return;

            ctx.beginPath();
            ctx.moveTo(a.x, a.y);
            ctx.lineTo(b.x, b.y);
            ctx.strokeStyle = '#22c55e';
            ctx.lineWidth   = 3;
            ctx.stroke();
        });

        // ── Edge cost labels (on top of edges, with bg) ───────────────────
        routes.forEach(r => {
            const a = nodePos[r.src];
            const b = nodePos[r.dst];
            if (!a || !b) return;

            const mx  = (a.x + b.x) / 2;
            const my  = (a.y + b.y) / 2;
            const isMst = isMstEdge(r.src, r.dst);
            labelWithBg(
                r.cost + ' km',
                mx, my,
                isMst ? '#86efac' : '#64748b',
                '10px Inter, sans-serif'
            );
        });

        // ── Nodes ─────────────────────────────────────────────────────────
        warehouses.forEach(w => {
            const pos = nodePos[w.id];
            if (!pos) return;

            // Glow ring
            ctx.beginPath();
            ctx.arc(pos.x, pos.y, NODE_R + 5, 0, 2 * Math.PI);
            ctx.fillStyle = 'rgba(59,130,246,0.15)';
            ctx.fill();

            // Node body
            ctx.beginPath();
            ctx.arc(pos.x, pos.y, NODE_R, 0, 2 * Math.PI);
            ctx.fillStyle   = '#1d4ed8';
            ctx.fill();
            ctx.strokeStyle = '#60a5fa';
            ctx.lineWidth   = 2;
            ctx.stroke();

            // ID text inside node
            ctx.fillStyle    = '#ffffff';
            ctx.font         = 'bold 12px Inter, sans-serif';
            ctx.textAlign    = 'center';
            ctx.textBaseline = 'middle';
            ctx.fillText('W' + w.id, pos.x, pos.y);
            ctx.textBaseline = 'alphabetic';

            // Name label — placed radially outward from center so it never
            // overlaps the node itself or adjacent nodes
            const LABEL_DIST = NODE_R + 22;
            const lx = pos.x + LABEL_DIST * Math.cos(pos.angle);
            const ly = pos.y + LABEL_DIST * Math.sin(pos.angle) + 9;
            labelWithBg(w.name, lx, ly, '#cbd5e1', 'bold 11px Inter, sans-serif');
        });
    }

    function onCanvasClick(e) {
        const rect = canvas.getBoundingClientRect();
        // Scale mouse coords to canvas pixel coords
        const scaleX = canvas.width  / rect.width;
        const scaleY = canvas.height / rect.height;
        const mx = (e.clientX - rect.left) * scaleX;
        const my = (e.clientY - rect.top)  * scaleY;

        warehouses.forEach(w => {
            const p = nodePos[w.id];
            if (!p) return;
            if (Math.hypot(mx - p.x, my - p.y) < NODE_R + 6)
                document.dispatchEvent(new CustomEvent('nodeClicked', { detail: w }));
        });
    }

    async function refresh() {
        try {
            const [wh, rt] = await Promise.all([
                WarehouseAPI.getAll(),
                RouteAPI.getAll()
            ]);
            warehouses = wh;
            routes     = rt;

            // Re-sync canvas width in case the layout changed since init
            canvas.width = canvas.offsetWidth || 800;

            const mstData = await NetworkAPI.getMST();
            mstEdges      = (mstData && mstData.edges) ? mstData.edges : [];
            computeLayout();
            draw();
            return mstData;
        } catch (err) {
            console.error('Graph refresh failed:', err);
            return null;
        }
    }

    return { init, refresh, draw };
})();
