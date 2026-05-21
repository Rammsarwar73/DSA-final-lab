// AVL inventory UI — per-warehouse SKU table with add / search / delete

const InventoryUI = (() => {
    let currentWarehouseId = null;

    function renderTable(items) {
        const tbody = document.getElementById('inv-tbody');
        if (!tbody) return;
        if (!items || items.length === 0) {
            tbody.innerHTML = '<tr><td colspan="4" class="text-center text-slate-500 py-8 text-sm">No stock items found</td></tr>';
            return;
        }
        tbody.innerHTML = items.map((item, i) => `
            <tr class="border-b border-white/5 hover:bg-white/3 transition-colors">
                <td class="px-5 py-3 text-slate-500 text-xs">${i + 1}</td>
                <td class="px-5 py-3 text-blue-300 font-mono font-semibold text-sm">${item.sku}</td>
                <td class="px-5 py-3 text-emerald-400 font-bold">${item.quantity.toLocaleString()}</td>
                <td class="px-5 py-3">
                    <button type="button" onclick="InventoryUI.deleteSku(${currentWarehouseId}, '${item.sku}')"
                            class="text-xs text-slate-400 hover:text-red-300 px-2 py-1 border border-white/10 hover:border-red-500/40 rounded transition-colors">
                        Remove
                    </button>
                </td>
            </tr>`).join('');
    }

    async function load(warehouseId) {
        currentWarehouseId = warehouseId;
        const data = await InventoryAPI.getAll(warehouseId);
        renderTable(data);
        const whSelect = document.getElementById('inv-wh-label');
        if (whSelect) {
            const warehouses = await WarehouseAPI.getAll();
            const wh = warehouses.find(w => w.id === warehouseId);
            whSelect.textContent = wh ? wh.name : `Warehouse ${warehouseId}`;
        }
    }

    async function addSku() {
        const skuInput = document.getElementById('inv-sku');
        const qtyInput = document.getElementById('inv-qty');
        const sku = skuInput.value.trim().toUpperCase();
        const qty = parseInt(qtyInput.value, 10);

        if (!sku)       return showToast('Enter a SKU code', 'error');
        if (isNaN(qty) || qty < 0) return showToast('Enter a valid quantity', 'error');
        if (!currentWarehouseId)   return showToast('Select a warehouse first', 'error');

        await InventoryAPI.upsert(currentWarehouseId, sku, qty);
        skuInput.value = '';
        qtyInput.value = '';
        await load(currentWarehouseId);
        showToast(`SKU ${sku} saved`);
    }

    async function searchSku() {
        const input = document.getElementById('inv-search');
        const sku   = input.value.trim().toUpperCase();
        if (!sku || !currentWarehouseId) return;

        const result = await InventoryAPI.getSku(currentWarehouseId, sku);
        if (result.error) {
            showToast(`${sku} not found`, 'error');
        } else {
            renderTable([result]);
            showToast(`Found: ${sku} — Qty: ${result.quantity}`);
        }
    }

    async function deleteSku(warehouseId, sku) {
        if (!confirm(`Remove ${sku}?`)) return;
        await InventoryAPI.delete(warehouseId, sku);
        await load(warehouseId);
        showToast(`${sku} removed`);
    }

    async function populateWarehouseSelect(selectId) {
        const warehouses = await WarehouseAPI.getAll();
        const select     = document.getElementById(selectId);
        if (!select) return;
        select.innerHTML = warehouses.map(w =>
            `<option value="${w.id}">${w.name}</option>`
        ).join('');
        if (warehouses.length > 0) {
            currentWarehouseId = warehouses[0].id;
            await load(currentWarehouseId);
        }
    }

    return { load, addSku, searchSku, deleteSku, populateWarehouseSelect };
})();
