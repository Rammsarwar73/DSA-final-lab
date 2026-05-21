const BASE = 'http://localhost:8080';

async function apiFetch(path, method = 'GET', body = null) {
    const opts = {
        method,
        headers: { 'Content-Type': 'application/json' }
    };
    if (body) opts.body = JSON.stringify(body);
    const res = await fetch(BASE + path, opts);
    return res.json();
}

// ── Warehouses ────────────────────────────────────────────────────────────────
const WarehouseAPI = {
    getAll:  ()                          => apiFetch('/api/warehouses'),
    create:  (name, location)            => apiFetch('/api/warehouses', 'POST', { name, location }),
    delete:  (id)                        => apiFetch(`/api/warehouses/${id}`, 'DELETE')
};

// ── Routes ────────────────────────────────────────────────────────────────────
const RouteAPI = {
    getAll:  ()                          => apiFetch('/api/routes'),
    create:  (src, dst, cost)            => apiFetch('/api/routes', 'POST', { src, dst, cost }),
    delete:  (src, dst)                  => apiFetch(`/api/routes/${src}/${dst}`, 'DELETE')
};

// ── Network algorithms ────────────────────────────────────────────────────────
const NetworkAPI = {
    getMST:  ()                          => apiFetch('/api/mst'),
    getBFS:  (startId)                   => apiFetch(`/api/bfs/${startId}`)
};

// ── Inventory ─────────────────────────────────────────────────────────────────
const InventoryAPI = {
    getAll:  (warehouseId)               => apiFetch(`/api/inventory/${warehouseId}`),
    getSku:  (warehouseId, sku)          => apiFetch(`/api/inventory/${warehouseId}/${sku}`),
    upsert:  (warehouseId, sku, qty)     => apiFetch(`/api/inventory/${warehouseId}`, 'POST', { sku, quantity: qty }),
    delete:  (warehouseId, sku)          => apiFetch(`/api/inventory/${warehouseId}/${sku}`, 'DELETE')
};

// ── Rack ──────────────────────────────────────────────────────────────────────
const RackAPI = {
    getStack: (warehouseId)              => apiFetch(`/api/rack/${warehouseId}`),
    push:     (warehouseId, palletId)    => apiFetch(`/api/rack/${warehouseId}/push`, 'POST', { palletId }),
    pop:      (warehouseId)              => apiFetch(`/api/rack/${warehouseId}/pop`, 'POST')
};
