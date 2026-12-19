#pragma once
#include <stdio.h>
#include <string.h>
#include "PerformancePanel.h"
#include "../Core/ClientLog.h"

namespace PerformancePanel
{
    struct PerformanceLog
    {
        struct Context
        {
            const char* mode;
            unsigned interval, buffers;
            const char* renderer;
            unsigned width, height, waterSize;
            const char* test;
            unsigned run;
            bool instances, occlusion;
            void SetPhase(const Monitor& monitor, bool enabled, unsigned id)
            {
                test = monitor.Running() ? (monitor.test == Monitor::Occlusion ? "occlusion" : "instancing") : "live";
                run = monitor.Running() ? id : 0;
                instances = enabled && !monitor.PauseInstances();
                occlusion = !monitor.PauseOcclusion();
            }
        };
        Context current, pending;

        static const char* Mode(Monitor::Phase phase, bool enabled)
        {
            switch (phase)
            {
            case Monitor::WarmOn: return "warm_on";
            case Monitor::WarmOff: return "warm_off";
            case Monitor::MeasureOn: return "on";
            case Monitor::MeasureOff: return "off";
            default: return enabled ? "live" : "disabled";
            }
        }

        static const char* LimitName(Limit limit)
        {
            switch (limit)
            {
            case Cpu: return "CPU";
            case Gpu: return "GPU";
            case PresentWait: return "Present";
            case Mixed: return "mixed";
            default: return "unknown";
            }
        }

