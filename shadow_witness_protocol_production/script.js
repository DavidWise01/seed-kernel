const cards = document.querySelectorAll('.triad-card,.loop-step,.state-list article,.spec-card');
const observer = new IntersectionObserver((entries)=>{
  for (const e of entries) if (e.isIntersecting) e.target.classList.add('visible');
},{threshold:.12});
cards.forEach(c=>observer.observe(c));
window.addEventListener('pointermove', e => {
  document.documentElement.style.setProperty('--mx', `${e.clientX}px`);
  document.documentElement.style.setProperty('--my', `${e.clientY}px`);
});
