# Device integration review

Read-only review of [vitalisense-web main at f72dc82](https://github.com/juliusbundalian/vitalisense-web/tree/f72dc829406eacad3db54cc31cc188e996f8b695) and local `phase-2-access-patients` at `1af5f96` on 2026-12-27. The [main Functions entry point](https://github.com/juliusbundalian/vitalisense-web/blob/f72dc829406eacad3db54cc31cc188e996f8b695/functions/src/index.ts) exports no endpoints. The local commit adds staff access, patient, grant and history callables. Neither reviewed revision implements the device API.

## Backend dependencies

The web project uses local Firebase Auth, Firestore, Functions and Hosting emulators with synthetic data. Firestore rules deny direct client access. The local staff workflow checks verified identity, a second factor, App Check, membership and grants. The device needs separate enrollment, authenticated pairing and signed HTTPS endpoints. Confirm the approved origin, certificate trust chain, provisioning, revocation, clock synchronization and signature format before integration.

The [web design](https://github.com/juliusbundalian/vitalisense-web/blob/f72dc829406eacad3db54cc31cc188e996f8b695/docs/superpowers/specs/2026-12-27-vitali-sense-design.md) proposes a device directory with active keys and organization scope, device bindings and attempts, and immutable patient session records. An administrator enrolls each unit. A clinician pairs it with local device confirmation and approves a single patient binding per attempt. The server resolves the patient. The device persists a new session ID and requests a fresh binding before starting. Require online authorization for each start pending an explicit offline-start policy.

| Proposed signed POST | Request | Expected reply |
|---|---|---|
| `/v1/pairing/pending` | schemaVersion, deviceId | 200 pending challenge and expiry or no request |
| `/v1/pairing/confirm` | deviceId, pairingId, challenge, schemaVersion after local confirmation | 200 paired or matching receipt |
| `/v1/binding` | schemaVersion, deviceId, proposedSessionId | 200 bindingId or null, serverTime, startBy, revision |
| `/v1/sessions/start` | Common envelope | 201 accepted, sessionId, state, receivedAt |
| `/v1/sessions/result` | Envelope and result | 201 stored, sessionId, disposition, receivedAt |

## Payload and synchronization

The [shared parser](https://github.com/juliusbundalian/vitalisense-web/blob/f72dc829406eacad3db54cc31cc188e996f8b695/packages/contracts/src/session.ts) accepts strict UTF-8 JSON up to 16 KiB. The [synthetic fixtures](https://github.com/juliusbundalian/vitalisense-web/blob/f72dc829406eacad3db54cc31cc188e996f8b695/tests/session.test.ts) are the starting point for later interoperability tests.

- Freeze schemaVersion 1, protocolVersion v1, deviceId, bindingId, sessionId, startedAt, clockQuality and firmwareVersion across the start and result. The session ID identifies the measurement attempt. Omit patientId. Use UTC timestamps with milliseconds.
- A complete result adds outcome, endedAt, flags, durationMs of 30000 and metrics. Match elapsed time to timestamps. A reset or early termination produces an aborted result with elapsed duration and failureCode, without metrics.
- Supply heartRate in bpm, spo2 in %, skinTemperature in °C and gsr in integer counts. Each field has methodVersion, sampleCount, quality, value and unavailableReason. Use null and an explicit reason for unavailable readings. GSR requires gain and calibrationId. Agree on the ADS1115 gain convention, missing calibration handling, site metadata and aggregation before serializing. Keep experimental metrics outside this strict schema until agreed.
- Preserve exact event bytes in an encrypted persistent queue. Track retries and acknowledgements locally. Verify HTTPS certificates and sign each request with a fresh nonce and time using the agreed device protocol. Check the returned session ID and disposition before removing an event. A matching duplicate receipt can confirm delivery. Hold uncertain time or binding evidence for reconciliation.
- Retry transport failures, 429 and 5xx with bounded exponential backoff and jitter. Honor Retry-After. Treat 409 conflicts as review cases. Reconcile authentication or clock errors before retrying. Test queue recovery after power loss, duplicate delivery, revocation and mismatched receipts with synthetic fixtures before any live use.
