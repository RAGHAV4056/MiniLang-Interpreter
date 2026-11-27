package command;
import java.util.TreeMap;
import model.Variable;
public class CountVarsCommand extends Command
	{public void execute(TreeMap<String, Variable> variables)
    	{System.out.println("\nTotal Variables : " + variables.size());}}