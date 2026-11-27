package command;
import java.util.TreeMap;
import model.Variable;
public class ShowVarsCommand extends Command
	{public void execute(TreeMap<String, Variable> variables)
    	{System.out.println("\n===== VARIABLES =====");
         for(String key : variables.keySet())
            {System.out.println(key);}
         System.out.println("=====================");}}