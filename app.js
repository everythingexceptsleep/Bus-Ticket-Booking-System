/* ===== Bus Ticket Booking - web version of bus_reservation.c ===== */

const TOTAL_SEATS = 30;
const SINGLE_EXTRA = 50;
const FIRST_TICKET = 1001;

const defaultBuses = [
  { busNo: 101, type: "AC Seater", from: "Delhi", to: "Haridwar", date: "24-12-2026", time: "06:00", fare: 550 },
  { busNo: 102, type: "AC Sleeper", from: "Delhi", to: "Manali", date: "24-12-2026", time: "19:30", fare: 1350 },
  { busNo: 103, type: "Non AC", from: "Chandigarh", to: "Amritsar", date: "25-12-2026", time: "08:15", fare: 320 },
  { busNo: 104, type: "AC Seater", from: "Jaipur", to: "Udaipur", date: "26-12-2026", time: "22:00", fare: 780 },
  { busNo: 105, type: "AC Sleeper", from: "Delhi", to: "Lucknow", date: "27-12-2026", time: "21:45", fare: 1100 }
];

// first time -> default buses with all seats empty
let buses = JSON.parse(localStorage.getItem("busList"));
if (buses == null) {
  buses = defaultBuses.map(b => ({ ...b, seat: new Array(TOTAL_SEATS + 1).fill(0) }));
}
let tickets = JSON.parse(localStorage.getItem("busTickets")) || [];

let chosenSeat = 0;

function saveAll() {
  localStorage.setItem("busList", JSON.stringify(buses));
  localStorage.setItem("busTickets", JSON.stringify(tickets));
}


/* ---------- tabs ---------- */
const tabs = document.querySelectorAll(".tab");

tabs.forEach(tab => {
  tab.addEventListener("click", () => openPage(tab.dataset.page));
});

function openPage(id) {
  document.querySelectorAll(".page").forEach(p => p.classList.add("hidden"));
  document.getElementById(id).classList.remove("hidden");
  tabs.forEach(t => t.classList.remove("active"));
  document.querySelector(`.tab[data-page="${id}"]`).classList.add("active");

  if (id == "buses") showBuses();
  if (id == "book") drawLayout();
  if (id == "admin") showAllBookings();
}


/* ---------- helpers ---------- */
const findBus = no => buses.find(b => b.busNo == no);

const freeSeats = bus => bus.seat.filter((s, i) => i > 0 && s == 0).length;

const isSingle = s => s % 3 == 0;     // right side seat
const isLadies = s => s <= 3;         // first row

function msg(type, text) {
  return `<div class="msg ${type}">${text}</div>`;
}

function fillBusDropdowns() {
  let options = "";
  buses.forEach(b => {
    options += `<option value="${b.busNo}">${b.busNo} - ${b.from} to ${b.to} (${b.date})</option>`;
  });
  document.getElementById("busSelect").innerHTML = options;
  document.getElementById("listBus").innerHTML = options;
}


/* ---------- buses page ---------- */
function showBuses() {
  let html = "";
  buses.forEach(b => {
    const left = freeSeats(b);
    html += `
      <div class="bus-item">
        <div>
          <div class="route">${b.from} &rarr; ${b.to}</div>
          <div class="meta">Bus ${b.busNo} &middot; ${b.type} &middot; ${b.date} at ${b.time}</div>
        </div>
        <div class="right">
          <div class="price">Rs ${b.fare}</div>
          <div class="seats-left ${left == 0 ? "full" : ""}">${left == 0 ? "Bus Full" : left + " seats left"}</div>
          <button class="btn" onclick="goBook(${b.busNo})" ${left == 0 ? "disabled" : ""}>Select Seat</button>
        </div>
      </div>`;
  });
  document.getElementById("busList").innerHTML = html;
}

function goBook(no) {
  document.getElementById("busSelect").value = no;
  chosenSeat = 0;
  openPage("book");
}


/* ---------- seat layout + booking ---------- */
function drawLayout() {
  const bus = findBus(document.getElementById("busSelect").value);
  let html = `<div class="front">FRONT &nbsp;&#128663;</div>`;

  for (let s = 1; s <= TOTAL_SEATS; s += 3) {
    html += `<div class="seat-row">`;
    for (let k = s; k < s + 3; k++) {
      if (k % 3 == 0) html += `<div></div>`;   // aisle before single seat

      let cls = "seat";
      if (bus.seat[k] == 1) cls += " taken";
      else if (k == chosenSeat) cls += " chosen";
      else if (isLadies(k)) cls += " lady";

      html += `<button class="${cls}" onclick="pickSeat(${k})">${k}</button>`;
    }
    html += `</div>`;
  }
  document.getElementById("layout").innerHTML = html;

  // summary
  if (chosenSeat == 0) {
    document.getElementById("selSeat").textContent = "-";
    document.getElementById("selFare").textContent = "-";
  } else {
    let fare = bus.fare;
    if (isSingle(chosenSeat)) fare += SINGLE_EXTRA;
    document.getElementById("selSeat").textContent = chosenSeat + (isSingle(chosenSeat) ? " (single)" : "");
    document.getElementById("selFare").textContent = "Rs " + fare;
  }
}