        static void Write(const Window& w, const Context& ctx, const char* kind)
        {
            if (!w.frames || !ClientLog_IsCategoryEnabled(CLOG_RENDER))
                return;
            char cpu[32] = "NA", gpu[32] = "NA";
            if (w.cpuSamples)
                sprintf_s(cpu, sizeof(cpu), "%.3f", w.CpuMs());
            if (w.gpuSamples)
                sprintf_s(gpu, sizeof(gpu), "%.3f", w.GpuMs());
            ClientLog_Write(CLOG_RENDER, "PERF",
                "kind=%s mode=%s frames=%u ms=%.2f fps=%.2f frame_ms=%.3f peak_ms=%.3f "
                "cpu_ms=%s gpu_ms=%s cpu_n=%u gpu_n=%u present_ms=%.3f present_peak_ms=%.3f "
                "draw=%.2f draw3d=%.2f players=%.2f crowd_frames=%u saved=%.2f "
                "interval=0x%08X buffers=%u renderer=%s size=%ux%u characters=%.2f "
                "water_size=%u reflections=%u reused=%u limit=%s cpu_groups_n=%u "
                "cpu_update_ms=%.3f cpu_anim_ms=%.3f cpu_character_ms=%.3f cpu_model_ms=%.3f "
                "cpu_visibility_ms=%.3f cpu_world_ms=%.3f cpu_shadow_ms=%.3f cpu_water_ms=%.3f "
                "cpu_effects_ms=%.3f cpu_names_ms=%.3f cpu_ui_ms=%.3f cpu_other_ms=%.3f "
                "model_equipment_ms=%.3f model_material_ms=%.3f model_bones_ms=%.3f "
                "model_draw_ms=%.3f model_rest_ms=%.3f "
                "particle_items=%.2f particle_draws=%.2f fx_motion=%.2f fx_cpu_quads=%.2f "
                "map_queries=%.2f map_culled=%.2f actor_candidates=%.2f actor_queries=%.2f "
                "players_culled=%.2f mobs_culled=%.2f equipment_culled=%.2f "
                "test=%s run=%u instancing=%u occlusion=%u"
                " gear_total=%.2f gear_incomplete_frames=%.0f"
                " gear_unsubmitted=%.2f gear_off=%.2f gear_crowd=%.2f gear_context=%.2f"
                " gear_light=%.2f gear_ride=%.2f gear_deco=%.2f gear_stall=%.2f"
                " gear_busy=%.2f gear_model=%.2f gear_flags=%.2f gear_color=%.2f gear_trail=%.2f gear_callback=%.2f"
                " gear_modifier=%.2f gear_queue=%.2f gear_solo=%.2f gear_state=%.2f"
                " gear_transform=%.2f gear_missing=%.2f gear_limit=%.2f gear_geometry=%.2f"
                " gear_pass=%.2f gear_layout=%.2f gear_unique=%.2f gear_mismatch=%.2f"
                " gear_palette=%.2f gear_material=%.2f gear_bones=%.2f gear_draw=%.2f"
                " gear_partial=%.2f gear_full=%.2f",
                kind, ctx.mode, w.frames, w.ms, w.Fps(), w.Average(w.ms), w.peak,
                cpu, gpu, w.cpuSamples, w.gpuSamples, w.Average(w.present), w.peakPresent,
                w.Average(w.calls), w.Average(w.world), w.Average(w.users), (unsigned)w.crowded,
                w.Saved(), ctx.interval, ctx.buffers, ctx.renderer ? ctx.renderer : "unknown",
                ctx.width, ctx.height, w.Average(w.characters), ctx.waterSize,
                (unsigned)w.reflections, (unsigned)w.reused, LimitName(w.Estimate()), w.groupSamples,
                w.GroupMs(GroupUpdate), w.GroupMs(GroupAnim), w.GroupMs(GroupCharacter), w.GroupMs(GroupModel),
                w.GroupMs(GroupVisibility), w.GroupMs(GroupWorld), w.GroupMs(GroupShadow), w.GroupMs(GroupWater),
                w.GroupMs(GroupEffects), w.GroupMs(GroupNames), w.GroupMs(GroupUI), w.GroupMs(GroupOther),
                w.GroupMs(ModelEquipment), w.GroupMs(ModelMaterial), w.GroupMs(ModelBones),
                w.GroupMs(ModelDraw), w.GroupMs(ModelRest),
                w.Average(w.particles), w.Average(w.particleCalls),
                w.Average(w.particleMotion), w.Average(w.particleFallback),
                w.Average(w.terrainQueries), w.Average(w.terrainHidden),
                w.Average(w.candidates), w.Average(w.actorQueries),
                w.Average(w.usersHidden), w.Average(w.mobsHidden), w.Average(w.equipmentHidden),
                ctx.test ? ctx.test : "unspecified",ctx.run,(unsigned)ctx.instances,(unsigned)ctx.occlusion,
                w.GearTotal(), w.gearIncomplete,
                w.Gear(GearUnsubmitted), w.Gear(GearOff), w.Gear(GearCrowd), w.Gear(GearContext),
                w.Gear(GearLight), w.Gear(GearRide), w.Gear(GearDeco), w.Gear(GearStall),
                w.Gear(GearBusy), w.Gear(GearModel), w.Gear(GearFlags), w.Gear(GearColor), w.Gear(GearTrail), w.Gear(GearCallback),
                w.Gear(GearModifier), w.Gear(GearQueue), w.Gear(GearSolo), w.Gear(GearState),
                w.Gear(GearTransform), w.Gear(GearMissing), w.Gear(GearLimit), w.Gear(GearGeometry),
                w.Gear(GearPass), w.Gear(GearLayout), w.Gear(GearUnique), w.Gear(GearMismatch),
                w.Gear(GearPalette), w.Gear(GearMaterial), w.Gear(GearBones), w.Gear(GearDraw),
                w.Gear(GearPartial), w.Gear(GearFull));
            ClientLog_Write(CLOG_RENDER, "PERF_STATE",
                "kind=%s mode=%s test=%s run=%u renderer=%s frames=%u instancing=%u"
                " skipped_get=%.2f skipped_set=%.2f skin_reuse=%.2f skin_draw=%.2f"
                " layout_hit=%.2f layout_miss=%.2f layout_bypass=%.2f mat_hit=%.2f mat_miss=%.2f"
                " bone_shared=%.2f bone_upload=%.2f bone_skip=%.2f bone_saved_rows=%.2f pose_upload=%.2f pose_skip=%.2f"
                " vp=%s vp_hw_draw=%.2f vp_sw_draw=%.2f vp_hw_vtx=%.2f vp_sw_vtx=%.2f"
                " skin_hw_draw=%.2f skin_sw_draw=%.2f cpu_cloth_vtx=%.2f vp_switch=%.2f vp_fail=%.2f gpu_cloth_vtx=%.2f gpu_cloth_draw=%.2f anim_key_hit=%.2f anim_key_miss=%.2f",
                kind,ctx.mode,ctx.test ? ctx.test : "live",ctx.run,ctx.renderer ? ctx.renderer : "unknown",
                w.frames,(unsigned)ctx.instances,w.Average(w.stateGets),w.Average(w.stateSets),
                w.Average(w.stateReuses),w.Average(w.skinCalls),
                w.Average(w.layoutHits),w.Average(w.layoutMisses),w.Average(w.layoutBypass),
                w.Average(w.materialHits),w.Average(w.materialMisses),
                w.Average(w.boneShared),w.Average(w.boneUploads),w.Average(w.boneSkipped),
                w.Average(w.boneRowsSaved),w.Average(w.poseUploads),w.Average(w.poseReuses),
                VertexPath::Current().Mode(),w.Average(w.hwDraw),w.Average(w.swDraw),
                w.Average(w.hwVertices),w.Average(w.swVertices),w.Average(w.hwSkin),w.Average(w.swSkin),
                w.Average(w.cloth),w.Average(w.switches),w.Average(w.failures),
                w.Average(w.gpuCloth),w.Average(w.clothDraws),w.Average(w.keyHit),w.Average(w.keyMiss));
            ClientLog_Write(CLOG_RENDER, "PERF_DETAIL",
                "kind=%s mode=%s test=%s run=%u renderer=%s frames=%u samples=%u palette=%s instancing=%u"
                " scan_ms=%.4f scan_n=%.2f"
                " match_ms=%.4f match_n=%.2f"
                " transform_ms=%.4f transform_n=%.2f"
                " restore_ms=%.4f restore_n=%.2f"
                " callback_ms=%.4f callback_n=%.2f"
                " name_prepare_ms=%.4f name_prepare_n=%.2f"
                " name_atlas_ms=%.4f name_atlas_n=%.2f"
                " name_submit_ms=%.4f name_submit_n=%.2f"
                " gear_hidden=%.2f gear_special=%.2f gear_no_queue=%.2f slot_batches=%.2f slot_instances=%.2f mixed_instances=%.2f"
                " pose_mode=%s pose_const_draw=%.2f pose_tex_draw=%.2f pose_bytes=%.2f pose_const_bytes=%.2f"
                " pose_lock_ms=%.5f pose_rows_reused=%.2f pose_pack_hits=%.2f pose_fallback=%.2f"
                " cycle_items=%.2f cycle_rejected=%.2f cycle_error=%.2f cycle_cache=%.2f cycle_cpu_skipped=%.2f cycle_clip_hits=%.2f",
                kind,ctx.mode,ctx.test ? ctx.test : "live",ctx.run,ctx.renderer ? ctx.renderer : "unknown",
                w.frames,w.groupSamples,LegacyPalette() ? "legacy" : "packed",(unsigned)ctx.instances,
                w.GroupMs(Scan),w.GroupMs(ScanN),
                w.GroupMs(Match),w.GroupMs(MatchN),
                w.GroupMs(TransformPrep),w.GroupMs(TransformN),
                w.GroupMs(RestorePass),w.GroupMs(RestoreN),
                w.GroupMs(CallbackPass),w.GroupMs(CallbackN),
                w.GroupMs(NamePrepare),w.GroupMs(PrepareN),
                w.GroupMs(NameAtlas),w.GroupMs(AtlasN),
                w.GroupMs(NameSubmit),w.GroupMs(SubmitN),
                w.GroupMs(HiddenGear),w.GroupMs(SpecialGear),w.GroupMs(NoQueueGear),
                w.GroupMs(SlotBatches),w.GroupMs(SlotInstances),w.GroupMs(MixedInstances),
                CycleEnabled() ? (CycleVerify() ? "cycle" : "cycle_fast") : PreferPoseTexture() ? "texture" : "auto",w.GroupMs(PoseConstDraw),w.GroupMs(PoseTexDraw),
                w.GroupMs(PoseBytes),w.GroupMs(PoseConstBytes),w.GroupMs(PoseLock),w.GroupMs(PoseHits),
                w.GroupMs(PosePackHits),w.GroupMs(PoseFallback),
                w.GroupMs(CycleItems),w.GroupMs(CycleRejected),w.GroupMs(CycleErrors),w.GroupMs(CycleCache),w.GroupMs(CycleSkipped),w.GroupMs(CycleClipHits));
            // Keep PERF below the client logger's 2048-byte limit.
            if (!w.gear[GearModifier] && !w.gear[GearMismatch] && !w.gear[GearUnique] && strcmp(kind,"summary") != 0) return;
            C_ASSERT(ModCount == 60);
            ClientLog_Write(CLOG_RENDER, "PERF_MOD",
                "kind=%s mode=%s test=%s run=%u renderer=%s frames=%u instancing=%u"
                " gear_modifier=%.2f incomplete=%.0f"
                " cls_mtrl=%.2f cls_multitex=%.2f cls_texani=%.2f cls_envmap=%.2f"
                " cls_bumpenv=%.2f cls_particle=%.2f cls_sound=%.2f cls_dyjoint=%.2f"
                " cls_dyvertex=%.2f cls_dylattice=%.2f cls_multitexrev=%.2f cls_equip_pow=%.2f"
                " cls_unknown=%.2f cls_mixed=%.2f has_mtrl=%.2f has_multitex=%.2f"
                " has_texani=%.2f has_envmap=%.2f has_bumpenv=%.2f has_particle=%.2f"
                " has_sound=%.2f has_dyjoint=%.2f has_dyvertex=%.2f has_dylattice=%.2f"
                " has_multitexrev=%.2f has_equip_pow=%.2f has_unknown=%.2f why_invalid=%.2f"
                " why_multiple=%.2f why_foreign=%.2f why_no_data=%.2f why_binding=%.2f"
                " why_context=%.2f why_descriptor=%.2f why_shader=%.2f why_op0=%.2f"
                " why_op1=%.2f why_texture=%.2f src_unknown=%.2f src_active=%.2f"
                " src_animation=%.2f"
                " env_context=%.2f env_data=%.2f env_threshold=%.2f env_detail=%.2f"
                " env_signature=%.2f env_header=%.2f env_kind=%.2f env_target=%.2f"
                " env_handle=%.2f env_renderer=%.2f env_texture=%.2f env_operation=%.2f"
                " env_selector=%.2f mesh_effect=%.2f mesh_index=%.2f mesh_layout=%.2f"
                " unique_solo=%.2f unique_other_set=%.2f unique_same_set=%.2f",
                kind, ctx.mode, ctx.test ? ctx.test : "live", ctx.run, ctx.renderer ? ctx.renderer : "unknown",
                w.frames, (unsigned)ctx.instances, w.Gear(GearModifier), w.gearIncomplete,
                w.Mod(0), w.Mod(1), w.Mod(2), w.Mod(3),
                w.Mod(4), w.Mod(5), w.Mod(6), w.Mod(7),
                w.Mod(8), w.Mod(9), w.Mod(10), w.Mod(11),
                w.Mod(12), w.Mod(13), w.Mod(14), w.Mod(15),
                w.Mod(16), w.Mod(17), w.Mod(18), w.Mod(19),
                w.Mod(20), w.Mod(21), w.Mod(22), w.Mod(23),
                w.Mod(24), w.Mod(25), w.Mod(26), w.Mod(27),
                w.Mod(28), w.Mod(29), w.Mod(30), w.Mod(31),
                w.Mod(32), w.Mod(33), w.Mod(34), w.Mod(35),
                w.Mod(36), w.Mod(37), w.Mod(38), w.Mod(39),
                w.Mod(40),
                w.Mod(ModDetail+GdContext-1),
                w.Mod(ModDetail+GdData-1),
                w.Mod(ModDetail+GdThreshold-1),
                w.Mod(ModDetail+GdDetail-1),
                w.Mod(ModDetail+GdSignature-1),
                w.Mod(ModDetail+GdHeader-1),
                w.Mod(ModDetail+GdKind-1),
                w.Mod(ModDetail+GdTarget-1),
                w.Mod(ModDetail+GdHandle-1),
                w.Mod(ModDetail+GdRenderer-1),
                w.Mod(ModDetail+GdTexture-1),
                w.Mod(ModDetail+GdOperation-1),
                w.Mod(ModDetail+GdSelector-1),
                w.Mod(ModDetail+GdEffectMismatch-1),
                w.Mod(ModDetail+GdIndexMismatch-1),
                w.Mod(ModDetail+GdLayoutMismatch-1),
                w.Mod(ModSolo), w.Mod(ModOtherSet), w.Mod(ModSameSet));
        }

