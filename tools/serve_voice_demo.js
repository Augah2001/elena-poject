const http = require('http');
const fs = require('fs');
const path = require('path');

const port = Number(process.env.PORT || 8088);
const file = path.join(__dirname, 'voice_demo.html');

const server = http.createServer((req, res) => {
  if (req.url !== '/' && req.url !== '/voice_demo.html') {
    res.writeHead(404, { 'Content-Type': 'text/plain' });
    res.end('Not found');
    return;
  }
  fs.readFile(file, (err, data) => {
    if (err) {
      res.writeHead(500, { 'Content-Type': 'text/plain' });
      res.end(String(err));
      return;
    }
    res.writeHead(200, { 'Content-Type': 'text/html; charset=utf-8' });
    res.end(data);
  });
});

server.listen(port, '127.0.0.1', () => {
  console.log(`Voice demo running at http://127.0.0.1:${port}/`);
});