function pickSeat(s) {
  const bus = findBus(document.getElementById("busSelect").value);
  if (bus.seat[s] == 1) return;          // already booked
  chosenSeat = (chosenSeat == s) ? 0 : s;  // click again to unselect
  drawLayout();
}

document.getElementById("busSelect").addEventListener("change", () => {
  chosenSeat = 0;
  drawLayout();
});

document.getElementById("bookBtn").addEventListener("click", () => {
  const out = document.getElementById("bookMsg");
  const bus = findBus(document.getElementById("busSelect").value);
  const name = document.getElementById("pName").value.trim();
  const age = parseInt(document.getElementById("pAge").value);
  const gender = document.getElementById("pGender").value;
  const phone = document.getElementById("pPhone").value.trim();

  if (name == "" || isNaN(age) || age < 1 || age > 110) {
    out.innerHTML = msg("bad", "Please enter correct name and age");
    return;
  }
  if (!/^[0-9]{10}$/.test(phone)) {
    out.innerHTML = msg("bad", "Mobile number must be 10 digits");
    return;
  }
  if (chosenSeat == 0) {
    out.innerHTML = msg("bad", "Please choose a seat");
    return;
  }
  if (isLadies(chosenSeat) && gender != "F") {
    out.innerHTML = msg("bad", "Seats 1 to 3 are reserved for ladies!");
    return;
  }

  let fare = bus.fare;
  if (isSingle(chosenSeat)) fare += SINGLE_EXTRA;

  if (!confirm(`Book seat ${chosenSeat} for Rs ${fare}?`)) return;

  const t = {
    ticketNo: FIRST_TICKET + tickets.length,
    busNo: bus.busNo,
    seatNo: chosenSeat,
    name: name,
    age: age,
    gender: gender,
    phone: phone,
    fare: fare,
    status: "B"
  };
  tickets.push(t);
  bus.seat[chosenSeat] = 1;
  saveAll();

  chosenSeat = 0;
  drawLayout();
  document.getElementById("pName").value = "";
  document.getElementById("pAge").value = "";
  document.getElementById("pPhone").value = "";
  out.innerHTML = msg("good", "Ticket booked successfully!") + ticketCard(t, false);
});


/* ---------- ticket card ---------- */
function ticketCard(t, withCancel) {
  const b = findBus(t.busNo);
  const booked = t.status == "B";
  return `
    <div class="ticket">
      <div class="top">
        <span class="no">Ticket #${t.ticketNo}</span>
        <span class="pill ${booked ? "booked" : "cancelled"}">${booked ? "BOOKED" : "CANCELLED"}</span>
      </div>
      <p><b>${b.from} &rarr; ${b.to}</b> &nbsp;(Bus ${b.busNo}, ${b.type})</p>
      <p>${b.date} at ${b.time}</p>
      <p>Passenger: ${t.name} (${t.age}, ${t.gender})</p>
      <p>Mobile: ${t.phone}</p>
      <p>Seat No: <b>${t.seatNo}</b> &nbsp;|&nbsp; Fare: <b>Rs ${t.fare}</b></p>
      ${withCancel && booked ? `<button class="btn red" onclick="cancelTicket(${t.ticketNo})">Cancel Ticket</button>` : ""}
    </div>`;
}


/* ---------- view / cancel ---------- */
document.getElementById("viewBtn").addEventListener("click", () => {
  const no = parseInt(document.getElementById("tNo").value);
  const out = document.getElementById("ticketOut");

  // ticket 1001 is tickets[0], 1002 is tickets[1] ... (same idea as fseek in C)
  const t = tickets[no - FIRST_TICKET];
  out.innerHTML = t ? ticketCard(t, true) : msg("bad", "Invalid ticket number!");
});

function cancelTicket(no) {
  const t = tickets[no - FIRST_TICKET];
  if (!confirm(`Cancel ticket ${no}?`)) return;

  t.status = "C";                         // record stays, only status changes
  findBus(t.busNo).seat[t.seatNo] = 0;    // seat is free again
  saveAll();

  const refund = t.fare - Math.floor(t.fare * 25 / 100);
  document.getElementById("ticketOut").innerHTML =
    msg("good", `Ticket ${no} cancelled. Refund: Rs ${refund} (25% deducted)`) + ticketCard(t, false);
}


/* ---------- search by name ---------- */
document.getElementById("searchBtn").addEventListener("click", () => {
  const key = document.getElementById("sName").value.trim().toLowerCase();
  const out = document.getElementById("searchOut");

  if (key == "") {
    out.innerHTML = msg("bad", "Type a name to search");
    return;
  }

  const result = tickets.filter(t => t.name.toLowerCase().includes(key));
  if (result.length == 0) {
    out.innerHTML = msg("bad", "No passenger found with this name.");
    return;
  }

  let rows = "";
  result.forEach(t => {
    const b = findBus(t.busNo);
    rows += `<tr><td>${t.ticketNo}</td><td>${t.name}</td><td>${t.busNo}</td><td>${t.seatNo}</td>
             <td>${b.from}-${b.to}</td><td>${b.date}</td><td>${t.status == "B" ? "Booked" : "Cancelled"}</td></tr>`;
  });
  out.innerHTML = `
    <div class="table-box"><table>
      <tr><th>Ticket</th><th>Name</th><th>Bus</th><th>Seat</th><th>Route</th><th>Date</th><th>Status</th></tr>
      ${rows}
    </table></div>`;
});


