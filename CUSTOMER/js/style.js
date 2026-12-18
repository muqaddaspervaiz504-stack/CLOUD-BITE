
// CLOUD BITE - Shopping Cart

let cart = [];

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

function updateCart() {
    let cartContainer = document.querySelector(".cart-item");
    let subtotalElement = document.querySelector(".cart-summary");

    // Check if cart section exists
    if (!cartContainer || !subtotalElement) {
        console.error("Cart section not found!");
        return;
    }

    let subtotal = 0;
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

    cartContainer.innerHTML = cartHTML;

    subtotalElement.innerHTML = `
        <h3>Order Summary</h3>
        <p>Subtotal: Rs. ${subtotal}</p>
        <p>Delivery: Rs. 0</p>
        <hr>
        <h3>Total: Rs. ${subtotal}</h3>
        <button type="button" onclick="checkoutCart()">Proceed to Checkout</button>
    `;
}

function changeQuantity(index, amount) {
    cart[index].quantity += amount;

    if (cart[index].quantity <= 0) {
        cart.splice(index, 1);
    }

    updateCart();
}

function removeFromCart(index) {
    cart.splice(index, 1);
    updateCart();
}

function checkoutCart() {
    if (cart.length === 0) {
        alert("Your cart is empty!");
        return;
    }

    alert("Your order is ready for checkout!");
}
