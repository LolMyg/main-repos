const burger = document.getElementById("burger");
const nav = document.querySelector('nav');

function burgermenu() {
    nav.classList.toggle('active')
    burger.classList.toggle('active');
}

burger.addEventListener('click', burgermenu);


document.querySelectorAll('form').forEach(form => {
    form.addEventListener('submit', e => {
        e.preventDefault();
        alert('Форма отправлена (демо, без сервера)');
    });
});