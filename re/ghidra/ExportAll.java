// Exports decompiled C and a labelled disassembly listing for the whole program.
// Headless usage: -postScript ExportAll.java <output dir>
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionIterator;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.listing.InstructionIterator;
import ghidra.program.model.symbol.Reference;
import ghidra.program.model.symbol.ReferenceIterator;
import ghidra.program.model.symbol.Symbol;

import java.io.File;
import java.io.PrintWriter;

public class ExportAll extends GhidraScript {
    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        File outDir = new File(args.length > 0 ? args[0] : ".");
        outDir.mkdirs();

        DecompInterface ifc = new DecompInterface();
        ifc.openProgram(currentProgram);
        int nFunc = 0;
        try (PrintWriter w = new PrintWriter(new File(outDir, "decomp.c"), "UTF-8")) {
            FunctionIterator it = currentProgram.getFunctionManager().getFunctions(true);
            while (it.hasNext() && !monitor.isCancelled()) {
                Function f = it.next();
                nFunc++;
                w.println("// ===== " + f.getName() + " @ " + f.getEntryPoint()
                        + " size " + f.getBody().getNumAddresses());
                DecompileResults r = ifc.decompileFunction(f, 90, monitor);
                if (r != null && r.decompileCompleted()) {
                    w.println(r.getDecompiledFunction().getC());
                } else {
                    w.println("// decompile failed: " + (r == null ? "null" : r.getErrorMessage()));
                }
            }
        }

        int nIns = 0;
        try (PrintWriter w = new PrintWriter(new File(outDir, "listing.asm"), "UTF-8")) {
            InstructionIterator ii = currentProgram.getListing().getInstructions(true);
            Address prevEnd = null;
            while (ii.hasNext() && !monitor.isCancelled()) {
                Instruction ins = ii.next();
                nIns++;
                Address a = ins.getAddress();
                if (prevEnd != null && !prevEnd.equals(a)) {
                    w.println("; ---- gap " + prevEnd + " .. " + a);
                }
                Function f = getFunctionAt(a);
                if (f != null) {
                    w.println();
                    w.println("; ================ FUNCTION " + f.getName());
                }
                Symbol s = getSymbolAt(a);
                if (s != null) {
                    StringBuilder xr = new StringBuilder();
                    ReferenceIterator ri = currentProgram.getReferenceManager().getReferencesTo(a);
                    int n = 0;
                    while (ri.hasNext() && n < 8) {
                        Reference r = ri.next();
                        xr.append(' ').append(r.getFromAddress());
                        n++;
                    }
                    w.println(s.getName() + ":" + (n > 0 ? "    ; xrefs:" + xr : ""));
                }
                w.println(String.format("  %s  %s", a, ins.toString()));
                prevEnd = a.add(ins.getLength());
            }
        }
        println("ExportAll: " + nFunc + " functions, " + nIns + " instructions -> " + outDir);
    }
}
