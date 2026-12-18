
// CLOUD BITE - Shopping Cart & Orders

let cart = JSON.parse(localStorage.getItem("cloudBiteCart")) || [];


// SAVE CART
function saveCart() {
    localStorage.setItem("cloudBiteCart", JSON.stringify(cart));
}


// ADD FOOD TO CART
function addToCart(name, price) {

    let existingItem = cart.find(item => item.name === name);

    if (existingItem) {
        existingItem.quantity++;
    } else {
        cart.push({
            name: name,
            price: price,
            quantity: 1
        });
    }

    updateCart();
    alert(name + " added to cart!");
}


// UPDATE CART
function updateCart() {

    let cartContainer = document.querySelector(".cart-item");
    let subtotalElement = document.querySelector(".cart-summary");

    if (!cartContainer || !subtotalElement) return;

    let subtotal = 0;
    let delivery = cart.length > 0 ? 150 : 0;
    let cartHTML = "";

    if (cart.length === 0) {

        cartHTML = `
            <h3>Your Cart is Empty</h3>
            <p>Add delicious food from our menu to get started.</p>
            <a href="#popular" class="btn">Explore Food</a>
        `;

    } else {

        cart.forEach((item, index) => {

            let itemTotal = item.price * item.quantity;
            subtotal += itemTotal;

            cartHTML += `
                <div class="cart-product">
                    <h3>${item.name}</h3>
                    <p>Price: Rs. ${item.price}</p>
                    <p>Quantity: ${item.quantity}</p>
                    <p>Total: Rs. ${itemTotal}</p>

                    <button onclick="changeQuantity(${index}, -1)">-</button>
                    <button onclick="changeQuantity(${index}, 1)">+</button>
                    <button onclick="removeFromCart(${index})">Remove</button>
                </div>
                <hr>
            `;
        });
    }

    let total = subtotal + delivery;

    cartContainer.innerHTML = cartHTML;

    subtotalElement.innerHTML = `
        <h3>Order Summary</h3>
        <p>Subtotal: Rs. ${subtotal}</p>
        <p>Delivery Charges: Rs. ${delivery}</p>
        <hr>
        <h3>Total: Rs. ${total}</h3>

        <button type="button" onclick="checkoutCart()">
            Proceed to Checkout
        </button>

        <button type="button" onclick="clearCart()">
            Clear Cart
        </button>
    `;

    saveCart();
}


// CHANGE QUANTITY
function changeQuantity(index, amount) {

    if (!cart[index]) return;

    cart[index].quantity += amount;

    if (cart[index].quantity <= 0) {
        cart.splice(index, 1);
    }

    updateCart();
}


// REMOVE ITEM
function removeFromCart(index) {

    cart.splice(index, 1);
    updateCart();
}


// CLEAR CART
function clearCart() {

    if (cart.length === 0) {
        alert("Your cart is already empty!");
        return;
    }

    if (confirm("Are you sure you want to clear your cart?")) {
        cart = [];
        updateCart();
        alert("Cart cleared successfully!");
    }
}


// CHECKOUT AND PLACE ORDER
function checkoutCart() {

    if (cart.length === 0) {
        alert("Your cart is empty!");
        return;
    }

    let subtotal = 0;

    cart.forEach(item => {
        subtotal += item.price * item.quantity;
    });

    let delivery = 150;
    let total = subtotal + delivery;

    let confirmation = confirm(
        "===== CLOUD BITE CHECKOUT =====\n\n" +
        "Subtotal: Rs. " + subtotal + "\n" +
        "Delivery Charges: Rs. " + delivery + "\n" +
        "Total Amount: Rs. " + total + "\n\n" +
        "Payment Method: Cash on Delivery\n\n" +
        "Do you want to confirm your order?"
    );

    if (!confirmation) {
        alert("Checkout cancelled. Your cart is محفوظ.");
        return;
    }

    let orders = JSON.parse(
        localStorage.getItem("cloudBiteOrders")
    ) || [];

    let newOrder = {
        orderID: Date.now(),
        items: [...cart],
        subtotal: subtotal,
        delivery: delivery,
        total: total,
        date: new Date().toLocaleString(),
        status: "Order Placed",
        payment: "Cash on Delivery"
    };

    orders.push(newOrder);

    localStorage.setItem(
        "cloudBiteOrders",
        JSON.stringify(orders)
    );

    cart = [];

    updateCart();
    displayOrders();

    alert("Your order has been placed successfully!");

    document.querySelector("#orders").scrollIntoView({
        behavior: "smooth"
    });
}


