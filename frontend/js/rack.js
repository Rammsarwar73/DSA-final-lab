// Pallet rack LIFO stack visualisation

const RackUI = (() => {
    let currentWarehouseId = null;

    function renderStack(pallets, size) {
        const container = document.getElementById('rack-visual');
        if (!container) return;

        document.getElementById('rack-size').textContent = size;

        if (!pallets || pallets.length === 0) {
            container.innerHTML = `
                <div class="flex items-center justify-center h-48 border-2 border-dashed border-slate-600 rounded-lg">
                    <p class="text-slate-500">Rack is empty</p>
                </div>`;
            return;
        }

        const html = pallets.map((p, i) => {
            const isTop = i === 0;
            return `
                <div class="rack-pallet ${isTop ? 'rack-pallet--top' : ''} flex items-center justify-between
                            px-4 py-3 rounded border ${isTop
                                ? 'border-emerald-500 bg-emerald-900/40 text-emerald-300'
                                : 'border-slate-600 bg-slate-700/60 text-slate-300'}
                            transition-all duration-300">
                    <span class="font-mono font-semibold text-sm">${p}</span>
                    ${isTop ? '<span class="text-xs text-emerald-400 font-bold uppercase tracking-wide">← TOP</span>' : ''}
                </div>`;
        }).join('');

        container.innerHTML = `<div class="flex flex-col gap-2">${html}</div>`;
    }

    async function load(warehouseId) {
        currentWarehouseId = warehouseId;
        const data = await RackAPI.getStack(warehouseId);
        if (data.error) {
            showToast(data.error, 'error');
            return;
        }
        renderStack(data.pallets, data.size);
    }

    async function push() {
        const input    = document.getElementById('rack-pallet-input');
        const palletId = input.value.trim().toUpperCase();
        if (!palletId)             return showToast('Enter a pallet ID', 'error');
        if (!currentWarehouseId)   return showToast('Select a warehouse', 'error');

        const data = await RackAPI.push(currentWarehouseId, palletId);
        if (data.error) return showToast(data.error, 'error');
        input.value = '';
        renderStack(data.pallets, data.size);
        showToast(`Pushed: ${data.pushed}`);
    }

    async function pop() {
        if (!currentWarehouseId) return showToast('Select a warehouse', 'error');
        const data = await RackAPI.pop(currentWarehouseId);
        if (data.error) return showToast(data.error, 'error');
        renderStack(data.pallets, data.size);
        showToast(`Popped: ${data.popped}`);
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

    return { load, push, pop, populateWarehouseSelect };
})();
