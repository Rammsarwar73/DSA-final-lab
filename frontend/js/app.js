// ── Toast notifications ───────────────────────────────────────────────────────

function showToast(msg, type = 'success') {
    const toast    = document.getElementById('toast');
    toast.textContent = msg;
    toast.className = `toast toast--${type} toast--visible`;
    clearTimeout(toast._timer);
    toast._timer = setTimeout(() => toast.classList.remove('toast--visible'), 3000);
}

// ── Tab navigation ────────────────────────────────────────────────────────────

function showTab(name) {
    document.querySelectorAll('.tab-section').forEach(s => s.classList.add('hidden'));
    document.querySelectorAll('.tab-btn').forEach(b => b.classList.remove('tab-btn--active'));
    document.getElementById('section-' + name)?.classList.remove('hidden');
    document.querySelector(`[data-tab="${name}"]`)?.classList.add('tab-btn--active');

    if (name === 'network') refreshNetwork();
    if (name === 'bfs')     loadBfsSection();
    if (name === 'inventory') InventoryUI.populateWarehouseSelect('inv-wh-select');
    if (name === 'rack')    RackUI.populateWarehouseSelect('rack-wh-select');
}

// ── Dashboard ─────────────────────────────────────────────────────────────────

async function loadDashboard() {
    const [warehouses, routes, mst] = await Promise.all([
        WarehouseAPI.getAll(),
        RouteAPI.getAll(),
        NetworkAPI.getMST()
    ]);
    document.getElementById('stat-warehouses').textContent = warehouses.length;
    document.getElementById('stat-routes').textContent     = routes.length;
    document.getElementById('stat-mst-cost').textContent   = mst.totalCost
        ? mst.totalCost.toFixed(1) + ' km'
        : '—';
    document.getElementById('stat-skus').textContent       =
        warehouses.length > 0 ? 'Active' : '—';
}

// ── Network / Graph section ───────────────────────────────────────────────────

async function refreshNetwork() {
    const mst = await GraphVis.refresh();
    if (mst) {
        document.getElementById('mst-cost').textContent  = mst.totalCost.toFixed(1) + ' km';
        document.getElementById('mst-edges').textContent = mst.edges.length;
    }
}

// ── Warehouse management (Network section forms) ──────────────────────────────

async function addWarehouse() {
    const name     = document.getElementById('wh-name').value.trim();
    const location = document.getElementById('wh-location').value.trim();
    if (!name) return showToast('Warehouse name is required', 'error');
    await WarehouseAPI.create(name, location);
    document.getElementById('wh-name').value     = '';
    document.getElementById('wh-location').value = '';
    await refreshNetwork();
    await loadBfsSelect();
    showToast(`Warehouse "${name}" added`);
}

async function deleteWarehouse() {
    const id = parseInt(document.getElementById('wh-del-id').value, 10);
    if (!id) return showToast('Enter a warehouse ID', 'error');
    if (!confirm(`Delete warehouse ${id}?`)) return;
    const res = await WarehouseAPI.delete(id);
    if (res.error) return showToast(res.error, 'error');
    document.getElementById('wh-del-id').value = '';
    await refreshNetwork();
    await loadBfsSelect();
    showToast(`Warehouse ${id} deleted`);
}

// ── Route management ──────────────────────────────────────────────────────────

async function addRoute() {
    const src  = parseInt(document.getElementById('rt-src').value, 10);
    const dst  = parseInt(document.getElementById('rt-dst').value, 10);
    const cost = parseFloat(document.getElementById('rt-cost').value);
    if (!src || !dst || isNaN(cost)) return showToast('Fill all route fields', 'error');
    const res = await RouteAPI.create(src, dst, cost);
    if (res.error) return showToast(res.error, 'error');
    document.getElementById('rt-src').value  = '';
    document.getElementById('rt-dst').value  = '';
    document.getElementById('rt-cost').value = '';
    await refreshNetwork();
    showToast(`Route ${src} ↔ ${dst} added`);
}

async function deleteRoute() {
    const src = parseInt(document.getElementById('rt-del-src').value, 10);
    const dst = parseInt(document.getElementById('rt-del-dst').value, 10);
    if (!src || !dst) return showToast('Enter src and dst IDs', 'error');
    if (!confirm(`Delete route ${src} ↔ ${dst}?`)) return;
    const res = await RouteAPI.delete(src, dst);
    if (res.error) return showToast(res.error, 'error');
    document.getElementById('rt-del-src').value = '';
    document.getElementById('rt-del-dst').value = '';
    await refreshNetwork();
    showToast(`Route ${src} ↔ ${dst} deleted`);
}

// ── BFS section ───────────────────────────────────────────────────────────────

async function loadBfsSelect() {
    const warehouses = await WarehouseAPI.getAll();
    const select     = document.getElementById('bfs-select');
    if (!select) return;
    select.innerHTML = warehouses.map(w =>
        `<option value="${w.id}">${w.id} — ${w.name}</option>`
    ).join('');
}

async function loadBfsSection() {
    await loadBfsSelect();
    document.getElementById('bfs-result').innerHTML = '';
}

async function runBFS() {
    const id = parseInt(document.getElementById('bfs-select').value, 10);
    if (!id) return;
    const data = await NetworkAPI.getBFS(id);
    if (data.error) return showToast(data.error, 'error');

    const steps = data.traversal.map((w, i) => `
        <div class="bfs-step flex items-center gap-3 p-3 rounded-lg bg-slate-800/80 border border-white/5"
             style="animation-delay: ${i * 120}ms">
            <span class="flex-shrink-0 w-7 h-7 rounded-full bg-blue-600 flex items-center justify-center text-xs font-bold text-white">${i + 1}</span>
            <div>
                <p class="text-sm font-semibold text-slate-200">${w.name}</p>
                <p class="text-xs text-slate-500">Hub ID: ${w.id}</p>
            </div>
        </div>`).join('');

    document.getElementById('bfs-result').innerHTML = `
        <p class="text-slate-400 text-sm mb-3">
            <span class="text-emerald-400 font-bold">${data.reachable}</span> distribution centre${data.reachable !== 1 ? 's' : ''} reachable from this hub
        </p>
        <div class="flex flex-col gap-2">${steps}</div>`;
}

// ── Init ──────────────────────────────────────────────────────────────────────

document.addEventListener('DOMContentLoaded', async () => {
    GraphVis.init('graph-canvas');

    // Tab buttons
    document.querySelectorAll('.tab-btn').forEach(btn => {
        btn.addEventListener('click', () => showTab(btn.dataset.tab));
    });

    // Node click → BFS from that node
    document.addEventListener('nodeClicked', async (e) => {
        const wh = e.detail;
        showToast(`BFS from: ${wh.name}`);
        showTab('bfs');
        setTimeout(async () => {
            const select = document.getElementById('bfs-select');
            if (select) { select.value = wh.id; await runBFS(); }
        }, 100);
    });

    // Load dashboard and open first tab
    await loadDashboard();
    showTab('dashboard');
});
