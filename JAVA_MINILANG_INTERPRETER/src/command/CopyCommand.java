package command;
import java.util.TreeMap;
import model.Variable;
import exception.InterpreterException;
public class CopyCommand extends Command
	{private String source, destination;
     public CopyCommand(String s, String d)
     	{source = s;
         destination = d;}
     public void execute(TreeMap<String, Variable> variables) throws InterpreterException
     	{if(!variables.containsKey(source))
            {throw new InterpreterException("Variable Not Found");}
         Variable obj = variables.get(source);
         variables.put(destination, new Variable(obj.datatype, obj.value));
         System.out.println("Variable Copied Successfully.");}}