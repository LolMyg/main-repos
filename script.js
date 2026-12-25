const burger = document.getElementById("burger");
const nav = document.querySelector('nav');

function burgermenu() {
    nav.classList.toggle('active')
    burger.classList.toggle('active');
}

burger.addEventListener('click', burgermenu);


document.querySelectorAll('form').forEach(form => {
    if (form.id === 'feedback-form' || form.id === 'add-friend-form') return;
    form.addEventListener('submit', e => {
        e.preventDefault();
        alert('Форма отправлена (демо, без сервера)');
    });
});

/* ---------- Часы в подвале ---------- */
function initClock() {
    const footerP = document.querySelector('footer p');
    if (!footerP || document.getElementById('clock')) return;

    const clock = document.createElement('span');
    clock.id = 'clock';
    clock.className = 'clock';
    footerP.appendChild(document.createTextNode(' | '));
    footerP.appendChild(clock);

    const pad = (n) => String(n).padStart(2, '0');
    const update = () => {
        const now = new Date();
        clock.textContent = `${pad(now.getHours())}:${pad(now.getMinutes())}:${pad(now.getSeconds())}`;
    };
    update();
    setInterval(update, 1000);
}

/* ---------- Тёмная тема ---------- */
function initTheme() {
    const KEY = 'site-theme';
    const header = document.querySelector('header');
    if (!header) return;

    const btn = document.createElement('button');
    btn.type = 'button';
    btn.id = 'theme-toggle';
    btn.className = 'theme-toggle';
    btn.setAttribute('aria-label', 'Переключить тёмную тему');
    btn.textContent = '🌙 Тёмная тема';

    const navEl = header.querySelector('nav');
    if (navEl) header.insertBefore(btn, navEl);
    else header.appendChild(btn);

    const apply = (theme) => {
        const dark = theme === 'dark';
        document.body.classList.toggle('dark-theme', dark);
        btn.textContent = dark ? '☀️ Светлая тема' : '🌙 Тёмная тема';
        btn.setAttribute('aria-pressed', String(dark));
    };

    apply(localStorage.getItem(KEY) || 'light');

    btn.addEventListener('click', () => {
        const next = document.body.classList.contains('dark-theme') ? 'light' : 'dark';
        localStorage.setItem(KEY, next);
        apply(next);
    });
}

/* ---------- Модальное окно ---------- */
function initGreetingModal() {
    const openBtn = document.getElementById('show-greeting');
    const modal = document.getElementById('greeting-modal');
    if (!openBtn || !modal) return;

    const closeBtn = document.getElementById('greeting-close');
    const open = () => { modal.classList.add('visible'); modal.setAttribute('aria-hidden', 'false'); };
    const close = () => { modal.classList.remove('visible'); modal.setAttribute('aria-hidden', 'true'); };

    openBtn.addEventListener('click', open);
    if (closeBtn) closeBtn.addEventListener('click', close);
    modal.addEventListener('click', (e) => { if (e.target === modal) close(); });
    document.addEventListener('keydown', (e) => {
        if (e.key === 'Escape' && modal.classList.contains('visible')) close();
    });
}

/* ---------- Универсальный toggle ---------- */
function initToggle(btnId, blockId, showText, hideText) {
    const btn = document.getElementById(btnId);
    const block = document.getElementById(blockId);
    if (!btn || !block) return;

    btn.addEventListener('click', () => {
        const hidden = block.classList.toggle('is-hidden');
        btn.textContent = hidden ? showText : hideText;
        btn.setAttribute('aria-expanded', String(!hidden));
    });
}

/* ---------- Добавление друга ---------- */
function initAddFriend() {
    const openBtn = document.getElementById('add-friend-btn');
    const form = document.getElementById('add-friend-form');
    if (!openBtn || !form) return;

    const input = document.getElementById('friend-name');
    const error = document.getElementById('friend-name-error');
    const cards = document.querySelector('#friends .cards');
    if (!input || !cards) return;

    openBtn.addEventListener('click', () => {
        const hidden = form.classList.toggle('is-hidden');
        openBtn.setAttribute('aria-expanded', String(!hidden));
        if (!hidden) input.focus();
    });

    form.addEventListener('submit', (e) => {
        e.preventDefault();
        if (error) error.textContent = '';

        const name = input.value.trim();
        if (name.length < 2) {
            if (error) error.textContent = 'Введите имя (минимум 2 символа)';
            input.focus();
            return;
        }

        const card = document.createElement('article');
        card.className = 'card';

        card.appendChild(document.createTextNode(name + ' '));

        const gnome = document.createElement('img');
        gnome.src = 'images/gnome.svg';
        gnome.alt = 'Гном';
        gnome.width = 50;
        gnome.height = 50;
        card.appendChild(gnome);

        cards.appendChild(card);

        form.reset();
        form.classList.add('is-hidden');
        openBtn.setAttribute('aria-expanded', 'false');
    });
}

/* ---------- Галерея ---------- */
function initGallery() {
    const mainImage = document.getElementById('gallery-main');
    const caption = document.getElementById('gallery-caption');
    const thumbs = document.querySelector('.gallery-thumbs');
    if (!mainImage || !thumbs) return;

    thumbs.addEventListener('click', (e) => {
        const thumb = e.target.closest('.gallery-thumb');
        if (!thumb) return;

        mainImage.src = thumb.dataset.src;
        mainImage.alt = thumb.dataset.alt || '';
        if (caption) caption.textContent = thumb.dataset.caption || thumb.dataset.alt || '';

        thumbs.querySelectorAll('.gallery-thumb').forEach(t => t.classList.remove('is-active'));
        thumb.classList.add('is-active');
    });
}

