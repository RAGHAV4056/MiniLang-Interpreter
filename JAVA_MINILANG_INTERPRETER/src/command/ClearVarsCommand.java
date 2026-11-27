package command;
import java.util.TreeMap;
import model.Variable;
public class ClearVarsCommand extends Command
	{public void execute(TreeMap<String, Variable> variables)
    	{variables.clear();
         System.out.println("All Variables Deleted Successfully.");}}