/* ---------- admin ---------- */
document.getElementById("loginBtn").addEventListener("click", () => {
  if (document.getElementById("aPass").value == "admin123") {
    document.getElementById("loginBox").classList.add("hidden");
    document.getElementById("adminArea").classList.remove("hidden");
    document.getElementById("aPass").value = "";
    document.getElementById("loginMsg").innerHTML = "";
    showAllBookings();
  } else {
    document.getElementById("loginMsg").innerHTML = msg("bad", "Wrong password!");
  }
});

document.getElementById("logoutBtn").addEventListener("click", () => {
  document.getElementById("adminArea").classList.add("hidden");
  document.getElementById("loginBox").classList.remove("hidden");
});

document.getElementById("addBusBtn").addEventListener("click", () => {
  const out = document.getElementById("addMsg");
  const no = parseInt(document.getElementById("nNo").value);
  const type = document.getElementById("nType").value.trim();
  const from = document.getElementById("nFrom").value.trim();
  const to = document.getElementById("nTo").value.trim();
  const d = document.getElementById("nDate").value;
  const time = document.getElementById("nTime").value;
  const fare = parseInt(document.getElementById("nFare").value);

  if (isNaN(no) || no <= 0 || findBus(no)) {
    out.innerHTML = msg("bad", "Invalid bus number or bus already exists!");
    return;
  }
  if (type == "" || from == "" || to == "" || d == "" || time == "" || isNaN(fare) || fare <= 0) {
    out.innerHTML = msg("bad", "Please fill all the fields");
    return;
  }

  const p = d.split("-");     // yyyy-mm-dd -> dd-mm-yyyy
  buses.push({
    busNo: no, type: type, from: from, to: to,
    date: `${p[2]}-${p[1]}-${p[0]}`, time: time, fare: fare,
    seat: new Array(TOTAL_SEATS + 1).fill(0)
  });
  saveAll();
  fillBusDropdowns();
  out.innerHTML = msg("good", `Bus ${no} added!`);
  ["nNo", "nType", "nFrom", "nTo", "nDate", "nTime", "nFare"].forEach(id => (document.getElementById(id).value = ""));
});

document.getElementById("listBtn").addEventListener("click", () => {
  const no = document.getElementById("listBus").value;
  const b = findBus(no);

  // only booked ones, sorted by seat number
  const list = tickets.filter(t => t.busNo == no && t.status == "B").sort((x, y) => x.seatNo - y.seatNo);

  let rows = "";
  let total = 0;
  list.forEach(t => {
    rows += `<tr><td>${t.seatNo}</td><td>${t.name}</td><td>${t.age}</td><td>${t.gender}</td><td>${t.phone}</td><td>${t.ticketNo}</td></tr>`;
    total += t.fare;
  });
  if (rows == "") rows = `<tr><td colspan="6">No passengers booked yet.</td></tr>`;

  document.getElementById("listOut").innerHTML = `
    <p class="hint">Bus ${b.busNo} &middot; ${b.from} to ${b.to} &middot; ${b.date}</p>
    <div class="table-box"><table>
      <tr><th>Seat</th><th>Name</th><th>Age</th><th>Sex</th><th>Mobile</th><th>Ticket</th></tr>
      ${rows}
    </table></div>
    <p><b>Seats booked:</b> ${list.length}/${TOTAL_SEATS} &nbsp; <b>Collection:</b> Rs ${total}</p>`;
});

function showAllBookings() {
  if (tickets.length == 0) {
    document.getElementById("allOut").innerHTML = `<p class="hint">No bookings yet.</p>`;
    return;
  }

  let rows = "";
  let booked = 0, cancelled = 0, total = 0;
  tickets.forEach(t => {
    rows += `<tr><td>${t.ticketNo}</td><td>${t.name}</td><td>${t.busNo}</td><td>${t.seatNo}</td><td>${t.phone}</td>
             <td>Rs ${t.fare}</td><td>${t.status == "B" ? "Booked" : "Cancelled"}</td></tr>`;
    if (t.status == "B") {
      booked++;
      total += t.fare;
    } else {
      cancelled++;
    }
  });

  document.getElementById("allOut").innerHTML = `
    <div class="table-box"><table>
      <tr><th>Ticket</th><th>Name</th><th>Bus</th><th>Seat</th><th>Mobile</th><th>Fare</th><th>Status</th></tr>
      ${rows}
    </table></div>
    <p><b>Booked:</b> ${booked} &nbsp; <b>Cancelled:</b> ${cancelled} &nbsp; <b>Collection:</b> Rs ${total}</p>`;
}


/* ---------- start ---------- */
fillBusDropdowns();
showBuses();
