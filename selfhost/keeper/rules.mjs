// What the keeper takes from its caller, checked here and nowhere else, and what it lets out of a
// log. Nothing of a request is ever used as a command, a path or an address to download from.
import { isIPv4 } from 'node:net';

export const LINE = 2048;  // bytes a request may have
export const LINES = 500;  // log lines at most

const number = (most) => (value) => /^[1-9][0-9]{0,4}$/.test(value) && Number(value) <= most;
const onOff = (value) => value === 'on' || value === 'off';
// A web address players open: no user, query or fragment. Empty: what the server works out itself.
function address(value) {
  if (value === '') return true;
  if (value.length > 200 || !/^https?:\/\/[A-Za-z0-9]([A-Za-z0-9.-]*[A-Za-z0-9])?(:[1-9][0-9]{0,4})?(\/[A-Za-z0-9._~/-]*)?$/.test(value)) return false;
  try { return Boolean(new URL(value)); } catch { return false; }
}

export const SETTINGS = {
  D2_PORT: number(65535),
  D2_BIND: (value) => isIPv4(value),
  D2_URL: address,
  D2_REALM: onOff,
  D2_MAX_PER_IP: number(1000),
  D2_HTTPS: onOff,
};

// A request's line into { verb, args }, or { error }. The words are percent-encoded, as on the
// realm's channel.
export function parse(line) {
  const no = { error: 'That is not a request of this keeper.' };
  if (typeof line !== 'string' || line.length > LINE || !/^[\x20-\x7e]*$/.test(line)) return no;
  let words;
  try { words = line.split(' ').map(decodeURIComponent); } catch { return no; }
  const [verb, ...args] = words;
  if (['state', 'restart', 'check-update', 'update', 'job'].includes(verb)) return args.length ? no : { verb, args: [] };
  if (verb === 'logs') {
    const [service, lines] = args;
    if (args.length !== 2 || (service !== 'web' && service !== 'realm') || !number(LINES)(lines)) return no;
    return { verb, args: [service, Number(lines)] };
  }
  if (verb === 'set') {
    if (!args.length || args.length % 2 || args.length > 2 * Object.keys(SETTINGS).length) return no;
    const changes = {};
    for (let i = 0; i < args.length; i += 2) {
      const [name, value] = [args[i], args[i + 1]];
      if (!Object.hasOwn(SETTINGS, name) || Object.hasOwn(changes, name)) return no;
      if (!SETTINGS[name](value)) return { error: `"${name}" cannot be that.` };
      changes[name] = value;
    }
    return { verb, args: [changes] };
  }
  return no;
}

// What the settings as they would be do not allow. settings: the remembered ones with the changes.
export function conflict(settings) {
  if (settings.D2_HTTPS !== 'on') return null;
  let url = null;
  try { url = new URL(settings.D2_URL); } catch { /* none */ }
  if (url?.protocol !== 'https:' || url.port || isIPv4(url.hostname) || !url.hostname.includes('.')) {
    return 'HTTPS by itself needs a web address of the form https://play.example.com/, without a port.';
  }
  return null;
}

// Neither web nor realm writes a code or a password into its log; this is the second line.
export function redact(text) {
  return text
    .replace(/\x1b\[[0-9;]*[A-Za-z]/g, '')
    .replace(/[^\t\n\x20-\x7e\u00a0-\uffff]/g, '?')
    .replace(/((?:admin|invite)#)\S+/g, '$1[removed]')
    .replace(/((?:password|passwd|code)\s*[:=]\s*)\S+/gi, '$1[removed]')
    .replace(/(reset code for [^:]*:\s*)\S+/gi, '$1[removed]')
    // An invitation's or the admin link's code, and a password reset code (realm/Account.cpp).
    .replace(/(?<![A-Za-z0-9_-])(?=[A-Za-z_-]*[A-Z0-9])[A-Za-z0-9_-]{22}(?![A-Za-z0-9_-])/g, '[removed]')
    .replace(/\b(?=[A-Z]*[2-9])[A-HJ-NP-Z2-9]{10}\b/g, '[removed]');
}

// The answer as one line of ASCII: the caller reads it a byte a letter.
export const answer = (what) => `${JSON.stringify(what).replace(/[\u0080-\uffff]/g, (c) => `\\u${c.charCodeAt(0).toString(16).padStart(4, '0')}`)}\n`;
