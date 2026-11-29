// Decompile the code at given addresses (creating functions where there are none).
// Args: <output file> <hex address> [<hex address> ...]
import java.io.PrintWriter;

import ghidra.app.cmd.disassemble.DisassembleCommand;
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;

public class DecompAt extends GhidraScript {
    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        DecompInterface dec = new DecompInterface();
        dec.openProgram(currentProgram);
        try (PrintWriter out = new PrintWriter(args[0], "UTF-8")) {
            for (int i = 1; i < args.length; i++) {
                Address a = toAddr(Long.parseLong(args[i], 16));
                if (getInstructionAt(a) == null) new DisassembleCommand(a, null, true).applyTo(currentProgram, monitor);
                Function f = getFunctionAt(a);
                if (f == null) f = createFunction(a, "rt_" + args[i]);
                out.println("// ==== " + args[i] + " ====");
                if (f == null) { out.println("// no function could be created"); continue; }
                DecompileResults r = dec.decompileFunction(f, 120, monitor);
                if (r != null && r.decompileCompleted()) out.println(r.getDecompiledFunction().getC());
                else out.println("// decompilation failed: " + (r == null ? "null" : r.getErrorMessage()));
            }
        }
    }
}
