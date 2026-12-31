# The server a host runs: the page, the wasm build and web/host.mjs. It holds no game data.
# Built by selfhost/d2-host, from the tree's root, after the wasm build.
FROM node:24-alpine
WORKDIR /app
COPY LICENSE LICENSE.MIT NOTICE ./
COPY web ./web
# The .br files are a package's (selfhost/pack); a build from the source tree has none.
COPY build-wasm/opend2.js* build-wasm/opend2.wasm* ./build-wasm/
ENV NODE_ENV=production D2_LISTEN=0.0.0.0 D2_PORT=8080 D2_DATA=/data D2_ACCESS_DIR=/access
# The invitations' volume takes this folder's mode when Docker first makes it, as the accounts' does.
RUN mkdir /access /keeper && chmod 1777 /access /keeper
USER node
EXPOSE 8080
HEALTHCHECK --interval=30s --timeout=5s --start-period=30s --start-interval=2s \
  CMD ["node", "-e", "fetch('http://127.0.0.1:'+process.env.D2_PORT+'/healthz').then((r)=>process.exit(r.ok?0:1),()=>process.exit(1))"]
ENTRYPOINT ["node", "web/host.mjs"]
