(function () {
const editor = document.getElementById('message-body');

/* Undo / Redo */
document.addEventListener('keydown', (e) => {
  if (e.ctrlKey && e.key === 'z' && !e.shiftKey) {
    e.preventDefault();
    document.execCommand('undo');
  }

  if ((e.ctrlKey && e.key === 'y') || (e.ctrlKey && e.shiftKey && e.key === 'Z')) {
    e.preventDefault();
    document.execCommand('redo');
  }
});

document.body.addEventListener('keydown', (e) => {
  if (e.key !== 'Enter' || e.shiftKey) return;

  const sel = window.getSelection();
  if (!sel || !sel.rangeCount) return;

  let node = sel.anchorNode;
  if (!node) return;
  if (node.nodeType === 3) node = node.parentNode;

  let n = node;
  while (n && n !== document.body) {
    if (n.nodeName === 'BLOCKQUOTE') return;
    if (n.nodeName === 'LI' || n.nodeName === 'UL' || n.nodeName === 'OL') return;
    n = n.parentNode;
  }

  e.preventDefault();
  document.execCommand('insertLineBreak', false, null);
}, true);

document.body.addEventListener('keyup', (e) => {
  if (e.key !== 'Enter' || e.shiftKey) return;

  const sel = window.getSelection();
  if (!sel || !sel.rangeCount) return;

  let node = sel.anchorNode;
  if (!node) return;
  if (node.nodeType === 3) node = node.parentNode;

  /* Count how many blockquote ancestors we are inside */
  let depth = 0;
  let n = node;
  while (n && n !== document.body) {
    if (n.nodeName === 'BLOCKQUOTE') depth++;
    n = n.parentNode;
  }

  /* Outdent once per level to break out of all enclosing blockquotes */
  for (let i = 0; i < depth; i++) {
    document.execCommand('outdent', false, null);
  }
}, true);

function insertImage(url) {
  const img = document.createElement('img');
  img.src = url;
  img.style.maxWidth = '100%';
  document.execCommand('insertHTML', false, img.outerHTML);
}

window.stampEditorInsertImage = (url) => {
  editor.focus();
  insertImage(url);
  window.webkit.messageHandlers.stampEditorChanged.postMessage('');
};

document.addEventListener('paste', (e) => {
  const data = e.clipboardData;
  if (!data) return;

  const html = data.getData('text/html');
  const text = data.getData('text/plain');
  const images = Array.from(data.files || []).filter((file) => file.type.startsWith('image/'));

  e.preventDefault();

  const htmlHasText = html && new DOMParser().parseFromString(html, 'text/html').body.textContent.trim() !== '';
  if ((images.length && !htmlHasText) || (!html && !text)) {
    window.webkit.messageHandlers.stampEditorPasteImage.postMessage('');
    return;
  }

  if (!html) {
    text.replace(/\r\n?/g, '\n').split('\n').forEach((line, i) => {
      if (i > 0) document.execCommand('insertLineBreak', false, null);
      if (line) document.execCommand('insertText', false, line);
    });
    return;
  }

  const doc = new DOMParser().parseFromString(html, 'text/html');
  doc.querySelectorAll('script, style, meta, link, title').forEach((el) => el.remove());
  doc.querySelectorAll('[style]').forEach((el) => {
    ['margin', 'margin-top', 'margin-bottom', 'line-height', 'padding-top', 'padding-bottom']
      .forEach((p) => el.style.removeProperty(p));
  });

  const blocks = Array.from(doc.body.querySelectorAll('p, div')).reverse();
  blocks.forEach((el) => {
    if (el.closest('blockquote, li')) {
      el.style.margin = '0';
      return;
    }
    const next = el.nextSibling;
    const frag = doc.createDocumentFragment();
    while (el.firstChild) frag.appendChild(el.firstChild);
    if (next || el.parentNode !== doc.body)
      frag.appendChild(doc.createElement('br'));
    el.replaceWith(frag);
  });

  document.execCommand('insertHTML', false, doc.body.innerHTML);
}, true);


let savedSelection = null;
const formatCommands = ['bold', 'italic', 'underline', 'strikethrough',
                        'insertUnorderedList', 'insertOrderedList'];

function updateFormatState() {
  const selection = window.getSelection();
  if (selection && selection.rangeCount) {
    const range = selection.getRangeAt(0);
    if (editor.contains(range.commonAncestorContainer) || range.commonAncestorContainer === document.body)
      savedSelection = range.cloneRange();
  }
  window.webkit.messageHandlers.stampEditorState.postMessage(
    [...formatCommands.map(command => document.queryCommandState(command)),
     document.queryCommandEnabled('undo'), document.queryCommandEnabled('redo')]);
}

window.stampEditorResetSelection = () => {
  savedSelection = null;
  updateFormatState();
};

window.stampEditorExecute = (command, argument) => {
  editor.focus();
  const selection = window.getSelection();
  if (savedSelection && savedSelection.startContainer.isConnected && savedSelection.endContainer.isConnected) {
    selection.removeAllRanges();
    selection.addRange(savedSelection);
  }
  const changed = document.execCommand(command, false, argument);
  updateFormatState();
  if (changed)
    window.webkit.messageHandlers.stampEditorChanged.postMessage('');
};

/* Automatic links: a URL, domain or e-mail address becomes a link once a
 * space or line break is typed after it. Bare domains need a known top
 * level domain, so that file names such as report.pdf stay plain text. */
const autoLinkTlds = new Set(['com', 'org', 'net', 'edu', 'gov', 'int', 'io', 'dev', 'app', 'info',
                              'eu', 'fr', 'de', 'uk', 'be', 'ch', 'nl', 'it', 'es', 'us', 'ca']);

function autoLinkHref(word) {
  if (/^(https?|ftp):\/\/[^\s/$.?#]\S*$/i.test(word))
    return word;
  if (/^[^\s@<>()]+@[a-z0-9-]+(\.[a-z0-9-]+)*\.[a-z]{2,}$/i.test(word))
    return 'mailto:' + word;
  if (/^www\.[a-z0-9-]+(\.[a-z0-9-]+)+(\/\S*)?$/i.test(word))
    return 'https://' + word;

  const domain = /^[a-z0-9-]+(\.[a-z0-9-]+)*\.([a-z]{2,})(\/\S*)?$/i.exec(word);
  if (domain && autoLinkTlds.has(domain[2].toLowerCase()))
    return 'https://' + word;

  return null;
}

function autoLinkBeforeCaret() {
  const sel = window.getSelection();
  if (!sel || !sel.rangeCount || !sel.isCollapsed)
    return;

  /* Step back over the space or line break that was just typed */
  sel.modify('move', 'backward', 'character');

  let node = sel.focusNode;
  let end = sel.focusOffset;
  if (node && node.nodeType === Node.ELEMENT_NODE && end > 0 && node.childNodes[end - 1].nodeType === Node.TEXT_NODE) {
    node = node.childNodes[end - 1];
    end = node.length;
  }

  if (!node || node.nodeType !== Node.TEXT_NODE || !editor.contains(node) || node.parentElement.closest('a')) {
    sel.modify('move', 'forward', 'character');
    return;
  }

  const text = node.data;
  let start = end;
  while (start > 0 && !/\s/.test(text[start - 1]))
    start--;

  /* Keep surrounding punctuation out of the link: "(see gnome.org)." */
  let trailing = 0;
  while (start < end && /[(\[{<"'«]/.test(text[start]))
    start++;
  while (end > start && /[.,;:!?)\]}>"'»]/.test(text[end - 1])) {
    end--;
    trailing++;
  }

  const href = start < end ? autoLinkHref(text.slice(start, end)) : null;
  if (!href) {
    sel.modify('move', 'forward', 'character');
    return;
  }

  const range = document.createRange();
  range.setStart(node, start);
  range.setEnd(node, end);
  sel.removeAllRanges();
  sel.addRange(range);
  document.execCommand('createLink', false, href);

  /* Back to where the caret was: past the punctuation and the typed character */
  sel.collapseToEnd();
  for (let i = 0; i <= trailing; i++)
    sel.modify('move', 'forward', 'character');

  const link = linkBeforeCaret(sel, href);
  if (link)
    autoLinkLast = { link, trailing, caret: caretOffset(sel) };
}

/* The selection does not reliably stay inside the new link, so look for
 * the last link with that address before the caret */
function linkBeforeCaret(sel, href) {
  const caret = sel.getRangeAt(0);
  let found = null;

  for (const link of editor.querySelectorAll('a')) {
    if (link.getAttribute('href') === href && caret.comparePoint(link, 0) < 0)
      found = link;
  }

  return found;
}

/* Number of characters before the caret, stable as long as the text does not change */
function caretOffset(sel) {
  const range = document.createRange();

  range.setStart(editor, 0);
  range.setEnd(sel.focusNode, sel.focusOffset);
  return range.toString().length;
}

/* Backspace right after a link was created removes the link again, keeping
 * the text. Moving the caret away and back in between is fine, any other
 * key, click or edit drops that possibility. */
let autoLinkLast = null;
const autoLinkNavigationKeys = new Set(['ArrowLeft', 'ArrowRight', 'ArrowUp', 'ArrowDown', 'Home', 'End',
                                        'PageUp', 'PageDown', 'Shift', 'Control', 'Alt', 'Meta']);

function undoAutoLink() {
  const last = autoLinkLast;
  const sel = window.getSelection();

  autoLinkLast = null;
  if (!last || !last.link.isConnected || !sel || !sel.rangeCount || !sel.isCollapsed ||
      caretOffset(sel) !== last.caret)
    return false;

  const range = document.createRange();
  range.selectNodeContents(last.link);
  sel.removeAllRanges();
  sel.addRange(range);
  document.execCommand('unlink', false, null);

  sel.collapseToEnd();
  for (let i = 0; i <= last.trailing; i++)
    sel.modify('move', 'forward', 'character');

  return true;
}

/* Line breaks are also inserted by the paste handler, only react to typed ones */
let autoLinkEnter = false;
document.addEventListener('keydown', (e) => {
  autoLinkEnter = e.key === 'Enter';

  if (e.key === 'Backspace' && !e.ctrlKey && !e.altKey && !e.shiftKey && undoAutoLink())
    e.preventDefault();
  else if (!autoLinkNavigationKeys.has(e.key))
    autoLinkLast = null;
}, true);
for (const type of ['mousedown', 'paste', 'cut', 'drop']) {
  document.addEventListener(type, () => {
    autoLinkLast = null;
  }, true);
}

document.addEventListener('input', (e) => {
  const typedBreak = autoLinkEnter && (e.inputType === 'insertLineBreak' || e.inputType === 'insertParagraph');

  autoLinkEnter = false;
  if (typedBreak || (e.inputType === 'insertText' && e.data && /^\s$/.test(e.data)))
    autoLinkBeforeCaret();
});

document.addEventListener('input', () => {
  window.webkit.messageHandlers.stampEditorChanged.postMessage('');
  updateFormatState();
});
document.addEventListener('selectionchange', updateFormatState);

})();