        static void Summaries(const Monitor& m, Context ctx, bool initial)
        {
            if (m.phase != Monitor::Result || !m.on.frames || !m.off.frames)
                return;
            const bool occ = m.test == Monitor::Occlusion;
            ctx.test = occ ? "occlusion" : "instancing";
            ctx.mode = "on";
            ctx.instances = initial;
            ctx.occlusion = true;
            Write(m.on,ctx,"summary");
            ctx.mode = "off";
            ctx.instances = occ && initial;
            ctx.occlusion = !occ;
            Write(m.off,ctx,"summary");
            if (!occ || !ClientLog_IsCategoryEnabled(CLOG_RENDER))
                return;
            char model[32] = "NA", visibility[32] = "NA";
            if (m.GroupCoverage())
            {
                sprintf_s(model,sizeof(model),"%.3f",m.on.GroupMs(GroupModel)-m.off.GroupMs(GroupModel));
                sprintf_s(visibility,sizeof(visibility),"%.3f",m.on.GroupMs(GroupVisibility)-m.off.GroupMs(GroupVisibility));
            }
            ClientLog_Write(CLOG_RENDER,"PERF",
                "kind=delta test=occlusion run=%u renderer=%s instancing=%u basis=on_minus_off "
                "fps_pct=%.3f draw_delta=%.3f cpu_model_delta_ms=%s cpu_visibility_delta_ms=%s "
                "off_clean=%u queries_seen=%u actor_queries_seen=%u",
                ctx.run,ctx.renderer ? ctx.renderer : "unknown",(unsigned)initial,
                m.FpsDelta(),m.DrawDelta(),model,visibility,(unsigned)m.CleanOff(),
                (unsigned)m.HasQueries(),(unsigned)(m.on.actorQueries>0));
        }

        // Keep the displayed window open for late GPU queries until Sample replaces it.
        void BeforeSample(const Monitor& m, double elapsed, bool enabled, const Context& context)
        {
            const char* mode = Mode(m.phase, enabled);
            if (!m.live.frames)
            {
                current = context;
                current.mode = mode;
            }
            else if (strcmp(current.mode, mode) != 0 || current.waterSize != context.waterSize ||
                     current.run != context.run || current.instances != context.instances ||
                     current.occlusion != context.occlusion ||
                     current.width != context.width || current.height != context.height ||
                     current.interval != context.interval || current.buffers != context.buffers)
                current.mode = "transition";
            if (m.live.ms + elapsed >= Monitor::WindowMs)
            {
                Write(m.display, pending, "window");
                pending = current;
            }
        }

        void Flush(const Monitor& m)
        {
            Write(m.display, pending, "window");
            Write(m.live, current, "partial");
        }
    };
}
