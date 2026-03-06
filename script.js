// State of the parking system
const parkingState = {
    1: { status: 'Free', gate: 'Closed' },
    2: { status: 'Free', gate: 'Closed' },
    3: { status: 'Free', gate: 'Closed' }
};

// URL for ESP32 API (Change this to actual ESP32 IP, e.g., "http://192.168.1.100")
// Empty string means it will hit the same host that serves the page
const API_URL = ''; 

// Initialize Dashboard
document.addEventListener('DOMContentLoaded', () => {
    updateDashboard();
    // Periodically fetch status from ESP32
    setInterval(fetchRealTimeStatus, 2000); // 2 second polling
});

// Update UI based on current state
function updateDashboard() {
    let freeCount = 0;

    for (let i = 1; i <= 3; i++) {
        const slot = parkingState[i];
        
        // Update LED
        const led = document.getElementById(`led-${i}`);
        led.className = 'led'; // Reset classes
        if (slot.status === 'Free') led.classList.add('led-green');
        else if (slot.status === 'Booked') led.classList.add('led-yellow');
        else if (slot.status === 'Occupied') led.classList.add('led-red');
        
        // Update Status Text
        const statusText = document.getElementById(`status-${i}`);
        statusText.textContent = slot.status;
        statusText.className = `status-text status-${slot.status}`;

        // Update Gate Status
        const gateText = document.getElementById(`gate-${i}`);
        gateText.textContent = slot.gate;

        // Update Button
        const btn = document.getElementById(`btn-${i}`);
        if (slot.status === 'Free') {
            btn.disabled = false;
            btn.textContent = 'Reserve';
            freeCount++;
        } else {
            btn.disabled = true;
            btn.textContent = slot.status === 'Booked' ? 'Reserved' : 'Not Available';
        }
    }

    // Update total free slots
    document.getElementById('free-slots-count').textContent = freeCount;
}

// Handle Reservation
async function reserveSlot(slotId) {
    if (parkingState[slotId].status !== 'Free') return;

    // Trigger visual feedback instantly (Optimistic UI update)
    parkingState[slotId].status = 'Booked';
    parkingState[slotId].gate = 'Opening...';
    updateDashboard();

    try {
        // Send a request to ESP32 to book the slot
        const response = await fetch(`${API_URL}/reserve?slot=${slotId}`, { method: 'POST' });
        
        if (!response.ok) {
            throw new Error('Network response was not ok');
        }
        
        const data = await response.json();
        // Assume ESP32 returns updated state
        if(data && data.success) {
            // ESP32 accepted the reservation
            updateDashboard();
        }
    } catch (error) {
        console.error('Error contacting ESP32:', error);
        
        // --- DEMO MODE (Fallback behavior if ESP32 is not connected) ---
        // Simulate gate opening
        setTimeout(() => {
            parkingState[slotId].gate = 'Open';
            updateDashboard();
            
            // Simulate car entering and occupying slot after 5 seconds
            setTimeout(() => {
                parkingState[slotId].status = 'Occupied';
                parkingState[slotId].gate = 'Closed';
                updateDashboard();
            }, 5000);

        }, 1500); // Gate takes 1.5s to open
    }
}

// Fetch Real-time status from ESP32
async function fetchRealTimeStatus() {
    try {
        const response = await fetch(`${API_URL}/status`);
        if(response.ok) {
            const data = await response.json();
            // Data format expected: { "1": {"status": "Free", "gate": "Closed"}, ... }
            Object.assign(parkingState, data);
            
            const connStatus = document.getElementById('connection-status');
            connStatus.textContent = 'Connected';
            connStatus.className = 'connected';
            
            updateDashboard();
        }
    } catch (error) {
        // Silently fail in demo mode, but update connection status
        const connStatus = document.getElementById('connection-status');
        connStatus.textContent = 'Disconnected (Demo Mode / Waiting for ESP32)';
        connStatus.className = 'disconnected';
    }
}