/* ---------- Слайдер ---------- */
function initSlider() {
    const image = document.getElementById('slider-image');
    const caption = document.getElementById('slider-caption');
    const prev = document.getElementById('slider-prev');
    const next = document.getElementById('slider-next');
    const dotsContainer = document.getElementById('slider-dots');
    if (!image || !prev || !next) return;

    const slides = [
        { src: 'images/games-hobby.png', alt: 'Игры', caption: 'Игры' },
        { src: 'images/books-hobby.jpg', alt: 'Книги', caption: 'Книги' },
        { src: 'images/films-hobby.png', alt: 'Фильмы и сериалы', caption: 'Фильмы и сериалы' }
    ];
    let index = 0;

    const render = () => {
        const s = slides[index];
        image.src = s.src;
        image.alt = s.alt;
        if (caption) caption.textContent = s.caption;
        if (dotsContainer) {
            dotsContainer.querySelectorAll('.slider__dot').forEach((d, i) => {
                d.classList.toggle('is-active', i === index);
                d.setAttribute('aria-current', i === index ? 'true' : 'false');
            });
        }
    };
    const go = (delta) => { index = (index + delta + slides.length) % slides.length; render(); };

    prev.addEventListener('click', () => go(-1));
    next.addEventListener('click', () => go(1));

    if (dotsContainer) {
        slides.forEach((_, i) => {
            const dot = document.createElement('button');
            dot.type = 'button';
            dot.className = 'slider__dot';
            dot.setAttribute('aria-label', `Слайд ${i + 1}`);
            dot.addEventListener('click', () => { index = i; render(); });
            dotsContainer.appendChild(dot);
        });
    }
    render();
}

/* ---------- Валидация формы обратной связи ---------- */
function initFeedbackForm() {
    const form = document.getElementById('feedback-form');
    if (!form) return;

    const name = document.getElementById('feedback-name');
    const email = document.getElementById('feedback-email');
    const theme = document.getElementById('feedback-theme');
    const message = document.getElementById('feedback-message');
    const consent = document.getElementById('feedback-consent');
    const nameError = document.getElementById('feedback-name-error');
    const emailError = document.getElementById('feedback-email-error');
    const themeError = document.getElementById('feedback-theme-error');
    const messageError = document.getElementById('feedback-message-error');
    const consentError = document.getElementById('feedback-consent-error');
    const success = document.getElementById('feedback-success');
    if (!name || !email || !theme || !message || !consent) return;

    const emailPattern = /^[^\s@]+@[^\s@]+\.[^\s@]+$/;
    const setErr = (el, text) => { if (el) el.textContent = text || ''; };

    form.addEventListener('submit', (e) => {
        e.preventDefault();
        let valid = true;

        setErr(nameError, '');
        setErr(emailError, '');
        setErr(themeError, '');
        setErr(messageError, '');
        setErr(consentError, '');
        if (success) success.textContent = '';

        if (name.value.trim().length < 2) { setErr(nameError, 'Имя должно содержать минимум 2 символа'); valid = false; }
        if (!emailPattern.test(email.value.trim())) { setErr(emailError, 'Введите корректный email'); valid = false; }
        if (theme.value.trim().length < 3) { setErr(themeError, 'Тема должна содержать минимум 3 символа'); valid = false; }
        if (message.value.trim().length < 10) { setErr(messageError, 'Сообщение должно содержать минимум 10 символов'); valid = false; }
        if (!consent.checked) { setErr(consentError, 'Необходимо согласие на обработку данных'); valid = false; }

        if (valid) {
            if (success) success.textContent = 'Форма заполнена корректно!';
            form.reset();
        }
    });
}

/* ---------- Фильтр компонентов ---------- */
function initComponentFilter() {
    const select = document.getElementById('component-filter');
    const tbody = document.getElementById('components-tbody');
    const count = document.getElementById('filter-count');
    if (!select || !tbody) return;

    const rows = Array.from(tbody.querySelectorAll('tr'));
    const apply = () => {
        const v = select.value;
        let visible = 0;
        rows.forEach(row => {
            const match = v === 'all' || row.dataset.tech === v;
            row.classList.toggle('is-hidden', !match);
            if (match) visible++;
        });
        if (count) count.textContent = `Показано: ${visible} из ${rows.length}`;
    };
    select.addEventListener('change', apply);
    apply();
}

/* ---------- Запуск ---------- */
function initAll() {
    initClock();
    initTheme();
    initGreetingModal();
    initToggle('toggle-bio', 'bio-details', 'Показать подробности', 'Скрыть подробности');
    initToggle('toggle-schedule', 'schedule', 'Показать расписание', 'Скрыть расписание');
    initToggle('toggle-infra', 'infra-layer', 'Показать инфраструктурный слой', 'Скрыть инфраструктурный слой');
    initAddFriend();
    initGallery();
    initSlider();
    initFeedbackForm();
    initComponentFilter();
}

if (document.readyState === 'loading') {
    document.addEventListener('DOMContentLoaded', initAll);
} else {
    initAll();
}