// DISPLAY MY ORDERS
function displayOrders() {

    let ordersContainer = document.querySelector(".orders-container");

    if (!ordersContainer) return;

    let orders = JSON.parse(
        localStorage.getItem("cloudBiteOrders")
    ) || [];

    if (orders.length === 0) {

        ordersContainer.innerHTML = `
            <div class="order-empty">
                <h3>No Orders Yet!</h3>
                <p>Your placed orders will appear here.</p>
                <a href="#menu" class="btn">Order Now</a>
            </div>
        `;

        return;
    }

    let ordersHTML = "";

    orders.forEach(order => {

        let itemsHTML = "";

        order.items.forEach(item => {

            itemsHTML += `
                <p>${item.name} × ${item.quantity}
                — Rs. ${item.price * item.quantity}</p>
            `;
        });

        ordersHTML += `
            <div class="cart-product">

                <h3>Order #${order.orderID}</h3>

                <p>Date: ${order.date}</p>

                <h4>Ordered Items:</h4>

                ${itemsHTML}

                <p>Subtotal: Rs. ${order.subtotal ?? order.total}</p>

                <p>Delivery Charges: Rs. ${order.delivery ?? 0}</p>

                <h3>Total: Rs. ${order.total}</h3>

                <p>Payment: ${order.payment}</p>

                <p>Status: ${order.status}</p>

            </div>
            <hr>
        `;
    });

    ordersContainer.innerHTML = ordersHTML;
}


/* ============================= */
/* CUSTOMER PROFILE FUNCTIONALITY */
/* ============================= */

// LOAD SAVED PROFILE
function loadProfile() {

    const savedProfile = JSON.parse(
        localStorage.getItem("cloudBiteProfile")
    );

    if (savedProfile) {

        document.getElementById("profileName").value =
            savedProfile.name;

        document.getElementById("profilePhone").value =
            savedProfile.phone;

        document.getElementById("profileAddress").value =
            savedProfile.address;
    }
}


// UPDATE CUSTOMER PROFILE
const profileForm = document.getElementById("profileForm");

if (profileForm) {

    loadProfile();

    profileForm.addEventListener("submit", function(event) {

        event.preventDefault();

        const profile = {
            name: document.getElementById("profileName").value.trim(),
            phone: document.getElementById("profilePhone").value.trim(),
            address: document.getElementById("profileAddress").value.trim()
        };

        localStorage.setItem(
            "cloudBiteProfile",
            JSON.stringify(profile)
        );

        alert("Your profile has been updated successfully!");

    });
}


/* ============================= */
/* MEAL PLAN SELECTION */
/* ============================= */

function selectPlan(planName, planPrice) {

    const selectedPlan = {
        name: planName,
        price: planPrice,
        date: new Date().toLocaleDateString()
    };

    localStorage.setItem(
        "cloudBiteMealPlan",
        JSON.stringify(selectedPlan)
    );

    displayMealPlan();

    alert(
        planName + " selected successfully!\nPrice: Rs. " + planPrice
    );

}


/* ============================= */
/* DISPLAY MY MEAL PLAN */
/* ============================= */

function displayMealPlan() {

    const planDetails = document.getElementById("mealPlanDetails");

    if (!planDetails) return;

    const savedPlan = JSON.parse(
        localStorage.getItem("cloudBiteMealPlan")
    );

    if (!savedPlan) {

        planDetails.innerHTML = `
            <p>You have not selected any meal plan yet.</p>
        `;

        return;
    }

    planDetails.innerHTML = `
        <h3>${savedPlan.name}</h3>
        <p>Plan Price: Rs. ${savedPlan.price}</p>
        <p>Selection Date: ${savedPlan.date}</p>
        <p>Status: Selected</p>
    `;
}


/* ============================= */
/* CONTACT FORM VALIDATION */
/* ============================= */

const contactForm = document.getElementById("contactForm");

if (contactForm) {

    contactForm.addEventListener("submit", function(event) {

        event.preventDefault();

        const name = document.getElementById("contactName").value.trim();
        const email = document.getElementById("contactEmail").value.trim();
        const message = document.getElementById("contactMessage").value.trim();

        const error = document.getElementById("contactError");

        const emailPattern = /^[^\s@]+@[^\s@]+\.[^\s@]+$/;

        error.style.color = "#c0392b";

        if (name.length < 3) {
            error.textContent = "Name must contain at least 3 characters.";
            return;
        }

        if (!emailPattern.test(email)) {
            error.textContent = "Please enter a valid email address.";
            return;
        }

        if (message.length < 10) {
            error.textContent = "Message must contain at least 10 characters.";
            return;
        }

        error.style.color = "green";

        error.textContent = "Your message has been submitted successfully!";

        contactForm.reset();

    });
}


/* ============================= */
/* LOAD SAVED DATA */
/* ============================= */

document.addEventListener("DOMContentLoaded", function() {

    updateCart();

    displayOrders();

    displayMealPlan();

});
