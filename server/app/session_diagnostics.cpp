#include "app/session.hpp"
namespace florr::app {

std::string Session::diagnostic() const {
  const LogicalSession empty{};
  const auto& state = state_ ? *state_ : empty;
  return "{\"group\":" + std::to_string(state.group) + ",\"mapId\":\"" +
         (state.world ? state.world->map().map_id() : "") + "\"" +
         ",\"worldInstance\":" + std::to_string(state.world ? state.world->id().value() : 0) +
         ",\"receiptFloor\":" + std::to_string(state.receipt_floor) +
         ",\"worldProgressPending\":" + (state.world_progress_pending ? "true" : "false") +
         ",\"checkpoint\":" +
         [&]() {
           const auto* progress =
               state.world ? state.world->checkpoint_progress(state.account) : nullptr;
           if (!progress) {
             return std::string("null");
           }
           return "{\"id\":\"" + progress->checkpoint_id + "\",\"mapId\":\"" + progress->map_id +
                  "\",\"tier\":" + std::to_string(progress->tier) +
                  ",\"deathCount\":" + std::to_string(progress->death_count) +
                  ",\"eligible\":" + (progress->eligible ? "true" : "false") + "}";
         }() +
         ",\"identified\":" + std::string(identified_ ? "true" : "false") +
         ",\"received\":" + std::to_string(received_) + ",\"sent\":" + std::to_string(sent_) +
         ",\"tick\":" + std::to_string(state.world_tick) +
         ",\"profileVersion\":" + std::to_string(state.profile_version) +
         ",\"sentProfileVersion\":" + std::to_string(state.sent_profile_version) +
         ",\"profileDeliveryTick\":" +
         std::to_string(state.profile_deliveries.empty() ? 0
                                                         : state.profile_deliveries.back().tick) +
         ",\"eventCursor\":" + std::to_string(state.event_cursor) +
         ",\"wireEntities\":" + std::to_string(state.wire_handles.size()) +
         ",\"pendingProjections\":" + std::to_string(state.pending.size()) +
         ",\"pendingReliable\":" + std::to_string(state.pending_reliable.size()) +
         ",\"pendingReliableBytes\":" + std::to_string(state.pending_reliable_bytes) +
         ",\"currentController\":" +
         std::string(state_ && sessions_.current(state_) ? "true" : "false") +
         ",\"requestAck\":" + std::to_string(state.request_ack) +
         ",\"queuedTick\":" + std::to_string(state.world_tick) +
         ",\"confirmedTick\":" + std::to_string(state.last_confirmed_tick) +
         ",\"lastProjectionTick\":" + std::to_string(state.last_projection_tick) +
         ",\"resyncCount\":" + std::to_string(state.resync_count) +
         ",\"fullResyncs\":" + std::to_string(state.full_resyncs) +
         ",\"acceptedRequests\":" + std::to_string(state.accepted_requests) +
         ",\"inputRequests\":" + std::to_string(state.input_requests) +
         ",\"scaleTelemetryRequests\":" + std::to_string(state.scale_telemetry_requests) +
         ",\"duplicateRequests\":" + std::to_string(state.duplicate_requests) +
         ",\"gapRequests\":" + std::to_string(state.gap_requests) +
         ",\"staleFrames\":" + std::to_string(state.stale_frames) +
         ",\"receipts\":" + std::to_string(state.receipts) +
         ",\"olderReceipts\":" + std::to_string(state.older_receipts) +
         ",\"futureReceipts\":" + std::to_string(state.future_receipts) +
         ",\"physicalConnections\":" + std::to_string(state.connections.size()) +
         ",\"playing\":" + std::string(state.playing ? "true" : "false") +
         ",\"riftSeconds\":" + std::to_string(state.rift_seconds) +
         ",\"riftDeadAt\":" + std::to_string(state.rift_dead_at) +
         ",\"riftReviveUsed\":" + (state.rift_revive_used ? "true" : "false") +
         ",\"riftRevivePending\":" + (state.rift_revive_pending ? "true" : "false") +
         ",\"life\":" + std::to_string(state.life.value()) +
         ",\"bodySlot\":" + std::to_string(state.body.slot) +
         ",\"bodyGeneration\":" + std::to_string(state.body.generation) + ",\"bodyX\":" +
         [&]() {
           if (const auto* world = state.world; world != nullptr && state.body.valid()) {
             if (const auto* body = world->bodies().find(state.body)) {
               return std::to_string(body->position.x);
             }
           }
           return std::string("null");
         }() +
         ",\"playerPhase\":" +
         [&]() {
           if (auto* world = state.world; world != nullptr && state.life.valid()) {
             if (const auto* record = world->players().find_life(state.life)) {
               return std::to_string(static_cast<int>(record->phase));
             }
           }
           return std::string("null");
         }() +
         ",\"attack\":" +
         [&]() {
           if (auto* world = state.world; world != nullptr && state.life.valid()) {
             if (const auto* record = world->players().find_life(state.life)) {
               return std::string(record->attack ? "true" : "false");
             }
           }
           return std::string("null");
         }() +
         ",\"defend\":" +
         [&]() {
           if (auto* world = state.world; world != nullptr && state.life.valid()) {
             if (const auto* record = world->players().find_life(state.life)) {
               return std::string(record->defend ? "true" : "false");
             }
           }
           return std::string("null");
         }() +
         ",\"aimAngle\":" +
         [&]() {
           if (auto* world = state.world; world != nullptr && state.life.valid()) {
             if (const auto* record = world->players().find_life(state.life)) {
               return std::to_string(record->aimAngle);
             }
           }
           return std::string("null");
         }() +
         ",\"aimDistance\":" +
         [&]() {
           if (auto* world = state.world; world != nullptr && state.life.valid()) {
             if (const auto* record = world->players().find_life(state.life)) {
               return std::to_string(record->aimDistance);
             }
           }
           return std::string("null");
         }() +
         ",\"bodyY\":" +
         [&]() {
           if (const auto* world = state.world; world != nullptr && state.body.valid()) {
             if (const auto* body = world->bodies().find(state.body)) {
               return std::to_string(body->position.y);
             }
           }
           return std::string("null");
         }() +
         ",\"entityHandle\":" + std::to_string(state.entity_handle) +
         ",\"entityX\":" + std::to_string(state.entity_x) +
         ",\"entityY\":" + std::to_string(state.entity_y) +
         ",\"rendererStateRequests\":" + std::to_string(state.renderer_state_requests) +
         ",\"unsupportedTypes\":" + std::to_string(state.unsupported.size()) +
         ",\"unsupportedCodes\":[" +
         [&]() {
           std::string codes;
           for (const auto code : state.unsupported) {
             if (!codes.empty()) {
               codes += ',';
             }
             codes += std::to_string(code);
           }
           return codes;
         }() +
         "],\"lastUnsupportedPayload\":\"" + state.last_unsupported_payload + "\"}";
}

}  // namespace florr::app
