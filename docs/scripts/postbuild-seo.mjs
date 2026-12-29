import { copyFile, readdir, readFile, writeFile } from 'node:fs/promises';
import path from 'node:path';

const SITE_URL = 'https://beremiz.diasgarcia.com';
const themeDir = path.resolve(process.cwd(), 'docs', 'theme');
const bookDir = path.resolve(process.cwd(), 'docs', 'book');
const today = new Date().toISOString().slice(0, 10);
const EXTRA_ICONS = [
  'favicon.ico',
  'favicon-48x48.png',
  'favicon-96x96.png',
  'apple-touch-icon.png',
  'icon-192.png',
  'icon-512.png',
];

async function collectHtmlFiles(dir, baseDir = dir) {
  const entries = await readdir(dir, { withFileTypes: true });
  const files = [];

  for (const entry of entries) {
    const fullPath = path.join(dir, entry.name);
    if (entry.isDirectory()) {
      files.push(...(await collectHtmlFiles(fullPath, baseDir)));
    } else if (entry.isFile() && entry.name.endsWith('.html')) {
      files.push(path.relative(baseDir, fullPath).split(path.sep).join('/'));
    }
  }

  return files.sort();
}

function pageUrlFromRel(relPath) {
  if (relPath === 'index.html') {
    return `${SITE_URL}/`;
  }
  if (relPath.endsWith('/index.html')) {
    return `${SITE_URL}/${relPath.slice(0, -'index.html'.length)}`;
  }
  if (relPath.endsWith('.html')) {
    return `${SITE_URL}/${relPath.slice(0, -'.html'.length)}`;
  }
  return `${SITE_URL}/${relPath}`;
}

async function injectCanonicalAndOgUrl(relPath) {
  const filePath = path.join(bookDir, relPath);
  const html = await readFile(filePath, 'utf8');
  const isNoIndex = relPath === '404.html' || relPath === 'print.html' || relPath === 'toc.html';
  const url = pageUrlFromRel(relPath);

  let updated = html;
  if (isNoIndex) {
    updated = updated.replace(
      /<meta name="robots" content="[^"]*">/,
      '<meta name="robots" content="noindex, follow">'
    );
  } else if (!updated.includes('rel="canonical"')) {
    updated = updated.replace(
      '</head>',
      `  <link rel="canonical" href="${url}">\n  <meta property="og:url" content="${url}">\n</head>`
    );
  }

  if (updated !== html) {
    await writeFile(filePath, updated, 'utf8');
  }
}

async function main() {
  const htmlFiles = await collectHtmlFiles(bookDir);
  const indexable = htmlFiles.filter(
    (f) => f !== '404.html' && f !== 'print.html' && f !== 'toc.html'
  );

  for (const relPath of htmlFiles) {
    await injectCanonicalAndOgUrl(relPath);
  }

  const sitemapUrls = indexable
    .map((rel) => {
      const loc = pageUrlFromRel(rel);
      const priority = rel === 'index.html' ? '1.0' : '0.8';
      return `  <url>\n    <loc>${loc}</loc>\n    <lastmod>${today}</lastmod>\n    <priority>${priority}</priority>\n  </url>`;
    })
    .join('\n');

  const sitemapXml = [
    '<?xml version="1.0" encoding="UTF-8"?>',
    '<urlset xmlns="http://www.sitemaps.org/schemas/sitemap/0.9">',
    sitemapUrls,
    '</urlset>',
    '',
  ].join('\n');

  const robotsTxt = `User-agent: *\nAllow: /\n\nSitemap: ${SITE_URL}/sitemap.xml\n`;

  const manifest = {
    name: 'beremiz',
    short_name: 'beremiz',
    description:
      'Mentoria progressiva de algoritmos e estruturas de dados guiada por agentes de IA até problemas reais do LeetCode.',
    lang: 'pt-BR',
    start_url: '/',
    display: 'standalone',
    background_color: '#0e1525',
    theme_color: '#0e1525',
    icons: [
      { src: '/icon-192.png', sizes: '192x192', type: 'image/png' },
      { src: '/icon-512.png', sizes: '512x512', type: 'image/png' },
    ],
  };

  const llmsTxt = [
    '# beremiz',
    '',
    '> Mentoria progressiva de algoritmos e estruturas de dados guiada por agentes de IA — agnóstica de linguagem, do zero a problemas reais do LeetCode.',
    '',
    `- Documentação: ${SITE_URL}/`,
    '- Repositório: https://github.com/diasgarcia/beremiz',
    '- Pacote npm: https://www.npmjs.com/package/@diasgarcia/beremiz',
    '- Licença: GNU AGPL-3.0-only',
    '',
    '## Páginas',
    '',
    ...indexable.map((rel) => `- ${pageUrlFromRel(rel)}`),
    '',
  ].join('\n');

  const headers = [
    '/*',
    '  X-Content-Type-Options: nosniff',
    '  X-Frame-Options: DENY',
    '  Referrer-Policy: strict-origin-when-cross-origin',
    '  Permissions-Policy: camera=(), microphone=(), geolocation=()',
    '  Strict-Transport-Security: max-age=31536000; includeSubDomains',
    "  Content-Security-Policy: default-src 'self'; script-src 'self' 'unsafe-inline' https://static.cloudflareinsights.com; style-src 'self' 'unsafe-inline'; font-src 'self' data:; img-src 'self' data:; connect-src 'self' https://cloudflareinsights.com; base-uri 'self'; frame-ancestors 'none'; object-src 'none'",
    '',
    '/images/*',
    '  Cache-Control: public, max-age=2592000',
    '',
    '/fonts/*',
    '  Cache-Control: public, max-age=31536000, immutable',
    '',
  ].join('\n');

  const redirects = [
    '/guias/curriculo-e-vida-real /guias/curriculo-e-bosses 301',
    '/guias/curriculo-e-vida-real.html /guias/curriculo-e-bosses 301',
    '/guias/language-packs /configuracao/language-packs 301',
    '/guias/language-packs.html /configuracao/language-packs 301',
    '/guias/skills-e-agentes /guias/skills-e-dicas 301',
    '/guias/skills-e-agentes.html /guias/skills-e-dicas 301',
    '',
  ].join('\n');

  await Promise.all([
    writeFile(path.join(bookDir, 'sitemap.xml'), sitemapXml, 'utf8'),
    writeFile(path.join(bookDir, 'robots.txt'), robotsTxt, 'utf8'),
    writeFile(path.join(bookDir, 'manifest.webmanifest'), `${JSON.stringify(manifest, null, 2)}\n`, 'utf8'),
    writeFile(path.join(bookDir, 'llms.txt'), llmsTxt, 'utf8'),
    writeFile(path.join(bookDir, '_headers'), headers, 'utf8'),
    writeFile(path.join(bookDir, '_redirects'), redirects, 'utf8'),
    ...EXTRA_ICONS.map((icon) => copyFile(path.join(themeDir, icon), path.join(bookDir, icon))),
  ]);

  console.log(
    `beremiz SEO gerado: ${indexable.length} páginas, sitemap.xml, robots.txt, llms.txt, manifest.webmanifest, _headers e _redirects.`
  );
}

main().catch((err) => {
  console.error(err);
  process.exit(1);
});
